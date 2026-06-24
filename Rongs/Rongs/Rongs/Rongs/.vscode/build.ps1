param(
    [ValidateSet("Debug", "Release")]
    [string]$Configuration = "Release",

    [string]$Platform = "x64"
)

$ErrorActionPreference = "Stop"

$Root = Split-Path -Parent $PSScriptRoot
$Solution = Join-Path $Root "Erbium.sln"

$VswhereCandidates = @(
    (Join-Path ${env:ProgramFiles(x86)} "Microsoft Visual Studio\Installer\vswhere.exe"),
    (Join-Path $env:ProgramFiles "Microsoft Visual Studio\Installer\vswhere.exe")
) | Where-Object { $_ -and (Test-Path -LiteralPath $_) }

$MSBuild = $null
foreach ($Vswhere in $VswhereCandidates) {
    $Found = & $Vswhere -latest -requires Microsoft.Component.MSBuild -find "MSBuild\**\Bin\MSBuild.exe" | Select-Object -First 1
    if ($Found) {
        $MSBuild = $Found
        break
    }
}

if (-not $MSBuild) {
    $Command = Get-Command "msbuild.exe" -ErrorAction SilentlyContinue
    if ($Command) {
        $MSBuild = $Command.Source
    }
}

if (-not $MSBuild) {
    throw "MSBuild was not found. Install Visual Studio C++ build tools, then run this task again."
}

& $MSBuild $Solution "/p:Configuration=$Configuration" "/p:Platform=$Platform" "/m"
exit $LASTEXITCODE
