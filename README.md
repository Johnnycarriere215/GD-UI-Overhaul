# Synthwave UI

A calm, system-styled HUD for Geometry Dash's menus and level select.

Grey glass, one accent colour, rounded sheets with hairline edges, a top bar with navigation tabs, a floating dock, and a two-column level select built around a large preview card. Everything is drawn in code and ships in one `.geode` file.

**Version v0.1.11** · [Download](https://github.com/Johnnycarriere215/GD-UI-Overhaul/releases) · [Install guide](INSTALL.md) · [Changelog](changelog.md)

> [!IMPORTANT]
> Synthwave UI is a personal fork of [Lazer UI](https://github.com/kamol1dn/GD-lazer) by Kamol1dn. It is **not** the upstream mod, it is **not** on Geode's index, and it never contacts the upstream repository or installs upstream releases.
>
> Needs **Geometry Dash 2.2091**, **Geode 6.1.0** and **Image Plus** (`prevter.imageplus`). Windows and Android.

## What you get

### The shell

- **A quiet backdrop.** A charcoal wash, a little darker at the bottom, with a soft light from above. No bundled background image, and nothing moves behind the content.
- **A top bar that stays put.** Your profile, the navigation tabs (Play, Icons, Quests, Stats, Gauntlets, Packs, Settings) with the open page lit, the currency chips, the clock, FPS, music volume and a search pill in one glass strip. The bar lays itself out by priority: as the window narrows the clock, then FPS, then volume, then the chips, then the search drop out, and the tabs shrink before they hide. Tooltips near an edge slide back inside the window.
- **A floating dock.** Icon kit, Editor, Ranks, Online and Settings on `[1]`–`[5]`, a Palette slot for touch, and a separate tray for the buttons Geode and other mods add.

### The main menu

- **Logo and buttons that unfold.** The button bar grows out from behind the logo. **Play**, **Create** and **Browse** open submenus; **Icons** leaves for the icon kit; **Settings** sits left of the logo.
- **Glass plates.** Each button is a rounded plate with a hairline edge that shows faintly through to the waves, lit from the top, with the name under its icon.
- **A crowded row that fits.** A submenu with many buttons narrows them so the last one still fits, with a margin at the window edge.

### Level select

- **The level comes first.** A searchable list on the left; difficulty face, title, creator, song, BPM, waveform, stats and one accent Play button on the right.
- **Every kind of level.** Saved, official, map packs, gauntlets, daily, weekly, event and online lists all use the same two-column screen.
- **An empty list that explains itself.** A search with no match shows a small sheet with **Clear search** instead of an empty column.
- **It opens where you left it.** Each kind of level keeps its tab, folder, sort and selected level, so the list comes back to your place after a restart.
- **Recent searches.** With the search box focused and empty, your last searches show as chips under it. One tap fills the box in.
- **The wheel only scrolls.** It moves the list or the level details, never a volume.

### Everywhere else

- **One palette.** Settings, level pages, profiles, leaderboards, quests, paths, shops, comments, popups, pause and results use the same neutral glass and one accent colour.
- **A command palette that feels native.** `Ctrl+K` opens a searchable jump list with per-command colours, hover and keyboard navigation, `Enter` to run and `Escape` to close. It scales down on short screens and has touch entry points in the dock and the level-select footer.
- **A music player.** Instead of the menu theme, play the songs of your downloaded levels and show the playing level's thumbnail as the menu background, or let Ventilla's radio take over.

## Screenshots

These are **previews rendered from this fork's own layout and palette**, not in-game captures. They show the intended screens; a real window can differ in small ways (which toolbar items it keeps, the contents of the mod tray, font rasterisation).

### Main menu

![Main menu: charcoal backdrop, glass top bar, logo and glass button plates](docs/screenshots/synthwave-main-menu.png)

### Level select

![Level select: level list on the left, large preview card on the right](docs/screenshots/synthwave-level-select.png)

### Command palette

![Command palette with colour-coded commands and keyboard hints](docs/screenshots/synthwave-command-palette.png)

The HTML sources are in [`docs/mockups/`](docs/mockups/), so the layout can be opened or rendered again without the game. The older `.jpg` files in `docs/screenshots/` come from upstream Lazer UI and show the look before this restyle.

## Install

1. Install **Geode 6.1.0** and **Image Plus** through Geode.
2. Open the [releases page](https://github.com/Johnnycarriere215/GD-UI-Overhaul/releases) and download `johnnycarriere.synthwave-ui.geode` from the release at the top, which is the newest.
3. Put the file in GD's `geode/mods/` folder, or use Geode's **Install From File**.
4. Start Geometry Dash.

Step-by-step Windows and Android instructions are in [INSTALL.md](INSTALL.md).

**One file covers every supported platform.** The released `.geode` holds three builds in one package: Windows, Android 32 and Android 64. The same download works on a PC and on a phone. macOS is not supported.

### Turn it off or remove it

- **Off for now:** Settings → *Enable Synthwave UI* off. GD's own menus come back the next time the menu loads.
- **Remove:** delete `johnnycarriere.synthwave-ui.geode` from `geode/mods/`.

No file in GD's `Resources/` folder, sprite sheet, save file or executable is changed, so the game goes back to normal on its own.

## Controls

| Input | Action |
|---|---|
| `Ctrl+K` | Open the command palette |
| `Ctrl+F` | Jump to the level search |
| `1` – `5` | Icon kit, Editor, Ranks, Online, Settings |
| `W` / `S` | Move through the level list |
| Arrow keys | In the settings page: up and down move between rows, left and right change a value. With no row focused, left and right change section |
| `/` or `Ctrl+F` | In the settings page: put the cursor in the search box |
| `PageUp` / `PageDown` | In the settings page: go to the section before or after this one |
| `Enter` | Play the selected level, or confirm. In the settings page: flip the switch or press the button on the focused row |
| `Escape` | Close the palette or the current page |
| `Tab` | Left for other mods, such as Eclipse |

Mouse, touch and controller all work. The dock and the palette have tap targets sized for phones.

## Settings

All settings are in Geode: **Mods → Synthwave UI → Settings**, or the settings page's *All Synthwave UI settings* button.

| Setting | What it does |
|---|---|
| Enable Synthwave UI | Master switch. Off leaves GD's own screens alone |
| HUD accent | Blue, graphite, violet, or **GD** for classic Geometry Dash blue glass |
| UI scale | Size of the menus in percent; phones start at 150% |
| Synthwave backdrop | The charcoal backdrop behind the menus |
| Top status bar | The whole bar |
| Top bar tabs | The Play…Settings tab strip |
| Top bar clock | Wall clock and how long the game has run |
| Top bar currency chips | Stars, orbs, diamonds, moons and keys |
| Bottom dock | The dock, its palette slot and the mod tray |
| Quick command palette | `Ctrl+K` and its entry points |
| Restyle popups | GD's popups in the dark glass style |
| Full player profiles | Profiles as a full page instead of GD's popup |
| Restyle pause and results | The in-level pause and complete screens (off by default) |
| Music player / Ventilla radio | Menu music from your levels, or the radio |
| Background dim, blur, triangles, parallax | Tune the backdrop |
| Reduce motion | Stops the menus drifting with the mouse and the buttons bouncing to the music |
| Intro and outro | Startup animation and the quit sequence |
| osu! cursor | A cursor that squashes and glows when you click |

A few settings take effect the next time the menu loads. Their description in Geode says so.

## Compatibility

The mod never removes GD's nodes. Vanilla menus are hidden, not deleted, and every button keeps its original action; Synthwave UI only gives it a new home.

| Mod | What happens |
|---|---|
| **Eclipse** (`eclipse.eclipse-menu`) | Untouched. `Tab` still opens it, and its overlay draws over the menu as usual |
| **Geode** | The mods button moves into the dock tray |
| **Globed** | The multiplayer button moves into the tray |
| **Ventilla** (`joseii.ventilla`) | Its radio can play the menu music, and its button moves into the tray |
| **Level Thumbnails** | Level art appears in the preview, the background and the cards |
| **Separate Dual Icons** | Player 2 icons appear on the account card and on profiles |
| **Better Progression** | The level badge and EXP bar appear on profiles |
| **Other mods' buttons** | Buttons added to GD's side menus, or to the hidden main menu, are moved into the dock tray and keep their own action |

The command palette only calls handlers the menu already has, so it cannot open a path a mod has not exposed.

If a conflict shows up, switch *Enable Synthwave UI* off: GD's own screens come back, and the other mod keeps working.

## Safety

- **Runtime only.** No file in GD's `Resources/`, no sprite sheet and no executable is read, written or replaced. Fonts and sounds are in this mod's own `resources/` and are declared in `mod.json`.
- **GD's layers keep running** underneath. Nothing is wiped with `removeAllChildren()`, so progress, saving, accounts and other mods behave as before.
- **No gameplay hooks.** Only menu and UI layers are touched. Physics, hitboxes and anti-cheat-sensitive functions are not.
- **No self-updater.** This fork never downloads or installs upstream releases. Update by replacing the `.geode`.

## Known limits

- The screenshots are design previews, not in-game captures.
- One release file covers every supported platform: Windows, Android 32 and Android 64. macOS is not supported, because GD 2.2091's Mac bindings are incomplete.
- Buttons that another mod adds long after the menu has loaded need a menu reload before they show up in the tray.
- On 4:3 or very small windows some optional bar items and level-select footer helpers hide on purpose, so nothing overlaps. Search, Play, the level page, the dock and the palette stay.
- This is an alpha. Back up your save before you try it, and report crashes with the log.

## Build from source

Needs the [Geode SDK](https://geode-sdk.org/) (6.1.0) and a C++23 compiler.

```sh
export GEODE_SDK=/path/to/geode-sdk
geode build -p windows      # or android64 / android32
```

The GitHub workflow in [`.github/workflows/build.yml`](.github/workflows/build.yml) builds Windows, Android 32 and Android 64, joins them into one `.geode`, and publishes a release when a `v*` tag is pushed.

## Project layout

```
src/
  audio/         UI sounds, music player, audio analysis
  levels/        level library, packs, online lists
  integrations/  thumbnails and optional mods
  settings/      settings content and GD option mapping
  ui/core/       theme, glass boxes, text, dock, backdrop, wheel routing
  ui/menu/       main menu: logo, button plates, top bar, dock hooks
  ui/overlays/   pages, command palette, pause, results, popups
  ui/select/     the two-column level select
  ui/startup/    loading screen and intro
docs/mockups/    HTML sources for the preview images
tools/           icon font generator, settings audit, Android install script
```

## Credits

- **Lazer UI** by [Kamol1dn](https://github.com/kamol1dn): this fork is based on v0.7.3 and keeps its structure, hooks and features. All credit for the original design and implementation belongs there.
- Motion and layout adapted from [osu!](https://github.com/ppy/osu) and [osu-framework](https://github.com/ppy/osu-framework) (MIT).
- UI sounds from [osu-resources](https://github.com/ppy/osu-resources) by ppy Pty Ltd, [CC-BY-NC 4.0](https://creativecommons.org/licenses/by-nc/4.0/). This is why the mod must stay free.
- Font: [Outfit](https://github.com/Outfitio/Outfit-Fonts) (SIL Open Font License).
- Icons: [Font Awesome Free](https://fontawesome.com/) (icons CC BY 4.0, font SIL OFL).
- RobTop's level screenshots from the [Geometry Dash Wiki](https://geometry-dash.fandom.com/). Geometry Dash is RobTop Games'.

Not affiliated with or endorsed by RobTop Games, ppy, the Lazer UI project, or the Eclipse Menu team.
