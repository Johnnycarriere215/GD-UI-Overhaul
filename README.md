# Synthwave UI

**A dark-glass synthwave HUD for Geometry Dash's menus and level select.**

Deep indigo glass, neon light, a perspective grid running to a striped sun, a persistent status bar, a floating navigation dock, and a two-column level select built around a big preview card. Pick **cyan, magenta, violet or classic GD blue** as the HUD accent. Everything is drawn in code and ships inside one `.geode`.

> [!IMPORTANT]
> This is a personal fork of [Lazer UI](https://github.com/kamol1dn/GD-lazer) by Kamol1dn, restyled from top to bottom. It is **not** the upstream mod, it is **not** on Geode's index, and it never contacts the upstream repository or installs upstream releases.
>
> Requires **GD 2.2091**, **Geode 6.1.0** and **Image Plus**. Windows and Android.

**Download:** [Synthwave UI v0.1.3](https://github.com/Johnnycarriere215/GD-UI-Overhaul/releases/latest) · [install guide](INSTALL.md) · [changelog](changelog.md)

## Screenshots

> These are **design previews rendered from this fork's implemented layout and palette**, not in-game captures: Geometry Dash cannot run in the build environment. They show the intended screens; responsive chrome (which toolbar items a given window keeps, mod tray contents) and browser font rasterisation can differ slightly.

### Main menu

![Synthwave UI main menu: neon grid, striped sun, glass status bar and six-slot dock](docs/screenshots/synthwave-main-menu.png)

### Level select

![Synthwave UI level select: level list on the left, large preview card on the right](docs/screenshots/synthwave-level-select.png)

### Command palette (`Ctrl+K`)

![Synthwave UI command palette with colour-coded commands and keyboard hints](docs/screenshots/synthwave-command-palette.png)

The HTML sources for the previews live in [`docs/mockups/`](docs/mockups/), so the layout can be inspected or re-rendered without launching the game.

## What it is

- **A synthwave skyline instead of GD's background.** A procedural perspective grid scrolls toward the horizon under a magenta sun, stars and low-poly pyramids. No background texture is bundled.
- **A status bar that stays put.** Player badge, five currency pills, wall clock, session timer, live FPS, music volume and a `Ctrl+F` level-search pill, all in one glass strip.
- **A floating dock for the things you actually use.** Icon Kit, Level Editor, Leaderboards, Community and Settings with `[1]`–`[5]` hotkeys, a touch-friendly Palette slot, and a separate tray where other mods' buttons sit.
- **A level select that leads with the level.** Searchable list on the left; difficulty face, title, creator, song, BPM, waveform, stats and a glowing Play button on the right. Saved, official, map-pack, gauntlet, daily/weekly/event and online lists all use it.
- **One palette everywhere.** Settings, level pages, profiles, leaderboards, quests, paths, shops, comments, popups, pause and results pick up the same glass-and-neon scheme.
- **A command palette that feels native.** `Ctrl+K` opens a searchable jump list with per-command accent colours, hover and keyboard navigation, `ENTER` to run, `ESC` to close. It scales itself down on short screens so every command stays visible, and it has touch entry points in the dock and level-select footer.
- **Four HUD accents, including a GD nostalgia preset.** Cyan by default, plus magenta and violet. **GD** swaps in classic Geometry Dash blue glass, blue and pink neon and green highlights, while the other presets keep the dark synthwave glass. The setting recolours the status bar, dock, level select, overlays, borders, selection highlights and the backdrop grid at once.

## Controls

| Input | Action |
|---|---|
| `Ctrl+K` | Open the command palette |
| `Ctrl+F` | Jump to level search |
| `1` – `5` | Icon Kit, Level Editor, Leaderboards, Community, Settings |
| `W` / `S` | Move through the level list |
| `Enter` | Play the selected level / confirm |
| `Escape` | Close the palette or current page |
| `Tab` | Left alone for other mods (e.g. Eclipse) |

Mouse, touch and controller all work; the dock and palette have tap targets sized for phones.

## Compatibility

The mod never removes GD's nodes. Vanilla menus are hidden, not deleted, and every button keeps its original action; Synthwave UI just gives it a new home.

| Mod | What happens |
|---|---|
| **Eclipse** (`eclipse.eclipse-menu`) | Untouched. Eclipse opens with `TAB` or its floating ball; Synthwave UI forwards unhandled keys to GD, so its shortcut still works, and its overlay draws over the menu normally. |
| **Geode** | The mods button moves into the dock's external tray. |
| **Globed** | The multiplayer button moves into the tray. |
| **Ventilla** (`joseii.ventilla`) | Its radio can replace menu music, and its button moves into the tray. |
| **Level Thumbnails** | Level art appears in the preview viewport, background and cards. |
| **Separate Dual Icons** | Player 2 icons appear on the account card and profiles. |
| **Better Progression** | Level badge and EXP bar appear on profiles. |
| **Other mods' buttons** | Buttons added to GD's side menus **or** directly to the hidden `main-menu` are rescued into the dock tray and still activate their original menu items. |

The command palette only calls the menu's existing handlers, so it cannot create a navigation path a mod hasn't already exposed.

## Install

1. Install **Geode 6.1.0** and **Image Plus** (`prevter.imageplus`) through Geode.
2. Download [`johnnycarriere.synthwave-ui.geode`](https://github.com/Johnnycarriere215/GD-UI-Overhaul/releases/latest/download/johnnycarriere.synthwave-ui.geode).
3. Drop it into `geode/mods/`, or use Geode's **Install From File**.
4. Start Geometry Dash.

The release asset is the **Windows** build. Builds for Android and macOS are produced by the CI workflow (`synthwave-ui` artifact) or locally:

```sh
export GEODE_SDK=/path/to/geode-sdk
geode build -p windows      # or -p android64 / android32 / mac-arm
```

Step-by-step Windows/Android instructions are in [INSTALL.md](INSTALL.md).

### Clean uninstall

Disable *Enable Synthwave UI* (or the whole mod in Geode) to get GD's own menus back, or delete `johnnycarriere.synthwave-ui.geode`. No `Resources/` file, sprite sheet, save file or executable is touched. The game reverts on the next start.

## Settings

| Setting | Effect |
|---|---|
| Enable Synthwave UI | Master switch; off leaves GD's own screens untouched |
| Synthwave backdrop | Grid, sun, horizon glow and pyramids |
| Top status bar | Header with profile, currencies, clock, FPS, volume and search |
| Bottom dock | Floating navigation dock, palette slot and mod tray |
| HUD accent | Cyan, magenta, violet or GD across the whole HUD (next menu load) |
| Quick command palette | Enables `Ctrl+K` and the palette entry points |
| Restyle popups / profiles | Dark-glass versions of GD's popups and full profile pages |
| Restyle pause and results | Optional in-level restyle (off by default) |
| Music player / Ventilla radio | Menu music from your levels or the radio |
| Background dim / blur / triangles | Tune the backdrop |
| UI scale | Percent; phones default to 150% |
| Intro and outro | Startup animation and quit sequence |

Settings marked *next menu load* apply when the menu is rebuilt.

## Safety

- **Runtime only.** No file in GD's `Resources/`, no sprite sheet and no executable is read, written or replaced. Fonts and sounds live in this mod's `resources/` and are declared in `mod.json`.
- **No `removeAllChildren()` on vanilla layers.** GD's layers keep running underneath, so progress, saving, accounts and other mods behave normally.
- **No gameplay hooks.** Only menu and UI layers are touched; physics, hitboxes and anti-cheat-sensitive functions are not.
- **No save or config writes** outside this mod's own Geode settings.
- **No self-updater.** This fork never downloads or installs upstream releases; update by replacing the `.geode`.

## Known limitations

- The screenshots above are **design previews**, not in-game captures. The UI was compiled, packaged and inspected, but not play-tested inside a running copy of Geometry Dash in this environment.
- The release asset is Windows-only; Android/macOS must be built from source or taken from CI.
- The older `.jpg` files in `docs/screenshots/` are from upstream Lazer UI and predate the restyle.
- Buttons added by other mods long after the menu finishes loading may need a menu reload before they appear in the tray.
- On 4:3 or very small windows, optional toolbar metrics and footer helpers hide automatically to keep the layout clear; search, Play, the level page, the dock and the palette stay available.

## Source layout

```
src/
  audio/              UI sounds, music player, audio analysis
  levels/             level library, packs, online lists
  integrations/       thumbnails and optional mods
  settings/           settings content and GD option mapping
  ui/core/            theme, glass boxes, text, dock, synthwave backdrop
  ui/menu/            main menu: buttons, status bar, background, overlays
  ui/overlays/        full-screen pages, command palette, pause, results, popups
  ui/select/          two-column level select
  ui/startup/         loading screen and intro
  update/             upstream update code, disabled in this fork
docs/mockups/         HTML sources for the preview images
tools/                icon font generator, settings audit, Android install script
```

## Credits

- **Lazer UI** by [Kamol1dn](https://github.com/kamol1dn): this fork is based on v0.7.3 and keeps its structure, hooks and features. All credit for the original design and implementation belongs there.
- Motion and layout adapted from [osu!](https://github.com/ppy/osu) and [osu-framework](https://github.com/ppy/osu-framework) (MIT).
- UI sounds from [osu-resources](https://github.com/ppy/osu-resources) by ppy Pty Ltd, [CC-BY-NC 4.0](https://creativecommons.org/licenses/by-nc/4.0/). This is why the mod must stay free.
- Font: [Outfit](https://github.com/Outfitio/Outfit-Fonts) (SIL Open Font License).
- Icons: [Font Awesome Free](https://fontawesome.com/) (icons CC BY 4.0, font SIL OFL).
- RobTop's level screenshots from the [Geometry Dash Wiki](https://geometry-dash.fandom.com/). Geometry Dash is RobTop Games'.

Not affiliated with or endorsed by RobTop Games, ppy, the Lazer UI project, or the Eclipse Menu team.
