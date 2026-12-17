' Open the folder that holds the NEWEST .hbin (Release or Debug output,
' whichever is newer) in Explorer, with that hbin file pre-selected.
' Runs fully silent - no console window (wscript host); a message box is
' shown only when no .hbin can be found.
' Path is derived from this script's own folder, so it stays relative.

Set sh  = CreateObject("WScript.Shell")
Set fso = CreateObject("Scripting.FileSystemObject")

base = fso.GetParentFolderName(WScript.ScriptFullName) & "\Project\Flex Software"
ps = "$f = Get-ChildItem -LiteralPath '" & base & "\Release\Exe','" & base & "\Debug\Exe' -Filter '*.hbin' -File -ErrorAction SilentlyContinue" _
   & " | Sort-Object LastWriteTime -Descending | Select-Object -First 1" _
   & "; if ($f) { $f.FullName; exit 0 } else { exit 1 }"

tmp = fso.GetSpecialFolder(2) & "\" & fso.GetTempName
rc = sh.Run("cmd /c powershell -NoProfile -Command """ & ps & """ > """ & tmp & """ 2>&1", 0, True)

found = False
If rc = 0 And fso.FileExists(tmp) Then
    Set fh = fso.OpenTextFile(tmp, 1)
    hbin = Trim(fh.ReadAll)
    fh.Close
    If Len(hbin) > 0 Then found = True
End If
If fso.FileExists(tmp) Then fso.DeleteFile(tmp)

If found Then
    sh.Run "explorer.exe /select,""" & hbin & """", 1, False
Else
    MsgBox "No .hbin found under:" & vbCrLf & base & "\{Release,Debug}\Exe" & vbCrLf & vbCrLf & _
           "Build the project first.", vbExclamation, "OpenHbin"
End If
