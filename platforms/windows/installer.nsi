; Campus Canteen POS - Windows Installer Script (NSIS)
!include "MUI2.nsh"

Name "Campus Canteen POS"
OutFile "..\..\dist\Campus_Canteen_Windows_Setup.exe"
InstallDir "$PROGRAMFILES\Campus Canteen"
InstallDirRegKey HKLM "Software\Campus Canteen" "Install_Dir"
RequestExecutionLevel admin

; Version Information
VIProductVersion "1.0.0.0"
VIAddVersionKey "ProductName" "Campus Canteen POS"
VIAddVersionKey "CompanyName" "UPES Campus Canteen Team"
VIAddVersionKey "LegalCopyright" "(C) 2026 UPES"
VIAddVersionKey "FileDescription" "Campus Canteen POS Standalone Installer"
VIAddVersionKey "FileVersion" "1.0.0.0"

; UI Settings
!define MUI_ABORTWARNING
!define MUI_WELCOMEPAGE_TITLE "Welcome to Campus Canteen POS Setup"
!define MUI_WELCOMEPAGE_TEXT "This wizard will install Campus Canteen POS Software on your computer.$\r$\n$\r$\n- Standalone POS Application$\r$\n- Smart Coupon Engine & Fast Billing$\r$\n- Encrypted Binary Database$\r$\n- Covert Admin Controls$\r$\n$\r$\nClick Next to continue."

; Pages
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!define MUI_FINISHPAGE_RUN "$INSTDIR\CampusCanteen_Windows.exe"
!define MUI_FINISHPAGE_RUN_TEXT "Launch Campus Canteen POS now"
!insertmacro MUI_PAGE_FINISH

; Uninstaller Pages
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES

!insertmacro MUI_LANGUAGE "English"

Section "Campus Canteen (Required)" SecCore
  SectionIn RO
  SetOutPath "$INSTDIR"
  
  File "..\..\CampusCanteen_Windows.exe"
  File "..\..\canteen_billing.exe"
  
  SetOutPath "$INSTDIR\public"
  File "..\..\public\index.html"
  
  SetOutPath "$INSTDIR"
  WriteUninstaller "$INSTDIR\uninstall.exe"
  
  ; Registry for Control Panel Add/Remove Programs
  WriteRegStr HKLM "Software\Campus Canteen" "Install_Dir" "$INSTDIR"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\CampusCanteen" "DisplayName" "Campus Canteen POS"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\CampusCanteen" "DisplayVersion" "1.0.0"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\CampusCanteen" "Publisher" "UPES Campus Canteen Team"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\CampusCanteen" "UninstallString" '"$INSTDIR\uninstall.exe"'
  WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\CampusCanteen" "NoModify" 1
  WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\CampusCanteen" "NoRepair" 1

  ; Shortcuts
  CreateDirectory "$SMPROGRAMS\Campus Canteen"
  CreateShortcut "$SMPROGRAMS\Campus Canteen\Campus Canteen POS.lnk" "$INSTDIR\CampusCanteen_Windows.exe" "" "$INSTDIR\CampusCanteen_Windows.exe" 0
  CreateShortcut "$SMPROGRAMS\Campus Canteen\Campus Canteen Terminal CLI.lnk" "$INSTDIR\canteen_billing.exe" "" "$INSTDIR\canteen_billing.exe" 0
  CreateShortcut "$SMPROGRAMS\Campus Canteen\Uninstall Campus Canteen.lnk" "$INSTDIR\uninstall.exe" "" "$INSTDIR\uninstall.exe" 0
  CreateShortcut "$DESKTOP\Campus Canteen POS.lnk" "$INSTDIR\CampusCanteen_Windows.exe" "" "$INSTDIR\CampusCanteen_Windows.exe" 0
SectionEnd

Section "Uninstall"
  DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\CampusCanteen"
  DeleteRegKey HKLM "Software\Campus Canteen"

  Delete "$DESKTOP\Campus Canteen POS.lnk"
  Delete "$SMPROGRAMS\Campus Canteen\Campus Canteen POS.lnk"
  Delete "$SMPROGRAMS\Campus Canteen\Campus Canteen Terminal CLI.lnk"
  Delete "$SMPROGRAMS\Campus Canteen\Uninstall Campus Canteen.lnk"
  RMDir "$SMPROGRAMS\Campus Canteen"

  Delete "$INSTDIR\CampusCanteen_Windows.exe"
  Delete "$INSTDIR\canteen_billing.exe"
  Delete "$INSTDIR\public\index.html"
  RMDir "$INSTDIR\public"
  Delete "$INSTDIR\uninstall.exe"
  RMDir "$INSTDIR"
SectionEnd
