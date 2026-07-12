# v1.0.4

- Rebuilt lifecycle detection around actual `PlayerObject` instances.
- Added support for extra menu players created by other Geode mods.
- Replaced unreliable `resetPlayer()` hooks with an independent menu-layer scanner.
- Rearms reused players when they teleport back to the left-side spawn area.
- Kills each icon at the first visible edge instead of halfway across the menu.
- Uses the real `MenuGameLayer::destroyPlayer()` path for every target.
- Verifies stat key `9` and applies exactly one fallback increment only when needed.
- Keeps actual level gameplay completely untouched.

# v1.0.3

- Tried pending-spawn detection after `MenuGameLayer::update()`.
- Still targeted only the built-in menu player.

# v1.0.2

- Hooked `resetPlayer()` directly.
- The recurring lifecycle could bypass the hook or run while the destroying state was set.

# v1.0.1

- Tried a timer/watchdog reset approach.
- Later icons could disappear without receiving a genuine counted death.

# v1.0.0

- Initial release.
