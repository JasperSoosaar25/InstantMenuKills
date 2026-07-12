# Releasing

## 1. Update versions

Keep these values identical:

- `mod.json` → `version`
- `CMakeLists.txt` → `project(... VERSION ...)`
- New top entry in `changelog.md`

Example:

```json
"version": "v1.0.5"
```

```cmake
project(InstantMenuKills VERSION 1.0.5)
```

## 2. Build locally

```powershell
.\build.ps1
```

Install the resulting package and test:

- Built-in menu player.
- Extra menu players from compatible menu mods.
- Destroyed Players increases once per death.
- The Enabled toggle.
- Entering and leaving an actual level.
- Returning to the menu.

## 3. Commit and push

```powershell
git add .
git commit -m "Release v1.0.5"
git push
```

## 4. Tag

The tag must exactly match `mod.json`.

```powershell
git tag v1.0.5
git push origin v1.0.5
```

The release workflow validates the version, builds the Windows package, uploads an artifact,
and creates the GitHub Release with generated notes.
