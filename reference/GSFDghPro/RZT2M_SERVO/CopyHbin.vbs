' Put the newest .hbin (Release or Debug, whichever is newer) onto the
' clipboard as a FILE, ready for Ctrl+V. Runs fully silent - no console
' window (wscript host). Only shows a message box when nothing is found.
' Path is derived from this script's own folder, so it stays relative.

Set sh  = CreateObject("WScript.Shell")
Set fso = CreateObject("Scripting.FileSystemObject")

base = fso.GetParentFolderName(WScript.ScriptFullName) & "\Project\Flex Software"
ps = "$f = Get-ChildItem -LiteralPath '" & base & "\Release\Exe','" & base & "\Debug\Exe' -Filter '*.hbin' -File -ErrorAction SilentlyContinue" _
   & " | Sort-Object LastWriteTime -Descending | Select-Object -First 1" _
   & "; if ($f) { Set-Clipboard -LiteralPath $f.FullName; exit 0 } else { exit 1 }"

rc = sh.Run("powershell -NoProfile -Command """ & ps & """", 0, True)

If rc <> 0 Then
    MsgBox "No .hbin found under:" & vbCrLf & base & "\{Release,Debug}\Exe" & vbCrLf & vbCrLf & _
           "Build the project first.", vbExclamation, "CopyHbin"
End If
