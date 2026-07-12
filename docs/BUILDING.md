# Building on Windows

## Requirements

- Windows 11
- Geometry Dash 2.2081
- Geode SDK 5.8.1
- Geode CLI
- Visual Studio 2022 Build Tools
- Desktop development with C++
- CMake 3.29+
- Git

## Install the Geode CLI

```powershell
winget install GeodeSDK.GeodeCLI
```

Restart PowerShell, then run:

```powershell
geode sdk install
geode sdk install-binaries
geode config setup
```

## Build

From the repository root:

```powershell
.\build.ps1
```

or:

```text
BUILD.bat
```

The script compiles from:

```text
%USERPROFILE%\g\imk
```

Geode and CPM create deeply nested dependency directories. Building from this short path
avoids legacy Windows/MSBuild path-length failures.

The finished file is copied to:

```text
dist\jasper.instant_menu_kills.geode
```

## Clean build

The helper removes the temporary short-path project before every build. To clean manually:

```powershell
Remove-Item "$env:USERPROFILE\g\imk" -Recurse -Force
Remove-Item ".\dist" -Recurse -Force -ErrorAction SilentlyContinue
```

## CI build

`.github/workflows/build.yml` uses the Geode version declared in `mod.json` and uploads the
compiled package as a GitHub Actions artifact.
