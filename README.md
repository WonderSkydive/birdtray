# Birdtray for Thunderbird — X11 and Plasma Wayland

[Español](README.es.md) · [Website](https://wonderskydive.github.io/birdtray/en.html) · [Downloads](https://wonderskydive.github.io/birdtray/en.html#downloads) · [Install with APT](https://wonderskydive.github.io/birdtray/en.html#apt)

Birdtray shows Thunderbird's unread mail count in the system tray and lets you hide or restore its window. This community edition runs on **X11 and KDE Plasma Wayland** without a Thunderbird extension.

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

Community edition of Birdtray for **Ubuntu 26.04 Resolute (amd64)**, with support for **X11 and KDE Plasma Wayland**. Download the Debian package from [Releases](https://github.com/WonderSkydive/birdtray/releases/latest). The current package revision is `1.14.0-5.resolute1`.

### Signed APT repository

To receive updates through APT or Discover, [add the community repository](https://wonderskydive.github.io/birdtray/en.html#apt). This also works if you previously installed the `.deb` file. Then use Discover or run

```bash
sudo apt update && sudo apt install --only-upgrade birdtray birdtray-archive-keyring
```

### First installation via direct download

The standalone `.deb` does not add the APT repository. Unless you add it separately, download new versions manually.

1. Install Thunderbird first if you do not already have it. Open it and let it sync at least once so Birdtray can find its folder indexes.
2. Open the downloaded `birdtray_1.14.0-5.resolute1_amd64.deb` in Discover and select **Install**. For a terminal installation, run this from the download directory:

   ```sh
   sudo apt install ./birdtray_1.14.0-5.resolute1_amd64.deb
   ```

3. Launch **Birdtray** from the application menu. Right-click its system tray icon and select **Preferences**. In Birdtray’s **Advanced** tab, check that **Thunderbird command line** points to your Thunderbird executable. Change it if Thunderbird is installed elsewhere. Then use **Birdtray → Preferences → Monitor** to select the folders you want to track.
4. In the **Hide** tab, choose whether the tray icon should hide or restore Thunderbird and whether to hide its window when minimized.

### Updating an existing installation (.deb)

Quit Birdtray from the tray menu if it is running. If you enabled the option to close Thunderbird on exit, this will close Thunderbird too. Install the new package using Discover or the command above, then reopen Birdtray. The package reuses your existing preferences.

## What's new in 1.14.0

Package revision **5** fixes an occasional X11 issue where Thunderbird remained in the taskbar after minimizing. It recovers the cached hidden state after the window is restored outside Birdtray. The test build ran for approximately five days without recurrence reported by the tester.

Window controls on Plasma Wayland use KWin. X11 remains supported, and both sessions use the unread counter with the index-monitoring recovery introduced in the community edition. This release also updates English and Spanish interface text and packaging metadata.

## Build and support

See [Building Birdtray](BUILD.md) for build, test, and packaging instructions. For help, use [Discussions](https://github.com/WonderSkydive/birdtray/discussions). Report reproducible bugs in [Issues](https://github.com/WonderSkydive/birdtray/issues), including your desktop session and Thunderbird version.

## Credits and license

This community edition is maintained by WonderSkydive and builds on [Birdtray 1.11.4](https://github.com/gyunaev/birdtray/tree/v1.11.4). The KWin integration was inspired by [stark1tty/birdtray-wayland](https://github.com/stark1tty/birdtray-wayland). See [credits](CREDITS.md) and the [GPLv3 license](LICENSE.txt).

## Support the project

If you would like to support the work already done and the maintenance of this community edition, you can contribute here: [Support WonderSkydive](https://www.paypal.com/ncp/payment/KWEHYT4HDTARE)
