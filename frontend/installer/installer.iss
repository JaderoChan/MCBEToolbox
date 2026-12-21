#ifndef AppName
  #error AppName is not defined. Pass it with ISCC /DAppName=<name>.
#endif
#ifndef AppVersion
  #error AppVersion is not defined. Pass it with ISCC /DAppVersion=<version>.
#endif
#ifndef AppExeName
  #error AppExeName is not defined. Pass it with ISCC /DAppExeName=<exe name>.
#endif
#ifndef AppPublisher
  #error AppPublisher is not defined. Pass it with ISCC /DAppPublisher=<publisher>.
#endif
#ifndef AppURL
  #error AppURL is not defined. Pass it with ISCC /DAppURL=<url>.
#endif
#ifndef SourceDir
  #error SourceDir is not defined. Pass it with ISCC /DSourceDir=<deployment directory>.
#endif
#ifndef OutputDir
  #error OutputDir is not defined. Pass it with ISCC /DOutputDir=<output directory>.
#endif
#ifndef AppIcon
  #error AppIcon is not defined. Pass it with ISCC /DAppIcon=<icon file>.
#endif
#ifndef OutputBaseFilename
  #error OutputBaseFilename is not defined. Pass it with ISCC /DOutputBaseFilename=<file name without extension>.
#endif
#ifndef AppId
  #error AppId is not defined. Pass it with ISCC /DAppId=<GUID without braces>.
#endif

[Setup]
AppId={{{#AppId}}
AppName={#AppName}
AppVersion={#AppVersion}
AppVerName={#AppName} {#AppVersion}
AppPublisher={#AppPublisher}
AppPublisherURL={#AppURL}
AppSupportURL={#AppURL}
AppUpdatesURL={#AppURL}
DefaultDirName={autopf}\{#AppName}
DefaultGroupName={#AppName}
DisableProgramGroupPage=yes
UsePreviousAppDir=yes
PrivilegesRequired=admin
PrivilegesRequiredOverridesAllowed=dialog
ArchitecturesInstallIn64BitMode=x64compatible
OutputDir={#OutputDir}
OutputBaseFilename={#OutputBaseFilename}
SetupIconFile={#AppIcon}
UninstallDisplayIcon={app}\{#AppExeName}
UninstallDisplayName={#AppName} {#AppVersion}
Compression=lzma2/max
SolidCompression=yes
WizardStyle=modern

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "chinesesimplified"; MessagesFile: "compiler:Languages\ChineseSimplified.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Files]
Source: "{#SourceDir}\*"; DestDir: "{app}"; Excludes: "*.pdb,*.ilk,*.exp,*.lib"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\{#AppName}"; Filename: "{app}\{#AppExeName}"; IconFilename: "{app}\{#AppExeName}"
Name: "{autodesktop}\{#AppName}"; Filename: "{app}\{#AppExeName}"; IconFilename: "{app}\{#AppExeName}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#AppExeName}"; Description: "{cm:LaunchProgram,{#AppName}}"; Flags: nowait postinstall skipifsilent
