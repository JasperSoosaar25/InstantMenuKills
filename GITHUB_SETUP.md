# GitHub Repository Setup

Use these exact details for the polished public repository.

## Repository

**Name**

```text
InstantMenuKills
```

**Description**

```text
A cozy little Geode mod that instantly destroys every Geometry Dash main-menu icon—and counts every one.
```

**Topics**

```text
geometry-dash
geode
geode-mod
geometry-dash-mod
cpp
windows
modding
menu
open-source
```

## Create and upload

Create a new **public** repository named `InstantMenuKills`.

Do not ask GitHub to add a README, license, or `.gitignore`; this package already includes
all three.

From PowerShell inside this folder:

```powershell
git init
git add .
git commit -m "Initial release: Instant Menu Kills v1.0.4"
git branch -M main
git remote add origin https://github.com/JasperSoosaar25/InstantMenuKills.git
git push -u origin main
```

## Create the first automatic release

The release workflow requires the Git tag to match the version in `mod.json`.

```powershell
git tag v1.0.4
git push origin v1.0.4
```

GitHub Actions will build the Windows `.geode` package and publish a release automatically.

## Social preview

In the repository:

1. Open **Settings**.
2. Open **General**.
3. Find **Social preview**.
4. Upload:

```text
assets/social-preview.png
```

## Recommended repository settings

- Enable **Issues**.
- Enable **Discussions** for ideas and questions.
- Keep **Actions** enabled.
- Enable **Automatically delete head branches** after pull requests merge.
- Enable **Private vulnerability reporting** when available.
- Add branch protection for `main` after the first successful build:
  - Require a pull request before merging.
  - Require the `Build Windows mod` check.
  - Require branches to be up to date before merging.
- Disable the wiki unless you plan to maintain it.

## Labels worth creating

```text
bug
enhancement
compatibility
documentation
dependencies
good first issue
help wanted
needs log
cannot reproduce
ignore-for-release
```

## Important

The URLs in `mod.json`, badges, issue templates, and documentation are already configured
for:

```text
https://github.com/JasperSoosaar25/InstantMenuKills
```

Using another repository name requires changing those URLs.
