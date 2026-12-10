# Changelog

[Español](CHANGELOG.es.md)

## 1.14.0 — Resolute — package revision 5 — 2026-12-10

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
