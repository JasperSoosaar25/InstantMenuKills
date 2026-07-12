$ErrorActionPreference = "Stop"
Set-Location $PSScriptRoot

Write-Host ""
Write-Host "Instant Menu Kills - Geometry Dash 2.2081 / Geode 5.8.1" -ForegroundColor Cyan
Write-Host "--------------------------------------------------------" -ForegroundColor Cyan

if (-not (Get-Command geode -ErrorAction SilentlyContinue)) {
    throw @"
The Geode CLI was not found.

Install it with:
  winget install GeodeSDK.GeodeCLI

Then restart PowerShell and run:
  geode sdk install
  geode sdk install-binaries
  geode config setup
"@
}

if (-not $env:GEODE_SDK) {
    throw @"
GEODE_SDK is not set.

Run:
  geode sdk install
  geode sdk install-binaries

Then close and reopen PowerShell.
"@
}

Write-Host "Geode CLI:" -ForegroundColor Green
geode --version
if ($LASTEXITCODE -ne 0) {
    throw "Unable to run the Geode CLI."
}

# Geode/CPM creates deeply nested dependency paths. Visual Studio/MSBuild still
# has components that fail at the legacy 260-character path limit, so always
# compile from a deliberately short staging directory.
$shortRoot = Join-Path $env:USERPROFILE "g\imk"
$shortBuild = Join-Path $shortRoot "build"

Write-Host ""
Write-Host "Preparing short build path: $shortRoot" -ForegroundColor Yellow

if (Test-Path $shortRoot) {
    Remove-Item $shortRoot -Recurse -Force
}
New-Item -ItemType Directory -Force -Path $shortRoot | Out-Null

# Copy only source/project files. Never copy an old build or output directory.
$itemsToCopy = @(
    "src",
    "CMakeLists.txt",
    "mod.json",
    "about.md",
    "changelog.md",
    "support.md",
    "logo.png",
    ".gitignore"
)

foreach ($item in $itemsToCopy) {
    $source = Join-Path $PSScriptRoot $item
    if (Test-Path $source) {
        Copy-Item $source $shortRoot -Recurse -Force
    }
}

Write-Host ""
Write-Host "Building the mod from the short path..." -ForegroundColor Yellow
Push-Location $shortRoot
try {
    geode build

    if ($LASTEXITCODE -ne 0) {
        throw "Geode build failed with exit code $LASTEXITCODE. The actual compiler/CMake error is shown above."
    }
}
finally {
    Pop-Location
}

$dist = Join-Path $PSScriptRoot "dist"
New-Item -ItemType Directory -Force -Path $dist | Out-Null

$packages = Get-ChildItem -Path $shortRoot -Recurse -File -Filter "jasper.instant_menu_kills.geode" |
    Sort-Object LastWriteTime -Descending

if (-not $packages) {
    throw "The build succeeded, but jasper.instant_menu_kills.geode could not be located."
}

$output = Join-Path $dist "jasper.instant_menu_kills.geode"
Copy-Item $packages[0].FullName $output -Force

Write-Host ""
Write-Host "BUILD COMPLETE!" -ForegroundColor Green
Write-Host "Package: $output" -ForegroundColor Green
Write-Host ""
Write-Host "The temporary short-path build folder is: $shortRoot" -ForegroundColor DarkGray
Write-Host "You can delete it after the build if you want." -ForegroundColor DarkGray
Write-Host ""
