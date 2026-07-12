# Troubleshooting

## Only one icon is killed

Confirm the installed package is **v1.0.4** or newer. Older builds watched only Geometry
Dash's built-in menu player.

Remove every old copy of:

```text
jasper.instant_menu_kills.geode
```

Then install the newest package and restart the game.

## Icons disappear but the statistic does not increase

Open an issue and include:

- Geometry Dash version.
- Geode version.
- Instant Menu Kills version.
- Other menu-related mods and versions.
- Latest Geode log.
- Starting and ending **Destroyed Players** values.

The mod checks stat key `9`, but another mod may replace the stats hook.

## CMake says the mod targets the wrong Geode version

Make sure the installed SDK matches the `geode` value in `mod.json`.

For this release:

```text
5.8.1
```

Then delete the temporary build folder and rebuild:

```powershell
Remove-Item "$env:USERPROFILE\g\imk" -Recurse -Force
.\build.ps1
```

## MSBuild reports a 260-character path limit

Use `BUILD.bat` or `build.ps1`. The included helper builds from:

```text
%USERPROFILE%\g\imk
```

Do not run a manual CMake build from a deeply nested Downloads folder.

## The mod does not appear in Geode

- Confirm the file extension is `.geode`.
- Confirm the package is in Geode's mods folder or was installed with **Install From File**.
- Restart Geometry Dash.
- Check the latest Geode log for `jasper.instant_menu_kills`.
- Ensure no older duplicate package is taking precedence.

## Crash with another menu mod

Temporarily disable other menu-related mods one at a time. Once the conflict is identified,
open a compatibility issue and attach the log.
