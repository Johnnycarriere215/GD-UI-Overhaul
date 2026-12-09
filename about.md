# Synthwave UI

A dark-glass synthwave and cyberpunk HUD for Geometry Dash's menus and level select, forked from [Lazer UI](https://github.com/kamol1dn/GD-lazer) by Kamol1dn.

## What it does

- A procedural neon-grid skyline — horizon glow, magenta sun, low-poly pyramids — behind every menu.
- A translucent status bar with your profile, currencies, clock, session timer, FPS, music volume and a quick level search.
- A floating bottom dock with Icon Kit, Level Editor, Leaderboards, Community and Settings on `[1]`–`[5]`, a touch-friendly Palette slot, plus a separate tray for Geode and other mods' buttons.
- A two-column level select: a compact searchable list on the left and a large preview card on the right, with a waveform strip, stats, and a glowing Play button.
- `Ctrl+K` command palette with colour-coded commands, hover/keyboard navigation and short-screen scaling, plus touch entry points in the dock and level-select footer. `Ctrl+F` search, `W/S` navigation and `Enter` to play.
- One shared palette across settings, level pages, profiles, leaderboards, popups, pause and results.
- A **HUD accent** setting switches the primary neon between cyan (default), magenta, violet and **GD**, a nostalgia preset with classic Geometry Dash blue glass, blue and pink neon and green highlights. It recolours the status bar, dock, level select, overlays and backdrop grid.

## Safe to remove

Everything is drawn at runtime from bundled resources. No vanilla assets, sprite sheets, saves or executables are modified. GD's own layers keep running hidden underneath, other mods' buttons keep working (buttons added to the hidden main menu are moved into the dock tray), and gameplay is untouched. Eclipse's `TAB` shortcut and overlay are left alone. Disable the mod with one setting or delete the `.geode`; the game reverts completely.

## Requirements

Geometry Dash 2.2091, Geode 6.1.0, Image Plus. Windows and Android are supported; the release asset is the Windows build.

This is a personal fork. It never contacts or installs releases from the upstream Lazer UI repository.
