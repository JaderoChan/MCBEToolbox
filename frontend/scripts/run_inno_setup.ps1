# AIGO: AI-Generated Only

<#
.SYNOPSIS
    通用 Inno Setup 打包脚本：根据已部署的程序目录生成 Windows 安装器。

.DESCRIPTION
    本脚本不包含任何项目专用常量，所有应用信息均通过参数传入，并以 /D 宏的形式转发给 ISCC：
      AppName、AppVersion、AppExeName、AppPublisher、AppURL、
      SourceDir、OutputDir、AppIcon、OutputBaseFilename、AppId
    脚本会读取 SourceDir 中的目标可执行文件，自动识别其 PE 架构（x32/x64/arm64）。

.PARAMETER InstallerScript
    .iss 安装脚本路径。

.PARAMETER SourceDir
    要打包的已部署程序目录。

.PARAMETER OutputDir
    安装器输出目录，默认为当前目录下的 dist。

.PARAMETER AppName
    应用显示名称。

.PARAMETER AppVersion
    应用版本号。

.PARAMETER AppExeName
    SourceDir 中应用程序可执行文件的文件名（例如 MyApp.exe）。

.PARAMETER AppPublisher
    应用发布者。

.PARAMETER AppURL
    应用主页地址。

.PARAMETER AppIcon
    应用图标路径（.ico）。

.PARAMETER AppId
    Inno Setup 的 AppId GUID（不含花括号），发布后需保持不变。

.PARAMETER OutputBaseFilename
    安装器文件名（不含扩展名），默认为 <exe 名>-<版本>-windows-<架构>-setup。

.PARAMETER IsccPath
    ISCC.exe 路径，省略时按 INNO_SETUP_DIR、常见安装位置和 PATH 自动查找。

.EXAMPLE
    powershell -ExecutionPolicy Bypass -File run_inno_setup.ps1 `
        -InstallerScript "installer.iss" `
        -SourceDir "build\frontend\bin" `
        -OutputDir "dist" `
        -AppName "My App" `
        -AppVersion "1.0.0" `
        -AppExeName "MyApp.exe" `
        -AppPublisher "MyCompany" `
        -AppURL "https://example.com" `
        -AppIcon "app.ico" `
        -AppId "00000000-0000-0000-0000-000000000000"
#>

param(
    [string]$InstallerScript = "",
    [string]$SourceDir = "",
    [string]$OutputDir = "",
    [string]$AppName = "",
    [string]$AppVersion = "",
    [string]$AppExeName = "",
    [string]$AppPublisher = "",
    [string]$AppURL = "",
    [string]$AppIcon = "",
    [string]$AppId = "",
    [string]$OutputBaseFilename = "",
    [string]$IsccPath = ""
)

$ErrorActionPreference = "Stop"

# 读取 PE 头中的 Machine 字段，判断可执行文件架构
function Get-ExeArchitecture {
    param([string]$Path)
    $stream = [System.IO.File]::OpenRead($Path)
    try {
        $reader = New-Object System.IO.BinaryReader($stream)
        $stream.Seek(0x3C, [System.IO.SeekOrigin]::Begin) | Out-Null
        $peOffset = $reader.ReadInt32()
        $stream.Seek($peOffset + 4, [System.IO.SeekOrigin]::Begin) | Out-Null
        $machine = $reader.ReadUInt16()
    } finally {
        $stream.Close()
    }
    switch ($machine) {
        0x014C { return "x32" }
        0x8664 { return "x64" }
        0xAA64 { return "arm64" }
        default { throw ("Unsupported PE machine type: 0x{0:X4}" -f $machine) }
    }
}

# 查找 ISCC.exe：优先显式参数，其次环境变量与常见安装位置，最后 PATH
function Find-Iscc {
    param([string]$Explicit)
    if ($Explicit) {
        if (-not (Test-Path -LiteralPath $Explicit)) {
            throw "ISCC.exe not found at: $Explicit"
        }
        return (Resolve-Path -LiteralPath $Explicit).Path
    }

    $hints = @()
    if ($env:INNO_SETUP_DIR) {
        $hints += $env:INNO_SETUP_DIR
    }
    $hints += @(
        "${env:ProgramFiles(x86)}\Inno Setup 7",
        "${env:ProgramFiles(x86)}\Inno Setup 6",
        "$env:ProgramFiles\Inno Setup 7",
        "$env:ProgramFiles\Inno Setup 6",
        "$env:LOCALAPPDATA\Programs\Inno Setup 7",
        "$env:LOCALAPPDATA\Programs\Inno Setup 6"
    )
    foreach ($dir in $hints) {
        if (-not $dir) { continue }
        $candidate = Join-Path $dir "ISCC.exe"
        if (Test-Path -LiteralPath $candidate) {
            return $candidate
        }
    }

    $command = Get-Command ISCC.exe -ErrorAction SilentlyContinue
    if ($command) {
        return $command.Source
    }

    throw "ISCC.exe (Inno Setup compiler) not found. Install Inno Setup, add it to PATH, or pass -IsccPath <path to ISCC.exe>."
}

# 校验必需参数
$required = @{
    InstallerScript = $InstallerScript
    SourceDir       = $SourceDir
    AppName         = $AppName
    AppVersion      = $AppVersion
    AppExeName      = $AppExeName
    AppPublisher    = $AppPublisher
    AppURL          = $AppURL
    AppIcon         = $AppIcon
    AppId           = $AppId
}
foreach ($key in $required.Keys) {
    if (-not $required[$key]) {
        throw "Parameter -$key is required."
    }
}

# 指定输出目录时直接使用，否则默认当前目录下的 dist
if (-not $OutputDir) {
    $OutputDir = Join-Path (Get-Location).Path "dist"
}

# 校验并解析各路径
if (-not (Test-Path -LiteralPath $SourceDir)) {
    throw "Source directory not found: $SourceDir"
}
$SourceDir = (Resolve-Path -LiteralPath $SourceDir).Path

$AppExePath = Join-Path $SourceDir $AppExeName
if (-not (Test-Path -LiteralPath $AppExePath)) {
    throw "$AppExeName not found in source directory: $SourceDir"
}
if (-not (Test-Path -LiteralPath $InstallerScript)) {
    throw "Installer script not found: $InstallerScript"
}
$InstallerScript = (Resolve-Path -LiteralPath $InstallerScript).Path
if (-not (Test-Path -LiteralPath $AppIcon)) {
    throw "Application icon not found: $AppIcon"
}
$AppIcon = (Resolve-Path -LiteralPath $AppIcon).Path

if (-not (Test-Path -LiteralPath $OutputDir)) {
    New-Item -ItemType Directory -Force -Path $OutputDir | Out-Null
}
# 解析可执行文件架构；未指定安装器文件名时按默认规则生成
$AppArch = Get-ExeArchitecture -Path $AppExePath
if (-not $OutputBaseFilename) {
    $exeBaseName = [System.IO.Path]::GetFileNameWithoutExtension($AppExeName)
    $OutputBaseFilename = "$exeBaseName-$AppVersion-windows-$AppArch-setup"
}

# 查找 ISCC.exe
$iscc = Find-Iscc -Explicit $IsccPath

Write-Host "Project    : $AppName $AppVersion ($AppArch)"
Write-Host "Source dir : $SourceDir"
Write-Host "Output dir : $OutputDir"
Write-Host "ISCC       : $iscc"

# 调用 ISCC，将项目信息以 /D 宏传入安装脚本
$isccArgs = @(
    "-DAppName=$AppName",
    "-DAppVersion=$AppVersion",
    "-DAppExeName=$AppExeName",
    "-DAppPublisher=$AppPublisher",
    "-DAppURL=$AppURL",
    "-DSourceDir=$SourceDir",
    "-DOutputDir=$OutputDir",
    "-DAppIcon=$AppIcon",
    "-DOutputBaseFilename=$OutputBaseFilename",
    "-DAppId=$AppId",
    $InstallerScript
)

& $iscc @isccArgs
if ($LASTEXITCODE -ne 0) {
    throw "ISCC.exe failed with exit code $LASTEXITCODE."
}

$installerPath = Join-Path $OutputDir "$OutputBaseFilename.exe"
Write-Host "Installer created: $installerPath"
