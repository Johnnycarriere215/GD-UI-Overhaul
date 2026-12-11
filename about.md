# Synthwave UI

A calm, system-styled HUD for Geometry Dash's menus and level select, forked from [Lazer UI](https://github.com/kamol1dn/GD-lazer) by Kamol1dn.

## What it does

- A quiet charcoal backdrop behind every menu: no skyline, no grid, no glow.
- A top bar with your profile, a strip of navigation tabs (the open page's tab is lit), the currency chips, the clock, FPS, music volume and a quick level search. The bar keeps the tabs and the buttons from ever overlapping and drops the extras as the window narrows; tabs, clock and chips each have a switch.
- A floating bottom dock with Icon kit, Editor, Ranks, Online and Settings on `[1]`–`[5]`, a touch-friendly Palette slot, plus a separate tray for Geode and other mods' buttons.
- A two-column level select: a compact searchable list on the left and a large preview card on the right, with a plain-language hint line, a waveform strip, stats and one accent Play button.
- `Ctrl+K` command palette with colour-coded commands, hover/keyboard navigation and short-screen scaling, plus touch entry points in the dock and level-select footer. `Ctrl+F` search, `W/S` navigation, the mouse wheel scrolls the list, and `Enter` plays. A search with no matches shows a small sheet with a **Clear search** button.
- One shared look across settings, level pages, profiles, leaderboards, popups, pause and results: rounded grey sheets, hairline edges, one accent colour.
- A **HUD accent** setting switches that colour between blue (default), graphite, violet and **GD**, a nostalgia preset with classic Geometry Dash blue glass, blue and pink highlights.
- The mouse wheel only scrolls. It never changes a volume.

## Safe to remove

Everything is drawn at runtime from bundled resources. No vanilla assets, sprite sheets, saves or executables are modified. GD's own layers keep running hidden underneath, other mods' buttons keep working (buttons added to the hidden main menu are moved into the dock tray), and gameplay is untouched. Eclipse's `TAB` shortcut and overlay are left alone. Disable the mod with one setting or delete the `.geode`; the game reverts completely.

## Requirements

Geometry Dash 2.2091, Geode 6.1.0, Image Plus. Windows and Android are supported, and one release file holds all three builds (Windows, Android 32 and Android 64). macOS is not supported.

This is a personal fork. It never contacts or installs releases from the upstream Lazer UI repository.
