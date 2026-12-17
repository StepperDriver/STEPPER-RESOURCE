# bin2hbin.ps1
# Prepend an hbin file header (with Modbus CRC16) to a raw firmware bin, producing a
# burnable .hbin file.  Header definition .ui files are supplied by the caller
# (-Ui full path, or a file name resolved under this script's folder).
#
# Header format (see the hbin burn definition PDF 2024-10-10):
#   Type1 (FPGA-T1-*.ui) = 148 bytes;  Type2 (DSP-T2-*.ui, FPGA-T2-*.ui) = 180 bytes.
#   Any other header type (a future Type3 etc.) is a reserved extension with a different
#   data layout: THIS script refuses it(the pc lib ImageParse only parses Type1/Type2),
#   a future type needs its own toolchain before such a file can be burned.
#   All fields big-endian EXCEPT the two CRC fields, which are little-endian.
#   fileDataCheckCode = Modbus CRC16(data);  fileHeadCheckCode = Modbus CRC16(header
#   bytes preceding that field).  remarkMessage defaults to 128 zero bytes;
#   cFileCreatTimeStamp defaults to current unix time.
#
# Usage:
#   powershell -NoProfile -ExecutionPolicy Bypass -File bin2hbin.ps1 -InputPath fw.bin -Ui DSP-T2-V155-HPM6E00-Core0Official.ui
#   ... -InputPath fw.bin -OutputPath fw.hbin -Remark "V155-01-02" -Timestamp 0
#   powershell ... bin2hbin.ps1 -Verify fw.hbin [-Ui xxx.ui]    # verify an existing hbin (-Ui optional, adds field comparison)
#   ... -MaxSizeBytes 262144    # refuse an .hbin over this size in bytes (0 = no limit, default)
#
# InputPath / OutputPath placeholders (same as pad_and_rename.ps1; {MINI}/{TINY} need -VersionHeader):
#   {MINI} -> MINI value, zero-padded to 2 digits     e.g. 5 -> "05", 13 -> "13"
#   {TINY} -> from TINY value N: main=N%100, test=N-main
#             test>0 -> "MM+TTT" (e.g. 202 -> "02+200");  test==0 -> "MM" (e.g. 2 -> "02")
#   {DATE} -> build date, format per -DateFormat (default yyyyMMdd), independent of -VersionHeader
#             e.g. 2026-09-15 -> "20260915"
#
# Exit codes: 0 = OK, 1 = error, 2 = verification failed.

param(
    [string]$InputPath    = '',     # required
    [string]$OutputPath   = '',     # default: <InputPath>.hbin
    [string]$Ui           = '',     # header .ui file name or full path; REQUIRED for conversion
    [string]$Remark       = '',     # default: 128 zero bytes
    [long]$Timestamp      = -1,     # unix seconds; -1 = now
    [switch]$Verify,                # verify an existing hbin instead of converting
    [switch]$Quiet,                 # suppress the header detail table
    [string]$VersionHeader = '',    # C header with version macros (enables {MINI}/{TINY})
    [string]$MiniMacro = 'SERVO_SOFTWARE_MINI_VERSION',
    [string]$TinyMacro = 'SERVO_SOFTWARE_TINY_VERSION',
    [string]$DateFormat = 'yyyyMMdd', # {DATE} format, independent of -VersionHeader
    [long]$MaxSizeBytes = 0           # refuse an .hbin over this size; 0 = no limit
)

$ErrorActionPreference = 'Stop'

# ---------------------------------------------------------------- Modbus CRC16
$script:UseCsCrc = $false
try {
    if (-not ([System.Management.Automation.PSTypeName]'B2H.Crc16').Type) {
        Add-Type -TypeDefinition @'
namespace B2H { public static class Crc16 {
    public static ushort Modbus(byte[] d) {
        ushort crc = 0xFFFF;
        for (int i = 0; i < d.Length; i++) {
            crc ^= d[i];
            for (int b = 0; b < 8; b++) {
                if ((crc & 1) != 0) { crc = (ushort)((crc >> 1) ^ 0xA001); }
                else                { crc = (ushort)(crc >> 1); }
            }
        }
        return crc;
    }
} }
'@ -ErrorAction Stop
    }
    $script:UseCsCrc = $true
} catch { $script:UseCsCrc = $false }

$script:CrcTab = $null
function Get-ModbusCrc16 {
    param([byte[]]$Data)
    if ($script:UseCsCrc) { return [int][B2H.Crc16]::Modbus($Data) }
    if (-not $script:CrcTab) {                       # pure-PowerShell table fallback
        $script:CrcTab = @(for ($n = 0; $n -lt 256; $n++) {
            $c = $n
            for ($i = 0; $i -lt 8; $i++) {
                if ($c -band 1) { $c = (($c -shr 1) -bxor 0xA001) } else { $c = $c -shr 1 }
            }
            [int]$c
        })
    }
    $crc = 0xFFFF
    foreach ($b in $Data) { $crc = (($crc -shr 8) -bxor $script:CrcTab[($crc -bxor $b) -band 0xFF]) }
    return [int]$crc
}

# ---------------------------------------------------------------- .ui parsing
function Read-UiXml {
    param([string]$Path)
    if (-not (Test-Path -LiteralPath $Path)) { Write-Error "Header .ui not found: $Path"; exit 1 }
    return [xml][System.IO.File]::ReadAllText($Path, [System.Text.Encoding]::UTF8)
}

# One <item> row -> its string columns [name, value, introduction, size, index]
function Get-ItemCols {
    param($Item)
    $cols = @()
    foreach ($p in $Item.SelectNodes('property')) {
        $s = $p.SelectSingleNode('string')
        if ($null -ne $s) { $cols += $s.InnerText.Trim() } else { $cols += '' }
    }
    return $cols
}

# Header .ui -> ordered field list.  Each field: Name / Value(hex string) / Size(bytes).
function Get-HeaderFields {
    param([string]$UiPath)
    $doc = Read-UiXml $UiPath
    $tree = $doc.SelectSingleNode('//widget[@name="treeWidget"]')
    if ($null -eq $tree) { Write-Error "treeWidget not found in $UiPath"; exit 1 }
    $tops = @($tree.SelectNodes('item'))
    if ($tops.Count -ne 1) { Write-Error "Unexpected structure in $UiPath (expect single fileHeadType row)"; exit 1 }
    $c = Get-ItemCols $tops[0]
    if ($c[0] -ne 'fileHeadType') { Write-Error "Top row of $UiPath is not fileHeadType"; exit 1 }

    $rows = @()
    $allSize = -1
    foreach ($it in $tops[0].SelectNodes('item')) {
        $cc = Get-ItemCols $it
        if ($cc[0] -eq 'ALL') { $allSize = [int]$cc[3]; continue }
        $idx = 0; if ($cc.Count -ge 5 -and $cc[4]) { $idx = [int]$cc[4] }
        $rows += [pscustomobject]@{ Name = $cc[0]; Value = $cc[1]; Size = [int]$cc[3]; Index = $idx }
    }
    $rows = @($rows | Sort-Object -Property Index)
    $fields = @([pscustomobject]@{ Name = 'fileHeadType'; Value = $c[1]; Size = [int]$c[3]; Index = -1 }) + $rows
    $total = ($fields | Measure-Object -Property Size -Sum).Sum
    if ($allSize -gt 0 -and $allSize -ne $total) {
        Write-Error ("Field sizes sum to {0} but ALL row in {1} says {2}" -f $total, (Split-Path -Leaf $UiPath), $allSize); exit 1
    }
    return ,$fields
}

# find a header .ui by file name under this script's folder (recursive)
function Find-UiByName {
    param([string]$Name)
    $want = if ($Name.EndsWith('.ui')) { $Name } else { "$Name.ui" }
    $hits = @(Get-ChildItem -LiteralPath $PSScriptRoot -Recurse -Filter $want -File -ErrorAction SilentlyContinue)
    if ($hits.Count -gt 1) {
        Write-Error ("Header .ui name not unique: {0}`n    {1}" -f $want, ($hits.FullName -join "`n    "))
        exit 1
    }
    if ($hits.Count -eq 1) { return $hits[0].FullName }
    return $null
}

function Resolve-UiPath {
    # -Ui is mandatory for conversion - never auto-pick by extension (shared extensions
    # like .h6e8cr0 span several firmware versions, a wrong pick silently mis-headers).
    if (-not $Ui) {
        Write-Error 'Conversion requires -Ui <header .ui>'; exit 1
    }
    if (Test-Path -LiteralPath $Ui) { return (Resolve-Path -LiteralPath $Ui).Path }
    $hit = Find-UiByName (Split-Path -Leaf $Ui)
    if ($hit) { return $hit }
    Write-Error "Header .ui not found: $Ui (searched $PSScriptRoot and subfolders)"; exit 1
}

# ---------------------------------------------------------------- byte helpers
function Set-BE {
    param([byte[]]$Buf, [int]$Off, [int]$Size, [uint64]$Val)
    for ($i = $Size - 1; $i -ge 0; $i--) { $Buf[$Off + $i] = [byte]($Val -band 0xFF); $Val = $Val -shr 8 }
}
function Set-LE16 {
    param([byte[]]$Buf, [int]$Off, [int]$Val)
    $Buf[$Off] = [byte]($Val -band 0xFF); $Buf[$Off + 1] = [byte](($Val -shr 8) -band 0xFF)
}
function Read-BE {
    param([byte[]]$Buf, [int]$Off, [int]$Size)
    [uint64]$v = 0
    for ($i = 0; $i -lt $Size; $i++) { $v = ($v -shl 8) -bor $Buf[$Off + $i] }
    return $v
}
function Read-LE16 {
    param([byte[]]$Buf, [int]$Off)
    # NB: cast to int BEFORE shifting - PowerShell keeps byte-typed operands as byte
    # and [byte]x -shl 8 wraps around to 0, silently dropping the high byte.
    return [int]([int]$Buf[$Off] -bor ([int]$Buf[$Off + 1] -shl 8))
}
function Get-NowUnix {
    return [long]((Get-Date).ToUniversalTime() - [datetime]'1970-01-01').TotalSeconds
}
function Format-HexVal {
    param([uint64]$Val, [int]$Size)
    return ('0x{0:X' + ($Size * 2) + '}') -f $Val
}

# ---------------------------------------------------------------- {MINI}/{TINY}
function Get-MacroLine {
    param([string]$File, [string]$Macro)
    if (-not (Test-Path -LiteralPath $File)) { Write-Error "Version header not found: $File"; exit 1 }
    $m = Select-String -LiteralPath $File -Pattern ('#\s*define\s+' + [regex]::Escape($Macro) + '\s+(.+)') | Select-Object -First 1
    if (-not $m) { Write-Error "Macro not found: $Macro in $File"; exit 1 }
    $val = $m.Matches[0].Groups[1].Value
    $val = $val -replace '/\*.*?\*/', ''      # strip /* */ block comment
    $val = ($val -split '//')[0]              # strip // line comment
    return $val.Trim()
}

function Expand-VersionPlaceholders {
    param([string]$Text)
    if ($Text -notmatch '\{(MINI|TINY|DATE)\}') { return $Text }
    # {DATE}: build date stamp, independent of -VersionHeader (for projects without version macros, e.g. boot)
    if ($Text -match '\{DATE\}') {
        $dateDisplay = Get-Date -Format $DateFormat
        $Text = $Text -replace '\{DATE\}', $dateDisplay
        Write-Host ("Date stamp: {0} (format={1})" -f $dateDisplay, $DateFormat)
    }
    if ($VersionHeader -eq '' -or $Text -notmatch '\{(MINI|TINY)\}') { return $Text }
    $miniRaw = Get-MacroLine -File $VersionHeader -Macro $MiniMacro
    try { $miniDisplay = '{0:D2}' -f [int](Invoke-Expression $miniRaw) } catch { $miniDisplay = $miniRaw }
    $tinyRaw = Get-MacroLine -File $VersionHeader -Macro $TinyMacro
    try {
        $n = [int](Invoke-Expression $tinyRaw)
        $main = $n % 100; $test = $n - $main
        if ($test -gt 0) { $tinyDisplay = '{0:D2}+{1}' -f $main, $test }
        else             { $tinyDisplay = '{0:D2}' -f $main }
    } catch { $tinyDisplay = $tinyRaw }
    Write-Host ("Version from header: MINI={0} TINY={1}" -f $miniDisplay, $tinyDisplay)
    $Text = $Text -replace '\{MINI\}', $miniDisplay
    return $Text -replace '\{TINY\}', $tinyDisplay
}

# ---------------------------------------------------------------- verify mode
# Standard layouts used when verifying without a .ui:  name, byte size
$Type1Layout = @( ('fileHeadType',2),('fileMarkMessage',2),('deviceCheckCode',4),('saveAdress',4),
                  ('fileDataSize',4),('fileDataCheckCode',2),('remarkMessage',128),('fileHeadCheckCode',2) )
$Type2Layout = @( ('fileHeadType',2),('fileMarkMessage',2),('cFileIdType',2),('cFileIdSubType',2),
                  ('fileDataSize',4),('cFileCreatTimeStamp',4),('deviceCheckCode',4),('cEarseBUnitSize',4),
                  ('saveAdress',4),('cLoadAddr',4),('cEntryAddr',4),('cDownloadCompMarkData',8),
                  ('cDownloadCompMarkAddr',4),('fileDataCheckCode',2),('remarkMessage',128),('fileHeadCheckCode',2) )
$DynamicNames = @('fileDataSize', 'fileDataCheckCode', 'fileHeadCheckCode', 'cFileCreatTimeStamp', 'remarkMessage')

function Invoke-Verify {
    param([string]$Path)
    $blob = [System.IO.File]::ReadAllBytes($Path)
    if ($blob.Length -lt 4) { Write-Host "File too short: $($blob.Length) bytes"; return $false }
    $htype = [int](Read-BE $blob 0 2)

    $uiFields = $null
    if ($Ui) {
        $uiFields = Get-HeaderFields (Resolve-UiPath)
        $layout = @($uiFields | ForEach-Object { ,@($_.Name, $_.Size) })
        $wantType = if ($uiFields[0].Value) { [Convert]::ToUInt64($uiFields[0].Value, 16) } else { $htype }
        if ($wantType -ne $htype) {
            Write-Host ("FAIL header type: file=0x{0:X4} ui=0x{1:X4}" -f $htype, $wantType); return $false
        }
        if (($wantType -ne 1) -and ($wantType -ne 2)) {
            Write-Host ("FAIL unsupported header type 0x{0:X4} (only Type1/Type2 are defined)" -f $wantType); return $false
        }
    } elseif ($htype -eq 2) { $layout = $Type2Layout }
    elseif ($htype -eq 1)   { $layout = $Type1Layout }
    else { Write-Host ("FAIL unknown header type 0x{0:X4}" -f $htype); return $false }

    $headSize = ($layout | ForEach-Object { $_[1] } | Measure-Object -Sum).Sum
    Write-Host ("File: {0}" -f $Path)
    Write-Host ("Type{0} header {1} bytes, data {2} bytes, total {3}" -f $htype, $headSize, ($blob.Length - $headSize), $blob.Length)

    $vals = @{}
    $off = 0
    foreach ($f in $layout) {
        $name = $f[0]; $sz = $f[1]
        if ($name -eq 'remarkMessage') {
            $vals[$name] = [System.Text.Encoding]::ASCII.GetString($blob, $off, 128).Split([char]0)[0]
            Write-Host ("  {0,-24} = {1}" -f $name, $vals[$name])
        } elseif ($name -eq 'fileDataCheckCode' -or $name -eq 'fileHeadCheckCode') {
            $vals[$name] = Read-LE16 $blob $off
            Write-Host ("  {0,-24} = 0x{1:X4} (LE)" -f $name, $vals[$name])
        } else {
            $vals[$name] = Read-BE $blob $off $sz
            Write-Host ("  {0,-24} = {1}" -f $name, (Format-HexVal $vals[$name] $sz))
        }
        $off += $sz
    }

    $data = New-Object byte[] ($blob.Length - $headSize)
    [Array]::Copy($blob, $headSize, $data, 0, $data.Length)
    $headPrefix = $blob[0..($headSize - 3)]          # header minus the trailing 2-byte CRC

    $ok = $true
    $dcrc = Get-ModbusCrc16 $data
    $hcrc = Get-ModbusCrc16 $headPrefix
    $pairs = @(
        @('length check', ($vals['fileDataSize'] -eq [uint64]$data.Length), ("fileDataSize={0} actual={1}" -f $vals['fileDataSize'], $data.Length)),
        @('data CRC',     ($vals['fileDataCheckCode'] -eq $dcrc), ("stored=0x{0:X4} computed=0x{1:X4}" -f $vals['fileDataCheckCode'], $dcrc)),
        @('head CRC',     ($vals['fileHeadCheckCode'] -eq $hcrc), ("stored=0x{0:X4} computed=0x{1:X4}" -f $vals['fileHeadCheckCode'], $hcrc))
    )
    foreach ($p in $pairs) {
        $pass = $p[1]
        Write-Host ("  {0,-12}: {1}  ({2})" -f $p[0], ($(if ($pass) { 'OK' } else { 'FAIL' })), $p[2])
        if (-not $pass) { $ok = $false }
    }

    if ($uiFields) {
        foreach ($f in $uiFields) {
            if ($DynamicNames -contains $f.Name) { continue }
            if (-not $f.Value) { continue }
            $expect = [Convert]::ToUInt64($f.Value, 16)
            if ($vals[$f.Name] -ne $expect) {
                Write-Host ("  FAIL {0}: file={1} ui={2}" -f $f.Name, (Format-HexVal $vals[$f.Name] $f.Size), (Format-HexVal $expect $f.Size))
                $ok = $false
            }
        }
    }
    return $ok
}

# ---------------------------------------------------------------- main
if (-not $InputPath) { Write-Error 'InputPath is required'; exit 1 }

$InputPath = Expand-VersionPlaceholders $InputPath
if (-not (Test-Path -LiteralPath $InputPath)) { Write-Error "Input file not found: $InputPath"; exit 1 }
if ($Verify) {
    if (Invoke-Verify $InputPath) { Write-Host 'All checks passed'; exit 0 } else { exit 2 }
}
$InputPath = (Resolve-Path -LiteralPath $InputPath).Path
$OutputPath = Expand-VersionPlaceholders $OutputPath
if (-not $OutputPath) { $OutputPath = "$InputPath.hbin" }

$uiPath = Resolve-UiPath
$fields = Get-HeaderFields $uiPath

# header type gate: only Type1/Type2 are defined in the toolchain; refuse to build a newer
# type instead of emitting a file every burner rejects
$uiHeadType = [Convert]::ToUInt64($fields[0].Value, 16)
if (($uiHeadType -ne 1) -and ($uiHeadType -ne 2)) {
    Write-Error ("Unsupported fileHeadType 0x{0:X4} in {1}: only Type1/Type2 are defined; refusing conversion" -f $uiHeadType, (Split-Path -Leaf $uiPath))
    exit 1
}

$data = [System.IO.File]::ReadAllBytes($InputPath)
if ($data.Length -eq 0) { Write-Error "Input file is empty: $InputPath"; exit 1 }

$total = ($fields | Measure-Object -Property Size -Sum).Sum
$head = New-Object byte[] $total
if ($Timestamp -lt 0) { $Timestamp = Get-NowUnix }

$remarkBytes = New-Object byte[] 128
if ($Remark -ne '') {
    $r = [System.Text.Encoding]::ASCII.GetBytes($Remark)
    [Array]::Copy($r, $remarkBytes, [Math]::Min(128, $r.Length))
}

# locate the two CRC field offsets for the self-check below
$offDcrc = -1; $offHcrc = -1
$off = 0
foreach ($f in $fields) {
    if ($f.Name -eq 'fileDataCheckCode') { $offDcrc = $off }
    elseif ($f.Name -eq 'fileHeadCheckCode') { $offHcrc = $off }
    $off += $f.Size
}

$off = 0
foreach ($f in $fields) {
    switch ($f.Name) {
        'fileDataSize'        { Set-BE $head $off $f.Size ([uint64]$data.Length) }
        'fileDataCheckCode'   { Set-LE16 $head $off (Get-ModbusCrc16 $data) }
        'fileHeadCheckCode'   { $hp = $head[0..($off - 1)]; Set-LE16 $head $off (Get-ModbusCrc16 $hp) }
        'cFileCreatTimeStamp' { Set-BE $head $off $f.Size ([uint64]$Timestamp) }
        'remarkMessage'       { [Array]::Copy($remarkBytes, 0, $head, $off, 128) }
        default {
            if (-not $f.Value) { Write-Error "Field $($f.Name) has no value in $uiPath"; exit 1 }
            Set-BE $head $off $f.Size ([Convert]::ToUInt64($f.Value, 16))
        }
    }
    $off += $f.Size
}

# self-check before writing: never emit a file that would not verify
$blob = New-Object byte[] ($total + $data.Length)
[Array]::Copy($head, $blob, $total)
[Array]::Copy($data, 0, $blob, $total, $data.Length)
$headPrefix = $head[0..($offHcrc - 1)]
if ((Read-LE16 $head $offDcrc) -ne (Get-ModbusCrc16 $data) -or
    (Read-LE16 $head $offHcrc) -ne (Get-ModbusCrc16 $headPrefix)) {
    Write-Error 'Internal self-check failed (CRC mismatch after header build)'; exit 1
}

# size gate before writing: with -MaxSizeBytes set, refuse an oversized .hbin instead
# of emitting a file that cannot fit its flash slot; remove any stale output first.
if ($MaxSizeBytes -gt 0 -and $blob.Length -gt $MaxSizeBytes) {
    if (Test-Path -LiteralPath $OutputPath) { Remove-Item -LiteralPath $OutputPath -Force }
    Write-Error ("Output hbin {0} bytes exceeds -MaxSizeBytes {1}; not written: {2}" -f $blob.Length, $MaxSizeBytes, $OutputPath)
    exit 1
}

$outDir = Split-Path -Parent $OutputPath
if ($outDir -and -not (Test-Path -LiteralPath $outDir)) { New-Item -ItemType Directory -Path $outDir -Force | Out-Null }
[System.IO.File]::WriteAllBytes($OutputPath, $blob)

if (-not $Quiet) {
    Write-Host ("hbin header ({0} bytes, big-endian; CRC fields little-endian):" -f $total)
    $off = 0
    foreach ($f in $fields) {
        $line = switch ($f.Name) {
            'remarkMessage'       { [System.Text.Encoding]::ASCII.GetString($head, $off, 128).Split([char]0)[0] }
            'fileDataCheckCode'   { '0x{0:X4} (Modbus CRC16, LE)' -f (Read-LE16 $head $off) }
            'fileHeadCheckCode'   { '0x{0:X4} (Modbus CRC16, LE)' -f (Read-LE16 $head $off) }
            'fileDataSize'        { '{0} (0x{0:X})' -f $data.Length }
            'cFileCreatTimeStamp' { '{0}' -f $Timestamp }
            default               { Format-HexVal (Read-BE $head $off $f.Size) $f.Size }
        }
        Write-Host ("  {0,-24} = {1}" -f $f.Name, $line)
        $off += $f.Size
    }
}
Write-Host ("OK: {0} (header {1} + data {2} = {3} bytes, ui: {4})" -f $OutputPath, $total, $data.Length, $blob.Length, (Split-Path -Leaf $uiPath))
exit 0
