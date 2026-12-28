# Changelog

[Español](CHANGELOG.es.md)

## 1.15.0 — revision 1 — 2026-12-28

- Check for updates from the tray or Preferences. Daily checks are optional and off by default for new installations.
- Birdtray checks the matching Ubuntu channel and detects packaging revisions. It never installs updates on its own.
- Choose a standalone or APT-enabled installer on the website and check each file’s size and SHA-256 digest.

## 1.14.0 — Ubuntu 26.10 Stonking (amd64) — 2026-12-22

- Added [Ubuntu 26.10 downloads](https://wonderskydive.github.io/birdtray/stonking-en.html#downloads) alongside Ubuntu 26.04 LTS. Both builds use Birdtray 1.14.0, package revision 5. This release adds a distribution target and leaves application features unchanged.
- Built `1.14.0-5.stonking1` for Ubuntu 26.10. The signed APT repository now has separate `stonking` and `resolute` channels. Each channel offers packages for its own Ubuntu release.
- Extended automatic index renewal and integrity checks to both channels.
- All eight automated tests passed on Ubuntu 26.10. [Container tests](https://github.com/WonderSkydive/birdtray/actions/runs/51187818806) also covered installation, the APT upgrade from `+repo1` to `+repo2`, and removal. Graphical testing on a Kubuntu 26.10 Plasma desktop is still pending.

## 1.14.0 — Ubuntu 26.04 LTS Resolute · APT installer — 2026-12-22

- Added a [combined installer](https://wonderskydive.github.io/birdtray/en.html#downloads) that installs Birdtray and configures the signed repository. The standalone package remains available and leaves APT sources unchanged.
- The first repository update moves Birdtray from `1.14.0-5.resolute1+repo1` to `1.14.0-5.resolute1+repo2` and installs `birdtray-archive-keyring` version 2. APT can then update the public keys independently of Birdtray.
- Verified installation and upgrade through Discover on Kubuntu 26.04. Preferences, the tray icon, unread count and Thunderbird window controls continued to work.

## 1.14.0 — Ubuntu 26.04 LTS Resolute · Signed repository — 2026-12-21

- Launched the bilingual download site and [signed APT repository](https://wonderskydive.github.io/birdtray/apt/) for amd64, with instructions for setup, updates and removal.
- Published the corresponding sources and SHA-256 checksums alongside the downloads.

## 1.14.0 — Resolute — package revision 5 — 2026-12-10

This revision supports both **KDE Plasma Wayland and X11**. Window controls through KWin on Wayland were introduced on November 17. The fix in this revision applies specifically to X11.

- Recover automatic hiding on X11 after Thunderbird is restored outside Birdtray.
- Reconcile cached hidden state against the visible X11 window state.
- Add a simulated regression test that fails with the preceding implementation.
- Passed all eight automated tests. The test build was used on Kubuntu X11 for approximately five days without recurrence reported by the tester.

## 1.14.0 — Resolute — 2026-11-17

- Added Thunderbird window controls for KDE Plasma Wayland alongside X11.
- Updated English and Spanish text, help links and package metadata.

## 1.13.0 — Resolute / X11 — 2026-11-02

Community release based on Birdtray v1.11.4, commit `7261ff0`.

- Restore lost QFileSystemWatcher paths after index replacement or deletion.
- Use a 30-second recovery scan when the user's polling interval is zero.
- Bound read delays during continuous writes.
- Associate the watcher with the monitor thread and stop timers in that thread.
- Remove unconfigured paths and limit interval conversion.
- Add a monitor regression test with twelve checks.
- Package as `birdtray` using the standard executable and configuration paths.
- Identify the version and About dialog as the community Resolute / X11 edition.

Functional fixes are unchanged from the 1.12.0 edition tested on Kubuntu 26.04.
This release changes version numbering and documentation, retaining monitor behavior.

Debian version: `1.13.0-1~resolute1`.
Package filename: `birdtray_1.13.0-1.resolute1_x11_amd64.deb`.

### Observed limitation

After resume, Thunderbird may display a count different from the count persisted
in its local folder index. Birdtray reflects that index. In the investigated
case, opening the folder in Thunderbird corrected the discrepancy.
