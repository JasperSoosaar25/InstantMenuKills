[![Build](https://github.com/JasperSoosaar25/InstantMenuKills/actions/workflows/build.yml/badge.svg)](https://github.com/JasperSoosaar25/InstantMenuKills/actions/workflows/build.yml)
[![Latest release](https://img.shields.io/github/v/release/JasperSoosaar25/InstantMenuKills?display_name=tag&sort=semver&style=flat-square)](https://github.com/JasperSoosaar25/InstantMenuKills/releases/latest)
[![License](https://img.shields.io/github/license/JasperSoosaar25/InstantMenuKills?style=flat-square)](LICENSE)
![Geometry Dash](https://img.shields.io/badge/Geometry%20Dash-2.2081-56bdf5?style=flat-square)
![Geode](https://img.shields.io/badge/Geode-5.8.1-7765dc?style=flat-square)
![Platform](https://img.shields.io/badge/platform-Windows-ffd84a?style=flat-square)

**Instantly bonks every icon entering the Geometry Dash main-menu background — and properly counts every single one.**

*Tiny mod. Maximum bonk energy.* ⚡

</div>

## ✨ What it does

Instant Menu Kills watches the animated main-menu background and destroys each incoming
`PlayerObject` as soon as it reaches the visible edge.

It is designed to work with:

- Geometry Dash's built-in menu player.
- Extra menu players created by other Geode mods.
- Reused player objects that teleport back to the left side after leaving the screen.
- The normal **Destroyed Players** statistic.
- Multiple menu icons appearing at the same time.

It only modifies `MenuGameLayer`. Your player inside actual levels is completely untouched.

## 🧸 Features

- **Continuous kills:** it does not stop after the first icon.
- **All-player support:** finds extra `PlayerObject`s added by menu customization mods.
- **Real death path:** calls Geometry Dash's own `MenuGameLayer::destroyPlayer()`.
- **Reliable counting:** verifies stat key `9` and adds one only when another mod suppresses
  the normal increment.
- **Instant edge detection:** kills icons on the first frame they reach the visible left edge.
- **Simple toggle:** enable or disable the mod from Geode settings.
- **Offline and lightweight:** no networking, accounts, or background services.

## 📦 Installation

1. Download the newest `.geode` file from
   [Releases](https://github.com/JasperSoosaar25/InstantMenuKills/releases/latest).
2. Open Geode's **Install From File** option and select the downloaded package.
3. Restart Geometry Dash when Geode asks.
4. Sit on the main menu and watch the counter climb. Bonk. Bonk. Bonk. :3

## 🛠️ Building locally

### Requirements

- Windows 11
- Geometry Dash 2.2081
- Geode SDK 5.8.1
- Geode CLI
- Visual Studio 2022 Build Tools with **Desktop development with C++**
- CMake 3.29 or newer
- Git

### One-click build

Run:

```bat
BUILD.bat
```

The helper automatically stages the project in a short path to avoid Windows/MSBuild's
260-character path problem:

```text
%USERPROFILE%\g\imk
```

The finished package is copied to:

```text
dist\jasper.instant_menu_kills.geode
```

More detail is available in [docs/BUILDING.md](docs/BUILDING.md).

## 🧠 How it works

The mod schedules an independent scanner on `MenuGameLayer`:

1. It recursively finds every `PlayerObject` in the menu layer.
2. It tracks each object's previous X position.
3. A large jump back to the left rearms that player for its next pass.
4. When the player reaches the visible edge, the mod temporarily points
   `MenuGameLayer::m_playerObject` at that exact object.
5. It calls the game's genuine `destroyPlayer()` function.
6. It checks the **Destroyed Players** statistic and only applies a fallback increment when
   another mod blocked the normal one.

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for the nerdy version.

## 🤝 Contributing

Bug fixes, compatibility improvements, and cozy little polish upgrades are welcome.

Please read [CONTRIBUTING.md](CONTRIBUTING.md) before opening a pull request. For bugs,
use the issue form and attach your latest Geode log plus the names of any menu-related mods.

## 💬 Support

Check [support.md](support.md) and [docs/TROUBLESHOOTING.md](docs/TROUBLESHOOTING.md)
before opening an issue.

## 📜 License

Instant Menu Kills is available under the [MIT License](LICENSE).

Geometry Dash belongs to RobTop Games. Geode belongs to the Geode team. This project is an
unofficial community mod and is not affiliated with or endorsed by either project.

<div align="center">

Made with C++, questionable amounts of testing, and one very determined menu icon. 💙⚡

</div>
