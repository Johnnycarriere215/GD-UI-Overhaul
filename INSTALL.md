# Installing Synthwave UI

Synthwave UI is not on Geode's mod index, so you won't find it in Geode's in-game mod browser. You download one file from GitHub and install it yourself. This page walks through it step by step for **Windows** and **Android**, and says what to do on **macOS**.

> [!WARNING]
> Synthwave UI is an **alpha** for testing and can crash. Back up your save first (GD's account page: **Save**, or copy your save files), and report crashes with the crash log (see [When something goes wrong](#when-something-goes-wrong)).

**Contents**

- [What you need](#what-you-need)
- [Step 1: download the mod](#step-1-download-the-mod)
- [Windows](#windows)
- [Android](#android)
- [macOS](#macos)
- [First start](#first-start)
- [Updating](#updating)
- [Turning it off or uninstalling](#turning-it-off-or-uninstalling)
- [When something goes wrong](#when-something-goes-wrong)

## What you need

- **Geometry Dash 2.2091**, the current version. Steam on Windows and macOS, Google Play on Android. (This fork targets 2.2091 only. Still on 2.2081? Use the upstream Lazer UI v0.6.4 with Geode 5.)
- **Geode 6.1.0 or newer** (a Geode 6 version). Geode is the mod loader; Synthwave UI runs on top of it.
- One mod Synthwave UI needs, installed from inside Geode's own mod browser: **Image Plus**. The steps below cover when to install it.

iOS isn't supported.

## Step 1: download the mod

There is **one file for every supported platform**: `johnnycarriere.synthwave-ui.geode`. It holds three builds in one package (Windows, Android 32 and Android 64), so the same download works on a PC and on a phone. macOS is not supported; see [macOS](#macos).

1. Open the [Releases page](https://github.com/Johnnycarriere215/GD-UI-Overhaul/releases).
2. The release at the **top** is the newest. They're all marked "Pre-release", which is normal for this mod.
3. Under that release, open **Assets** and click `johnnycarriere.synthwave-ui.geode` to download it.

Keep the file's name and its `.geode` ending. If your browser saved it as `johnnycarriere.synthwave-ui.geode.zip`, rename it back to `johnnycarriere.synthwave-ui.geode`.

**Want something newer than the latest release?** Every change gets built on the [Actions page](https://github.com/Johnnycarriere215/GD-UI-Overhaul/actions). Open the newest run with a green check, scroll to **Artifacts** and download `synthwave-ui`. You need to be signed in to GitHub for this. It downloads as a `.zip`: open it and take the `johnnycarriere.synthwave-ui.geode` out. These builds are less tested than releases.

## Windows

### 1. Install Geode

If you already have Geode (you see a Geode button on GD's main menu), skip to step 2.

1. Close Geometry Dash.
2. Go to [geode-sdk.org](https://geode-sdk.org/) and download the installer for Windows.
3. Run it. It finds your Steam copy of GD by itself; if it doesn't, point it at the folder that contains `GeometryDash.exe`.
4. Start GD. A Geode loading bar on startup and a Geode button on the main menu mean it worked.

### 2. Install Image Plus

1. On GD's main menu, press the **Geode** button.
2. Open the **Download** tab and search for **Image Plus**. Install it.
3. Restart GD when Geode asks.

### 3. Install Synthwave UI

**The easy way, from inside GD:**

1. Press the **Geode** button on the main menu.
2. Press the **gear** button in Geode's mod list. This opens Geode's own settings.
3. Press **Install From File**. The first time, Geode shows a note about manually installed mods: press OK, then press **Install From File** again.
4. Pick the `johnnycarriere.synthwave-ui.geode` you downloaded.
5. Restart GD.

**Or copy it into the mods folder yourself:**

1. Close GD.
2. In Steam, right-click Geometry Dash, then **Manage > Browse local files**.
3. Open the `geode` folder, then `mods`.
4. Copy `johnnycarriere.synthwave-ui.geode` into it.
5. Start GD.

The mods folder is also one button away inside GD: Geode's settings (step 2 above) have **Open Mods Folder**.

Continue with [First start](#first-start).

## Android

### 1. Install Geode

If you already open GD through the Geode launcher, skip to step 2.

1. You need the full Geometry Dash from Google Play, version 2.2091. Lite isn't supported.
2. Go to [geode-sdk.org](https://geode-sdk.org/) on your phone and download the **Geode launcher** app for Android. Your phone will ask you to allow installing apps from your browser: allow it for this install.
3. Open the Geode launcher and follow its setup. It uses your installed copy of GD.
4. From now on, **always start GD from the Geode launcher**, not from GD's own icon. Starting it from GD's icon runs it without any mods.

### 2. Install Image Plus

1. Start GD from the Geode launcher.
2. On the main menu, tap the **Geode** button.
3. Open the **Download** tab, search for **Image Plus** and install it.
4. Restart GD when Geode asks.

### 3. Install Synthwave UI

**The easy way, from inside GD:**

1. Download `johnnycarriere.synthwave-ui.geode` on your phone ([Step 1](#step-1-download-the-mod)). It lands in your **Downloads**.
2. Start GD from the Geode launcher and tap the **Geode** button.
3. Tap the **gear** button in Geode's mod list. This opens Geode's own settings.
4. Tap **Install From File**. The first time, Geode shows a note about manually installed mods: tap OK, then tap **Install From File** again.
5. Android's file picker opens. Go to **Downloads** and pick `johnnycarriere.synthwave-ui.geode`.
6. Restart GD: close it fully (swipe it away from your recent apps), then open it again from the Geode launcher.

**Or copy it with a file manager:**

1. Close GD fully.
2. In a file manager, open your phone's internal storage, then `Android/media/com.geode.launcher/game/geode/mods`.
3. Copy `johnnycarriere.synthwave-ui.geode` into it.
4. Start GD from the Geode launcher.

Some file managers can't open `Android/media`. Use the in-game way above if yours can't.

### Phone notes

- The menus are bigger on phones by default (UI scale 150%). Change it in Synthwave UI settings under **Layout > UI scale**.
- The background follows your phone's tilt instead of a mouse. Turn it off with **Tilt parallax**.
- The osu! cursor is a PC thing and doesn't appear on phones.

Continue with [First start](#first-start).

## macOS

This fork builds **Windows and Android only**. GD 2.2091's macOS bindings are still incomplete upstream, so the release file has no Mac build in it. On a Mac, use the upstream [Lazer UI v0.6.4](https://github.com/kamol1dn/GD-lazer/releases) with GD 2.2081 and Geode 5 instead.

## First start

1. GD starts with a black loading screen and a spinner, then Synthwave UI's intro. Click or tap the big logo to go to the menu.
2. The main menu is the button bar in the middle: **settings**, **play**, **create**, **browse**, **icons** and **exit**. Play opens your levels (classic, platformer, daily, weekly, event), browse opens online levels, create opens your own levels and lists.
3. The synthwave status bar along the top shows your profile and currencies on the left, and the clock, FPS, volume, search and menu buttons on the right. The floating dock at the bottom has Icon Kit, Level Editor, Leaderboards, Community and Settings on `[1]`–`[5]`; other mods' buttons sit in its separated tray.
4. In level select, the list is on the left and the selected level's preview card is on the right. Use `W`/`S` or the mouse to move, `Enter` to play, `Ctrl+F` to search and `Ctrl+K` for the command palette.
4. **Settings** has both Synthwave UI's options and GD's own. Use the search box at the top to find anything.

Things worth knowing:

- **The synthwave pause menu and results screen are off by default.** Turn them on in settings with **Pause and results**.
- The menu plays songs from levels you've downloaded. Turn it off with **Menu music player** if you want GD's menu loop.
- **Level Thumbnails** (`cdc.level_thumbnails`, from Geode's mod browser) is optional but recommended: it puts each level's picture on song select, the level page and the background.

## Updating

This fork **does not update itself**, and it never contacts the upstream Lazer UI repository. To update, download the new `johnnycarriere.synthwave-ui.geode` from this fork's Releases or Actions page and **replace** the old file in the mods folder (same name, overwrite it). Don't keep two copies of it in the mods folder.

On Android, close GD fully after updating (swipe it away from recent apps) and open it again from the Geode launcher.

## Turning it off or uninstalling

- **Turn it off for a while:** in Geode's mod list, disable Synthwave UI, or open its settings there and switch off **Enable Synthwave UI**. Restart GD.
- **Uninstall:** in Geode's mod list, open Synthwave UI and uninstall it, or delete `johnnycarriere.synthwave-ui.geode` from the mods folder. Restart GD.

Your GD progress is GD's own save. Synthwave UI doesn't touch it, so removing the mod leaves your levels, stars and icons as they were.

## When something goes wrong

**GD crashed.** Geode tells you on the next start. The crash log is in Geode's `crashlogs` folder, next to `mods` (Windows: `Geometry Dash/geode/crashlogs`; Android: `Android/media/com.geode.launcher/game/geode/crashlogs`; macOS: inside `Geometry Dash.app/Contents/geode/crashlogs`). [Open an issue](https://github.com/Johnnycarriere215/GD-UI-Overhaul/issues) with that file and what you were doing.

**The menus still look like normal GD.**
- Check that Synthwave UI is in Geode's mod list and enabled.
- If Geode lists it with a problem, it's usually a missing dependency: install **Image Plus** from Geode's mod browser and restart.
- "Unsupported version" means GD or Geode is older than what Synthwave UI needs. Update both.
- On Android, make sure you started GD from the Geode launcher.

**"Invalid file" when installing.** The download got broken or renamed. Download it again and make sure it ends in `.geode`.

**An update didn't seem to apply.** Restart GD once more. On Android, close it from recent apps first. If it's still the old version (the **Check for updates** button in Synthwave UI settings shows the version you're running), replace the file by hand as described in [Updating](#updating).

**Another mod's menu or button is missing or misbehaves with Synthwave UI.** Synthwave UI replaces GD's menus, so mods that add buttons there can end up somewhere else (most move to the toolbar or the matching page) or not show at all. [Open an issue](https://github.com/Johnnycarriere215/GD-UI-Overhaul/issues) and name the mod.
