# AIGO: AI-Generated Only

<#
.SYNOPSIS
    手动使用 Inno Setup 打包 MCBE Toolbox 的 Windows 安装器。

.DESCRIPTION
    在完成 Qt 部署（windeployqt）并精简目标目录中的依赖文件后运行。
    脚本会从 CMake 文件中读取项目信息，并转发给 run_inno_setup.ps1 完成打包。

.PARAMETER SourceDir
    要打包的已部署程序目录，默认为 build\frontend\bin。

.PARAMETER OutputDir
    安装器输出目录，默认为 dist。

.PARAMETER IsccPath
    ISCC.exe 路径，省略时按 INNO_SETUP_DIR、常见安装位置和 PATH 自动查找。

.EXAMPLE
    powershell -ExecutionPolicy Bypass -File frontend\scripts\create_installer.ps1

.EXAMPLE
    powershell -ExecutionPolicy Bypass -File frontend\scripts\create_installer.ps1 -SourceDir D:\dist\MCBEToolbox -OutputDir D:\dist
#>
param(
    [string]$SourceDir = "",
    [string]$OutputDir = "",
    [string]$IsccPath = ""
)

$ErrorActionPreference = "Stop"

$RepoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path

function Read-CMakeSetValue {
    param(
        [string]$Text,
        [string]$Name
    )
    if ($Text -match ("set\s*\(\s*" + [regex]::Escape($Name) + '\s+"([^"]*)"')) {
        return $Matches[1]
    }
    throw "Cannot find $Name in CMakeLists.txt."
}

# 从 CMake 文件中读取项目信息
$rootCMake = Get-Content -LiteralPath (Join-Path $RepoRoot "CMakeLists.txt") -Raw -Encoding UTF8
if ($rootCMake -notmatch "project\s*\(\s*(\w+)\s+VERSION\s+(\d+\.\d+\.\d+)") {
    throw "Cannot parse project name/version from CMakeLists.txt."
}
$ProjectName = $Matches[1]
$AppVersion  = $Matches[2]

$frontendCMake = Get-Content -LiteralPath (Join-Path $RepoRoot "frontend\CMakeLists.txt") -Raw -Encoding UTF8
$AppTitle     = Read-CMakeSetValue -Text $frontendCMake -Name "APP_TITLE"
$AppPublisher = Read-CMakeSetValue -Text $frontendCMake -Name "APP_ORGANIZATION"
$AppURL       = Read-CMakeSetValue -Text $frontendCMake -Name "APP_GITHUB_REPO_URL"

$AppId = "99eb691c-9b80-4a8b-8ad9-acb182f6b0af"

$AppExeName      = "$ProjectName.exe"
$InstallerScript = Join-Path $RepoRoot "frontend\installer\installer.iss"
$AppIcon         = Join-Path $RepoRoot "frontend\icon\app.ico"

if (-not $SourceDir) {
    $SourceDir = Join-Path $RepoRoot "build\frontend\bin"
}
if (-not $OutputDir) {
    $OutputDir = Join-Path $RepoRoot "dist"
}

$genericScript = Join-Path $PSScriptRoot "run_inno_setup.ps1"

& $genericScript `
    -InstallerScript $InstallerScript `
    -SourceDir $SourceDir `
    -OutputDir $OutputDir `
    -AppName $AppTitle `
    -AppVersion $AppVersion `
    -AppExeName $AppExeName `
    -AppPublisher $AppPublisher `
    -AppURL $AppURL `
    -AppIcon $AppIcon `
    -AppId $AppId `
    -IsccPath $IsccPath
