' Open this project's IAR workspace (.eww) with the correct IAR version,
' fully automatic - zero configuration on any machine:
'   1. Finds .eww files at the shallowest folder level under this script's
'      own folder (paths stay relative to wherever the script lives).
'   2. Reads <fileVersion> from the .ewp each .eww references:
'      "2" -> IAR 7.x era project, anything else -> newest IAR installed.
'   3. Auto-discovers installed IAR versions (registry Uninstall entries,
'      plus a scan of the standard IAR Systems folders as a fallback).
'   4. Launches the matching IarIdePm.exe with the .eww. This bypasses the
'      .eww double-click association, which always points to whichever IAR
'      version happened to run last.
'   5. Machines where IAR lives outside the standard folders and the registry
'      lookup fails: asks once via an input box and remembers the answer in
'      %USERPROFILE%\OpenIarWorkspace.IarPath.txt, shared by every copy of
'      this script. A project-local IarPath.txt, one install folder per line
'      (a "...\common\bin" path is also accepted), takes priority instead.
' Keep this file pure ASCII + CRLF, no BOM (required by wscript).

Option Explicit

Dim sh, fso, gBase
Set sh  = CreateObject("WScript.Shell")
Set fso = CreateObject("Scripting.FileSystemObject")
gBase = fso.GetParentFolderName(WScript.ScriptFullName)

' ---- find .eww files at the shallowest level under startDir --------------

Function FindShallowestEww(startDir)
    Dim cur, nxt, d, f, sf, fld, depth, nEww, nSub
    Dim eww()
    nEww = -1
    ReDim cur(0)
    cur(0) = startDir
    FindShallowestEww = Array()

    For depth = 1 To 4                                  ' safety bound
        For Each d In cur
            Set fld = Nothing
            On Error Resume Next
            Set fld = fso.GetFolder(d)
            On Error GoTo 0
            If Not fld Is Nothing Then
                For Each f In fld.Files
                    If StrComp(fso.GetExtensionName(f.Name), "eww", vbTextCompare) = 0 Then
                        nEww = nEww + 1
                        ReDim Preserve eww(nEww)
                        eww(nEww) = f.Path
                    End If
                Next
            End If
        Next
        If nEww >= 0 Then
            FindShallowestEww = eww
            Exit Function
        End If

        nSub = -1
        For Each d In cur
            Set fld = Nothing
            On Error Resume Next
            Set fld = fso.GetFolder(d)
            On Error GoTo 0
            If Not fld Is Nothing Then
                For Each sf In fld.SubFolders
                    nSub = nSub + 1
                    If nSub = 0 Then
                        ReDim nxt(nSub)
                    Else
                        ReDim Preserve nxt(nSub)
                    End If
                    nxt(nSub) = sf.Path
                Next
            End If
        Next
        If nSub < 0 Then Exit Function                  ' tree exhausted
        cur = nxt
    Next
End Function

' ---- eww -> referenced .ewp files ----------------------------------------

Function EwwEwpPaths(ewwPath)
    Dim fh, s, res(), n, p1, p2, rel
    n = -1
    Set fh = fso.OpenTextFile(ewwPath, 1)
    s = fh.ReadAll
    fh.Close
    p1 = InStr(1, s, "<path>", vbTextCompare)
    Do While p1 > 0
        p2 = InStr(p1 + 6, s, "</path>", vbTextCompare)
        If p2 = 0 Then Exit Do
        rel = Trim(Mid(s, p1 + 6, p2 - p1 - 6))
        rel = Replace(rel, "$WS_DIR$", fso.GetParentFolderName(ewwPath), 1, -1, vbTextCompare)
        n = n + 1
        ReDim Preserve res(n)
        res(n) = fso.GetAbsolutePathName(rel)
        p1 = InStr(p2, s, "<path>", vbTextCompare)
    Loop
    If n < 0 Then
        EwwEwpPaths = Array()
    Else
        EwwEwpPaths = res
    End If
End Function

Function EwpFileVersion(ewpPath)
    Dim fh, s, p1, p2
    EwpFileVersion = ""
    If Not fso.FileExists(ewpPath) Then Exit Function
    On Error Resume Next
    Set fh = fso.OpenTextFile(ewpPath, 1)
    If Err.Number <> 0 Then Exit Function
    s = fh.Read(4096)
    fh.Close
    On Error GoTo 0
    p1 = InStr(1, s, "<fileVersion>", vbTextCompare)
    If p1 = 0 Then Exit Function
    p1 = p1 + 13
    p2 = InStr(p1, s, "</fileVersion>", vbTextCompare)
    If p2 = 0 Then Exit Function
    EwpFileVersion = Trim(Mid(s, p1, p2 - p1))
End Function

' ---- discover installed IAR versions (path -> version string) ------------

Sub AddIarInstall(d, loc)
    Dim p, exe, re, m, v, dot
    p = loc
    Do While Len(p) > 3 And Right(p, 1) = "\"
        p = Left(p, Len(p) - 1)
    Loop
    If LCase(Right(p, 11)) = "\common\bin" Then p = Left(p, Len(p) - 11)
    If LCase(Right(p, 4)) = "\arm" Then p = Left(p, Len(p) - 4)
    exe = p & "\common\bin\IarIdePm.exe"
    If Not fso.FileExists(exe) Then Exit Sub
    ' Prefer the real version from the exe's version resource; fall back to a
    ' version number embedded in the folder name (install dirs without one,
    ' e.g. D:\software\iar, are only usable via the version resource).
    v = ""
    On Error Resume Next
    v = Trim(fso.GetFileVersion(exe))
    On Error GoTo 0
    If Len(v) > 0 Then
        dot = InStr(v, ".")
        If dot > 0 Then
            dot = InStr(dot + 1, v, ".")
            If dot > 0 Then v = Left(v, dot - 1)    ' keep major.minor only
        End If
    End If
    If Len(v) = 0 Then
        Set re = New RegExp
        re.Pattern = "Embedded Workbench\s+(\d+(?:\.\d+)?)"
        re.IgnoreCase = True
        Set m = re.Execute(p)
        If m.Count = 0 Then Exit Sub
        v = m(0).SubMatches(0)
    End If
    If Not d.Exists(p) Then d.Add p, v
End Sub

' ---- extra install folders from text (one per line or ";"/"," separated) ---

Sub AddIarInstallsFromText(d, text)
    Dim t, a, i
    If VarType(text) <> vbString Then Exit Sub
    t = Replace(text, ";", vbCrLf)
    t = Replace(t, ",", vbCrLf)
    a = Split(t, vbCrLf)
    For i = 0 To UBound(a)
        If Len(Trim(a(i))) > 0 Then AddIarInstall d, Trim(a(i))
    Next
End Sub

Function UserCfgPath()
    UserCfgPath = sh.ExpandEnvironmentStrings("%USERPROFILE%") & "\OpenIarWorkspace.IarPath.txt"
End Function

Function ReadUnicodeText(p)
    Dim fh, s
    ReadUnicodeText = ""
    On Error Resume Next
    Set fh = fso.OpenTextFile(p, 1, False, -1)          ' TristateTrue
    If Err.Number = 0 Then
        s = fh.ReadAll
        fh.Close
        ReadUnicodeText = s
    End If
    On Error GoTo 0
End Function

Function DiscoverIar()
    Dim d : Set d = CreateObject("Scripting.Dictionary")
    d.CompareMode = vbTextCompare

    Dim reg : Set reg = Nothing
    On Error Resume Next
    Set reg = GetObject("winmgmts:{impersonationLevel=impersonate}!root\default:StdRegProv")
    If Not reg Is Nothing Then
        Dim roots, rk, names, k, dn, loc
        roots = Array( _
            "SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall", _
            "SOFTWARE\WOW6432Node\Microsoft\Windows\CurrentVersion\Uninstall")
        For Each rk In roots
            names = Null
            reg.EnumKey &H80000002, rk, names
            If IsArray(names) Then
                For Each k In names
                    dn = Null : loc = Null
                    reg.GetStringValue &H80000002, rk & "\" & k, "DisplayName", dn
                    reg.GetStringValue &H80000002, rk & "\" & k, "InstallLocation", loc
                    If VarType(dn) = vbString And VarType(loc) = vbString Then
                        If InStr(1, dn, "IAR Embedded Workbench", vbTextCompare) = 1 _
                           And InStr(1, dn, "Library Source", vbTextCompare) = 0 _
                           And Len(loc) > 0 Then
                            AddIarInstall d, loc
                        End If
                    End If
                Next
            End If
        Next
    End If
    On Error GoTo 0

    Dim scanRoots, sr, sf
    scanRoots = Array( _
        "C:\Program Files (x86)\IAR Systems", _
        "C:\Program Files\IAR Systems", _
        "D:\IDEPlatform\IAR Systems", _
        "D:\IAR Systems", _
        "C:\IAR Systems")
    For Each sr In scanRoots
        If fso.FolderExists(sr) Then
            On Error Resume Next
            For Each sf In fso.GetFolder(sr).SubFolders
                If InStr(1, sf.Name, "Embedded Workbench", vbTextCompare) > 0 Then
                    AddIarInstall d, sf.Path
                End If
            Next
            On Error GoTo 0
        End If
    Next

    ' Per-machine fallback: IarPath.txt next to this script, one install
    ' folder per line, for IAR copies outside the standard locations.
    Dim cfg, cf, cl
    cfg = gBase & "\IarPath.txt"
    If fso.FileExists(cfg) Then
        On Error Resume Next
        Set cf = fso.OpenTextFile(cfg, 1)
        If Err.Number = 0 Then
            Do While Not cf.AtEndOfStream
                cl = Trim(cf.ReadLine)
                If Len(cl) > 0 Then AddIarInstall d, cl
            Loop
            cf.Close
        End If
        On Error GoTo 0
    End If

    Set DiscoverIar = d
End Function

' wantMajor = 7 -> newest IAR 7.x; 0 -> newest IAR of any major version ----

Function PickIar(d, wantMajor)
    Dim p, best, bestNum, v, maj
    best = "" : bestNum = -1
    For Each p In d.Keys
        v = d(p)
        maj = CInt(Left(v, InStr(v & ".", ".") - 1))
        If wantMajor = 0 Or maj = wantMajor Then
            If CDbl(v) > bestNum Then bestNum = CDbl(v) : best = p
        End If
    Next
    PickIar = best
End Function

Sub SortArray(a)
    Dim i, j, t
    For i = LBound(a) To UBound(a) - 1
        For j = i + 1 To UBound(a)
            If StrComp(a(j), a(i), vbTextCompare) < 0 Then
                t = a(i) : a(i) = a(j) : a(j) = t
            End If
        Next
    Next
End Sub

' ---- main ----------------------------------------------------------------

Dim ewws, e, ewps, w, fv, need7, picked, inst, list, p, ans, uh

ewws = FindShallowestEww(gBase)
If Not IsArray(ewws) Then ewws = Array()
If UBound(ewws) < 0 Then
    MsgBox "No .eww workspace file found under:" & vbCrLf & gBase & vbCrLf & vbCrLf & _
           "Keep this script at or above an IAR project's workspace folder.", _
           vbExclamation, "OpenIarWorkspace"
    WScript.Quit 1
End If

Set inst = DiscoverIar()
If inst.Count = 0 And fso.FileExists(UserCfgPath()) Then
    ' remembered from a previous input box answer
    AddIarInstallsFromText inst, ReadUnicodeText(UserCfgPath())
End If
If inst.Count = 0 Then
    ans = InputBox("No IAR Embedded Workbench found on this machine." & vbCrLf & vbCrLf & _
                   "Enter your IAR install folder(s), separated by ;" & vbCrLf & _
                   "(a path ending in ...\common\bin also works)." & vbCrLf & vbCrLf & _
                   "The answer is remembered and shared by every copy of" & vbCrLf & _
                   "OpenIarWorkspace.vbs, so you only need to enter it once.", _
                   "OpenIarWorkspace")
    If Len(Trim(ans)) > 0 Then
        AddIarInstallsFromText inst, ans
        If inst.Count > 0 Then
            On Error Resume Next                    ' remembering is best-effort
            Set uh = fso.CreateTextFile(UserCfgPath(), True, True)   ' Unicode
            If Err.Number = 0 Then
                uh.Write Replace(Replace(ans, ";", vbCrLf), ",", vbCrLf)
                uh.Close
            End If
            On Error GoTo 0
        End If
    End If
End If
If inst.Count = 0 Then
    MsgBox "No IAR Embedded Workbench installation found" & vbCrLf & _
           "(searched the registry and the standard IAR Systems folders)." & vbCrLf & vbCrLf & _
           "Tip: re-run this script and enter your IAR install folder(s)" & vbCrLf & _
           "when asked, or create IarPath.txt next to this script," & vbCrLf & _
           "one install folder per line.", _
           vbExclamation, "OpenIarWorkspace"
    WScript.Quit 1
End If

SortArray ewws

For Each e In ewws
    need7 = False
    ewps = EwwEwpPaths(e)
    If Not IsArray(ewps) Then ewps = Array()
    For Each w In ewps
        fv = EwpFileVersion(w)
        If fv = "2" Then need7 = True
    Next

    If need7 Then
        picked = PickIar(inst, 7)
    Else
        picked = PickIar(inst, 0)
    End If

    If Len(picked) = 0 Then
        list = ""
        For Each p In inst.Keys
            list = list & vbCrLf & p & "  (" & inst(p) & ")"
        Next
        MsgBox "This workspace needs IAR 7.x (project file format version 2)," & vbCrLf & _
               "but no IAR 7 installation was found. Installed versions:" & list, _
               vbExclamation, "OpenIarWorkspace"
        WScript.Quit 1
    End If

    sh.Run """" & picked & "\common\bin\IarIdePm.exe"" """ & e & """", 1, False
Next
