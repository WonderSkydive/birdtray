# Birdtray for Thunderbird — WonderSkydive Community Edition

![Version 1.15.0](https://img.shields.io/badge/Version-1.15.0-00796b) ![APT 26.04 442.7 KiB](https://img.shields.io/badge/APT%2026.04-442.7%20KiB-365d91) ![License GPLv3](https://img.shields.io/badge/License-GPLv3-00796b) ![GitHub](https://img.shields.io/github/last-commit/WonderSkydive/birdtray/main) [![DEB downloads](https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FWonderSkydive%2Fbirdtray%2Fbirdtray-stats%2Fdownloads.json&label=DEB%20downloads)](https://github.com/WonderSkydive/birdtray/releases)

[Español](README.es.md) · [Website](https://wonderskydive.github.io/birdtray/en.html) · [Downloads](https://wonderskydive.github.io/birdtray/en.html#downloads) · [Install with APT](https://wonderskydive.github.io/birdtray/en.html#apt)

Birdtray shows Thunderbird's unread mail count in the system tray and lets you hide or restore its window. This community edition runs on **X11 and KDE Plasma Wayland** without a Thunderbird extension.

**WonderSkydive** maintains this edition based on [Birdtray 1.11.4 by George Yunaev and contributors](https://github.com/gyunaev/birdtray/tree/v1.11.4). Versions [1.13.0 and 1.14.0](CHANGELOG.md) belong to the same community edition, which has its own version numbering.

## Features

- Monitor selected mail folders and use different counter colors for different accounts.
- Animate the tray icon for new mail or snooze notifications.
- Hide or restore Thunderbird from the tray, including automatically hiding a minimized window.
- Optionally start Thunderbird with Birdtray, reopen it from the tray, or close it when Birdtray exits.
- Customize the tray icon and create messages from email templates.

## Screenshot

[![Birdtray 1.14.0 preferences on KDE Plasma](https://wonderskydive.github.io/birdtray/assets/birdtray-general.png)](https://wonderskydive.github.io/birdtray/en.html#features)

System tray · ![0](https://wonderskydive.github.io/birdtray/assets/birdtray-tray-empty.png) No unread messages · ![3](https://wonderskydive.github.io/birdtray/assets/birdtray-tray.png) 3 unread messages

## Download and install

Choose the package for your Ubuntu release. [26.04 LTS · Resolute](https://wonderskydive.github.io/birdtray/en.html#downloads) · [26.10 · Stonking](https://wonderskydive.github.io/birdtray/stonking-en.html#downloads)

The instructions below are for Ubuntu 26.04.

Community edition of Birdtray for **Ubuntu 26.04 LTS and 26.10 (amd64)**, with support for **X11 and KDE Plasma Wayland**.

### [Download Birdtray + APT repository (.deb)](https://github.com/WonderSkydive/birdtray/releases/download/v1.15.0/birdtray_1.15.0-1.resolute1%2Brepo1_amd64.deb) · Recommended

This package installs Birdtray and adds the signed community repository. If the repository is already enabled, update through Discover.

1. Quit Birdtray if it is running. Open the +repo1 file in Discover and select Install.
2. In Discover, open Updates and select Refresh. If Birdtray does not appear, reopen Discover.
3. Apply the +repo2 update together with birdtray-archive-keyring. This package keeps the public key up to date. Then start Birdtray.

[Manual APT installation](https://wonderskydive.github.io/birdtray/en.html#manual) · [Update and uninstall](https://wonderskydive.github.io/birdtray/en.html#update)

### [Download Birdtray only (.deb)](https://github.com/WonderSkydive/birdtray/releases/download/v1.15.0/birdtray_1.15.0-1.resolute1_amd64.deb)

Standalone installation. This does not add the repository. Download new versions manually. Open the package with Discover or run the following in your download directory

```bash
sudo apt install ./birdtray_1.15.0-1.resolute1_amd64.deb
```

[Source code](https://wonderskydive.github.io/birdtray/downloads/1.15.0-1/resolute/birdtray-1.15.0-resolute-r1-sources.tar.gz) · [APT packaging](https://wonderskydive.github.io/birdtray/downloads/1.15.0-1/resolute/birdtray-1.15.0-resolute-r1-apt-sources.tar.gz) · [SHA-256](https://wonderskydive.github.io/birdtray/downloads/1.15.0-1/resolute/SHA256SUMS) · [Signature](https://wonderskydive.github.io/birdtray/downloads/1.15.0-1/resolute/SHA256SUMS.asc)

### First-time setup for either option

1. Install Thunderbird first if you do not already have it. Open it and let it sync at least once so Birdtray can find its folder indexes.
2. Launch **Birdtray** from the application menu. Right-click its system tray icon and select **Preferences**. In Birdtray’s **Advanced** tab, check that **Thunderbird command line** points to your Thunderbird executable. Change it if Thunderbird is installed elsewhere. Then use **Birdtray → Preferences → Monitor** to select the folders you want to track.
3. In the **Hide** tab, choose whether the tray icon should hide or restore Thunderbird and whether to hide its window when minimized.

### Updating an existing installation (.deb)

Quit Birdtray from the tray menu if it is running. If you enabled the option to close Thunderbird on exit, this will close Thunderbird too. Install the new package using Discover or the command above, then reopen Birdtray. The package reuses your existing preferences.

## What's new in 1.15.0 · revision 1

- Check for updates from the tray or Preferences. Daily checks are optional and off by default for new installations.
- Birdtray checks the matching Ubuntu channel and detects packaging revisions. It never installs updates on its own.
- Choose a standalone or APT-enabled installer on the website and check each file’s size and SHA-256 digest.

## Build and support

See [Building Birdtray](BUILD.md) for build, test, and packaging instructions. For help, use [Discussions](https://github.com/WonderSkydive/birdtray/discussions). Report reproducible bugs in [Issues](https://github.com/WonderSkydive/birdtray/issues), including your desktop session and Thunderbird version.

## Credits and license

The KWin integration was inspired by [stark1tty/birdtray-wayland](https://github.com/stark1tty/birdtray-wayland). See [credits](CREDITS.md) and the [GPLv3 license](LICENSE.txt).

## Support the project

If you would like to support the work already done and the maintenance of this community edition, you can contribute here: [Support WonderSkydive](https://www.paypal.com/ncp/payment/KWEHYT4HDTARE)
