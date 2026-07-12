# Contributing to Instant Menu Kills

Thanks for helping the tiny bonk machine become sturdier. 💙

## Good contributions

- Compatibility fixes for other menu-player mods.
- Crash fixes and null-safety improvements.
- Cleaner lifecycle detection.
- Build-system and documentation improvements.
- Small performance improvements that preserve behavior.

Large behavior changes should start as an issue so the approach can be discussed first.

## Development setup

1. Fork the repository.
2. Create a branch from `main`.
3. Install the Geode SDK version declared in `mod.json`.
4. Build with `BUILD.bat`.
5. Test on Geometry Dash 2.2081 with and without other menu-related mods.
6. Confirm that each visible menu death increases **Destroyed Players** exactly once.
7. Confirm that normal levels are unaffected.

## Code style

- Use C++20.
- Use four spaces for indentation.
- Prefer early returns over deeply nested conditions.
- Add comments for lifecycle or compatibility behavior that is not obvious.
- Keep hooks scoped to `MenuGameLayer` unless an issue explains why another class is needed.
- Do not manually increment stat `9` without first checking whether the real death already did it.

A `.clang-format` and `.editorconfig` are included.

## Pull requests

Please include:

- What changed.
- Why the old behavior was wrong.
- Which Geometry Dash and Geode versions were tested.
- Which other menu mods were enabled.
- Whether the stat increased exactly once per icon.
- A Geode log when the change involves a crash or compatibility problem.

Keep each pull request focused on one fix or feature.
