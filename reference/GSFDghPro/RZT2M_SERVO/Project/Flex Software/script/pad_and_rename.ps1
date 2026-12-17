# pad_and_rename.ps1
# Read raw bin -> optionally prepend fixed data from -PrefixPath (e.g. chip ISP info)
#              -> optionally append fixed data from -SuffixPath
#              -> pad tail with 0xFF up to Align -> save as OutputName.
# OutputName placeholders:
#   {DATE} -> build date, format per -DateFormat (default yyyyMMdd)   e.g. 2026-09-07 -> "20260907"
#   {MINI} -> from -VersionHeader, zero-padded to 2 digits            e.g. 5 -> "05", 13 -> "13"
#   {TINY} -> from TINY value N: main=N%100, test=N-main
#             test>0 -> "MM+TTT" (e.g. 202 -> "02+200");  test==0 -> "MM" (e.g. 2 -> "02")
param(
    [Parameter(Mandatory = $true)][string]$InputPath,
    [Parameter(Mandatory = $true)][string]$OutputName,
    [string] $PrefixPath = '',
    [string] $SuffixPath = '',
    [int]    $Align = 4,
    [byte]   $Fill  = 0xFF,
    [string] $VersionHeader = '',
    [string] $MiniMacro = 'SERVO_SOFTWARE_MINI_VERSION',
    [string] $TinyMacro = 'SERVO_SOFTWARE_TINY_VERSION',
    [string] $DateFormat = 'yyyyMMdd'
)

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

if ($VersionHeader -ne '') {
    # MINI: zero-padded to 2 digits
    $miniRaw = Get-MacroLine -File $VersionHeader -Macro $MiniMacro
    try { $miniDisplay = '{0:D2}' -f [int](Invoke-Expression $miniRaw) }
    catch { $miniDisplay = $miniRaw }

    # TINY: N -> main=N%100, test=N-main; drop "+0" when test==0
    $tinyRaw = Get-MacroLine -File $VersionHeader -Macro $TinyMacro
    try {
        $n = [int](Invoke-Expression $tinyRaw)
        $main = $n % 100
        $test = $n - $main
        if ($test -gt 0) { $tinyDisplay = '{0:D2}+{1}' -f $main, $test }
        else             { $tinyDisplay = '{0:D2}' -f $main }
    } catch {
        $tinyDisplay = $tinyRaw
        $n = '?'
    }

    $OutputName = $OutputName -replace '\{MINI\}', $miniDisplay
    $OutputName = $OutputName -replace '\{TINY\}', $tinyDisplay
    Write-Host ("Version from header: MINI={0} TINY={1} (N={2})" -f $miniDisplay, $tinyDisplay, $n)
}

# {DATE}: build date stamp, independent of -VersionHeader (for projects without version macros, e.g. boot)
if ($OutputName -match '\{DATE\}') {
    $dateDisplay = Get-Date -Format $DateFormat
    $OutputName = $OutputName -replace '\{DATE\}', $dateDisplay
    Write-Host ("Date stamp: {0} (format={1})" -f $dateDisplay, $DateFormat)
}

if (-not (Test-Path -LiteralPath $InputPath)) { Write-Error "Input file not found: $InputPath"; exit 1 }
$outDir  = Split-Path -Parent $InputPath
$outPath = Join-Path $outDir $OutputName

$bytes = [System.IO.File]::ReadAllBytes($InputPath)

# Optional fixed data (e.g. chip ISP info) prepended to the head of the bin
if ($PrefixPath -ne '') {
    if (-not (Test-Path -LiteralPath $PrefixPath)) { Write-Error "Prefix file not found: $PrefixPath"; exit 1 }
    $prefix = [System.IO.File]::ReadAllBytes($PrefixPath)
    if ($prefix.Length -gt 0) {
        $merged = New-Object byte[] ($prefix.Length + $bytes.Length)
        [Array]::Copy($prefix, $merged, $prefix.Length)
        [Array]::Copy($bytes, 0, $merged, $prefix.Length, $bytes.Length)
        $bytes = $merged
        Write-Host ("Prefix data: {0} bytes from {1}" -f $prefix.Length, (Split-Path -Leaf $PrefixPath))
    }
}

# Optional fixed data appended to the end of the bin, before the 0xFF tail padding
if ($SuffixPath -ne '') {
    if (-not (Test-Path -LiteralPath $SuffixPath)) { Write-Error "Suffix file not found: $SuffixPath"; exit 1 }
    $suffix = [System.IO.File]::ReadAllBytes($SuffixPath)
    if ($suffix.Length -gt 0) {
        $merged = New-Object byte[] ($bytes.Length + $suffix.Length)
        [Array]::Copy($bytes, $merged, $bytes.Length)
        [Array]::Copy($suffix, 0, $merged, $bytes.Length, $suffix.Length)
        $bytes = $merged
        Write-Host ("Suffix data: {0} bytes from {1}" -f $suffix.Length, (Split-Path -Leaf $SuffixPath))
    }
}

$rem   = $bytes.Length % $Align
if ($rem -ne 0) {
    $pad    = $Align - $rem
    $padded = New-Object byte[] ($bytes.Length + $pad)
    [Array]::Copy($bytes, $padded, $bytes.Length)
    for ($i = $bytes.Length; $i -lt $padded.Length; $i++) { $padded[$i] = $Fill }
    [System.IO.File]::WriteAllBytes($outPath, $padded)
    $size = $padded.Length
} else {
    [System.IO.File]::WriteAllBytes($outPath, $bytes)
    $size = $bytes.Length
}

Write-Host ("Generated {0}  size={1} (0x{1:X})  align={2}  (src={3})" -f $OutputName, $size, $Align, (Split-Path -Leaf $InputPath))
