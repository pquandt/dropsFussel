Unicode true
RequestExecutionLevel user
!include "MUI2.nsh"
!include "x64.nsh"
!include "WinVer.nsh"

!define APP "Drops und Fussel"
!define KEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\DropsUndFussel"
!define SOURCE "..\build\Windows"
Name "${APP}"
OutFile "..\build\Drops-und-Fussel-Setup-x64.exe"
InstallDir "$LOCALAPPDATA\Programs\${APP}"
SetCompressor /SOLID lzma
ManifestDPIAware true
ShowInstDetails nevershow
ShowUninstDetails nevershow

!define MUI_ICON "pfote.ico"
!define MUI_UNICON "pfote.ico"
!define MUI_WELCOMEFINISHPAGE_BITMAP "katzen.bmp"
!define MUI_WELCOMEPAGE_TITLE "Drops und Fussel installieren"
!define MUI_WELCOMEPAGE_TEXT "Die beiden Kater ziehen auf deinem Desktop ein.$\r$\n$\r$\nDie App wird für dein Benutzerkonto installiert. Du findest sie danach im Startmenü unter „Drops und Fussel“.$\r$\n$\r$\nKlicke auf „Installieren“, um loszulegen."
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_INSTFILES
!define MUI_FINISHPAGE_TITLE "Die beiden sind eingezogen!"
!define MUI_FINISHPAGE_TEXT "Die orange Pfote findest du unten rechts in der Taskleiste, eventuell hinter dem kleinen Pfeil. Ein Rechtsklick öffnet das Menü mit „Beenden“."
!define MUI_FINISHPAGE_RUN "$INSTDIR\Katzen.exe"
!define MUI_FINISHPAGE_RUN_TEXT "Drops und Fussel jetzt starten"
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "German"

Function .onInit
  ${IfNot} ${RunningX64}
  ${OrIfNot} ${AtLeastWin10}
    MessageBox MB_OK|MB_ICONSTOP "Drops und Fussel benötigt Windows 10 oder 11 (64 Bit)." /SD IDOK
    Abort
  ${EndIf}
FunctionEnd

!macro CheckClosed
  retry:
  IfFileExists "$INSTDIR\Katzen.exe" 0 done
  ClearErrors
  FileOpen $0 "$INSTDIR\Katzen.exe" a
  IfErrors locked
  FileClose $0
  Goto done
  locked:
  MessageBox MB_RETRYCANCEL|MB_ICONEXCLAMATION "Bitte beende Drops und Fussel über die orange Pfote in der Taskleiste. Klicke dann auf „Wiederholen“." /SD IDCANCEL IDRETRY retry
  Abort
  done:
!macroend

; Nur mitgelieferte Dateien entfernen. Andere Dateien bleiben erhalten.
!macro AppFiles action
  !insertmacro ${action} "Katzen.exe"
  !insertmacro ${action} "Qt6Core.dll"
  !insertmacro ${action} "Qt6Gui.dll"
  !insertmacro ${action} "Qt6Widgets.dll"
  !insertmacro ${action} "libc++.dll"
  !insertmacro ${action} "libunwind.dll"
  !insertmacro ${action} "platforms\qwindows.dll"
  !insertmacro ${action} "platforms\qoffscreen.dll"
  !insertmacro ${action} "posen.bin"
  !insertmacro ${action} "Lizenzen\GPL-3.0-only.txt"
  !insertmacro ${action} "Lizenzen\LGPL-3.0-only.txt"
  !insertmacro ${action} "Lizenzen\LLVM-MinGW.txt"
  !insertmacro ${action} "Lizenzen\LZ4.txt"
  !insertmacro ${action} "Lizenzen\Hinweise.txt"
!macroend
!macro CopyOne path
  File "/oname=${path}" "${SOURCE}\${path}"
!macroend
!macro DeleteOne path
  Delete "$INSTDIR\${path}"
!macroend

Section
  !insertmacro CheckClosed
  SetOutPath "$INSTDIR"
  CreateDirectory "$INSTDIR\platforms"
  CreateDirectory "$INSTDIR\Lizenzen"
  File "pfote.ico"
  !insertmacro AppFiles CopyOne
  WriteUninstaller "$INSTDIR\Deinstallieren.exe"
  CreateShortcut "$SMPROGRAMS\${APP}.lnk" "$INSTDIR\Katzen.exe" "" "$INSTDIR\pfote.ico"
  WriteRegStr HKCU "${KEY}" "DisplayName" "${APP}"
  WriteRegStr HKCU "${KEY}" "DisplayIcon" "$INSTDIR\pfote.ico"
  WriteRegStr HKCU "${KEY}" "InstallLocation" "$INSTDIR"
  WriteRegStr HKCU "${KEY}" "UninstallString" '"$INSTDIR\Deinstallieren.exe"'
  WriteRegDWORD HKCU "${KEY}" "NoModify" 1
  WriteRegDWORD HKCU "${KEY}" "NoRepair" 1
  WriteRegDWORD HKCU "${KEY}" "EstimatedSize" 144000
SectionEnd

Section "Uninstall"
  !insertmacro CheckClosed
  Delete "$SMPROGRAMS\${APP}.lnk"
  !insertmacro AppFiles DeleteOne
  Delete "$INSTDIR\pfote.ico"
  Delete "$INSTDIR\Deinstallieren.exe"
  RMDir "$INSTDIR\platforms"
  RMDir "$INSTDIR\Lizenzen"
  RMDir "$INSTDIR"
  DeleteRegKey HKCU "${KEY}"
SectionEnd
