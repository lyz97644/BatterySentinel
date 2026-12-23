#ifndef MyAppVersion
  #define MyAppVersion "1.3.0"
#endif

[Setup]
AppId={{BB6E0A46-FB6D-4555-9866-1DA125421953}
AppName=BatterySentinel
AppVersion={#MyAppVersion}
AppVerName=BatterySentinel v{#MyAppVersion}
AppPublisher=BatterySentinel
DefaultDirName={autopf}\BatterySentinel
DefaultGroupName=BatterySentinel
DisableProgramGroupPage=yes
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=dialog
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
WizardStyle=modern
SetupIconFile=..\assets\batterysentinel.ico
UninstallDisplayIcon={app}\BatterySentinel.exe
UninstallDisplayName=BatterySentinel v{#MyAppVersion}
Compression=lzma2/ultra64
SolidCompression=yes
OutputDir=..\dist
OutputBaseFilename=BatterySentinel-Setup-v{#MyAppVersion}
CloseApplications=force
CloseApplicationsFilter=BatterySentinel.exe,batterysentinel-cli.exe
RestartApplications=no

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[CustomMessages]
LaunchAfterInstall=立即启动 BatterySentinel
TaskAutostart=开机自动启动 BatterySentinel（静默驻留托盘）
TaskDesktopIcon=创建桌面快捷方式
DiagnosticsShortcut=BatterySentinel 设备诊断 (Diagnostics)
UninstallShortcut=卸载 BatterySentinel

[Tasks]
Name: "autostart"; Description: "{cm:TaskAutostart}"
Name: "desktopicon"; Description: "{cm:TaskDesktopIcon}"; Flags: unchecked

[InstallDelete]
Type: files; Name: "{app}\batterysentinel-add.exe"
Type: files; Name: "{autoprograms}\BatterySentinel\BatterySentinel 添加设备向导.lnk"

[Files]
Source: "..\build\BatterySentinel.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build\batterysentinel-cli.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "BatterySentinel-Diagnostics.cmd"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build\fonts\AnthropicSerifWebText.ttf"; DestDir: "{app}\fonts"; Flags: ignoreversion skipifsourcedoesntexist

[Icons]
Name: "{autoprograms}\BatterySentinel\BatterySentinel"; Filename: "{app}\BatterySentinel.exe"
Name: "{autoprograms}\BatterySentinel\{cm:DiagnosticsShortcut}"; Filename: "{app}\BatterySentinel.exe"; Parameters: "--diagnostics"; WorkingDir: "{app}"
Name: "{autoprograms}\BatterySentinel\{cm:UninstallShortcut}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\BatterySentinel"; Filename: "{app}\BatterySentinel.exe"; Tasks: desktopicon

[INI]
Filename: "{userappdata}\BatterySentinel\config.ini"; Section: "General"; Key: "AutostartInitialized"; String: "1"

[Run]
Filename: "{app}\BatterySentinel.exe"; Description: "{cm:LaunchAfterInstall}"; Flags: nowait postinstall skipifsilent; Check: InstalledVersionOK
Filename: "{app}\BatterySentinel.exe"; Flags: nowait skipifnotsilent; Check: InstalledVersionOK

[Code]
const
  WM_CLOSE_MSG = $0010;

var
  HadStartupPreference, WasStartupEnabled, StartupUnknown: Boolean;
  VersionChecked, VersionMatched: Boolean;

function InstalledVersionOK(): Boolean;
var
  Actual, Reason: String;
begin
  if not VersionChecked then
  begin
    VersionChecked := True;
    if not GetVersionNumbersString(ExpandConstant('{app}\BatterySentinel.exe'), Actual) then
      Actual := '未知';
    VersionMatched := Actual = '{#MyAppVersion}.0';
    if not VersionMatched then
    begin
      Reason := '安装未完成。主程序版本为 ' + Actual + '，应为 {#MyAppVersion}.0。请退出 BatterySentinel 后重新安装。';
      Log(Reason);
      SuppressibleMsgBox(Reason, mbError, MB_OK, IDOK);
      WizardForm.FinishedHeadingLabel.Caption := 'BatterySentinel 安装未完成';
      WizardForm.FinishedLabel.Caption := Reason;
    end;
  end;
  Result := VersionMatched;
end;

function GetCustomSetupExitCode(): Integer;
begin
  if InstalledVersionOK() then Result := 0 else Result := 1;
end;

function HasStartupPreference(): Boolean;
begin
  Result := GetIniInt('General', 'AutostartInitialized', 0, 0, 1,
                      ExpandConstant('{userappdata}\BatterySentinel\config.ini')) = 1;
end;

procedure InitializeWizard();
var
  Code: Integer;
begin
  HadStartupPreference := HasStartupPreference();
  if not HadStartupPreference then Exit;
  { Query the bundled build, even when upgrading a version without this switch. }
  ExtractTemporaryFile('BatterySentinel.exe');
  StartupUnknown := True;
  if Exec(ExpandConstant('{tmp}\BatterySentinel.exe'), '--startup-state', '', SW_HIDE,
          ewWaitUntilTerminated, Code) then
  begin
    StartupUnknown := (Code <> 10) and (Code <> 11);
    WasStartupEnabled := Code = 11;
  end;
  if StartupUnknown then
    Log('Startup state unavailable. Leaving existing startup entries untouched.')
  else if WasStartupEnabled then WizardSelectTasks('autostart')
  else WizardSelectTasks('!autostart');
end;

function ShouldAutostart(): Boolean;
begin
  if WizardSilent() and HadStartupPreference then Result := WasStartupEnabled
  else Result := WizardIsTaskSelected('autostart');
end;

procedure CloseRunningBatterySentinel();
var
  Hwnd: HWND;
  WaitLoop: Integer;
  ResultCode: Integer;
begin
  Hwnd := FindWindowByClassName('BatterySentinelAppCtrlWnd');
  if Hwnd <> 0 then
    PostMessage(Hwnd, WM_CLOSE_MSG, 0, 0);

  if (Hwnd <> 0) or CheckForMutexes('Local\BatterySentinelBatteryTraySingleInstance') then
  begin
    for WaitLoop := 1 to 30 do
    begin
      Sleep(100);
      if (FindWindowByClassName('BatterySentinelAppCtrlWnd') = 0) and
         (not CheckForMutexes('Local\BatterySentinelBatteryTraySingleInstance')) then
        Break;
      if WaitLoop = 10 then
      begin
        Hwnd := FindWindowByClassName('BatterySentinelAppCtrlWnd');
        if Hwnd <> 0 then
          PostMessage(Hwnd, WM_CLOSE_MSG, 0, 0);
      end;
    end;

    { Fallback: if a background HID poll delays graceful shutdown, force-close the old process }
    if (FindWindowByClassName('BatterySentinelAppCtrlWnd') <> 0) or
       CheckForMutexes('Local\BatterySentinelBatteryTraySingleInstance') then
    begin
      Exec(ExpandConstant('{sys}\taskkill.exe'), '/F /IM BatterySentinel.exe /T', '', SW_HIDE, ewWaitUntilTerminated, ResultCode);
      for WaitLoop := 1 to 20 do
      begin
        Sleep(100);
        if (FindWindowByClassName('BatterySentinelAppCtrlWnd') = 0) and
           (not CheckForMutexes('Local\BatterySentinelBatteryTraySingleInstance')) then
          Break;
      end;
    end;
  end;
end;

function InitializeSetup(): Boolean;
begin
  CloseRunningBatterySentinel();
  Result := True;
end;

function PrepareToInstall(var NeedsRestart: Boolean): String;
begin
  CloseRunningBatterySentinel();
  Result := '';
end;

function InitializeUninstall(): Boolean;
begin
  CloseRunningBatterySentinel();
  Result := True;
end;

procedure ConfigureStartup(Enable: Boolean);
var
  Args: String;
  Code: Integer;
begin
  if Enable then Args := '--startup-enable' else Args := '--startup-disable';
  if not Exec(ExpandConstant('{app}\BatterySentinel.exe'), Args, '', SW_HIDE, ewWaitUntilTerminated, Code)
     or (Code <> 0) then
  begin
    Log('Could not synchronize BatterySentinel startup entries.');
    SuppressibleMsgBox('无法完成开机自启设置，请检查任务计划程序和当前用户权限。', mbError, MB_OK, IDOK);
  end;
end;

procedure CurStepChanged(CurStep: TSetupStep);
begin
  if CurStep = ssPostInstall then
    if not StartupUnknown and InstalledVersionOK() then ConfigureStartup(ShouldAutostart());
end;

procedure CurUninstallStepChanged(CurUninstallStep: TUninstallStep);
begin
  if CurUninstallStep = usUninstall then ConfigureStartup(False);
  if CurUninstallStep = usPostUninstall then
    RegDeleteValue(HKEY_CURRENT_USER, 'Software\Microsoft\Windows\CurrentVersion\Run', 'BatterySentinel');
end;
