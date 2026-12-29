---
title: UI files
summary: How to change the look, fonts and texts of the game's menus and dialogs with the files in the ui folder.
category: interface-controls
keys: []
related:
  - type: using
    id: game-data
  - type: format
    id: mix
---

Most menus and dialogs are made with the files in the `ui` folder, which is in the same folder as the executable:

| File | Content |
| --- | --- |
| `<screen>.rml` | The document of [one screen](#screens): its buttons, lists and texts |
| `<screen>.rcss` | The style sheet of this screen, mostly positions and sizes |
| `kit.rcss` | The style sheet for the controls on nearly all screens, such as buttons, lists and sliders |
| `dialog.rml` | The template around nearly all screens: the background, the bars at the sides and the glow |
| `side-<name>.rcss` | Style sheet that is added while the player plays for [this side](#sides) |
| `glow.png` | The glow at the edges of a screen |
| `cursor.png` | The [mouse pointer](#mouse-pointer) in the menus |
| `Arimo.ttf` | The font that replaces [some missing fonts](#game-fonts). Without it, no screen opens. `OFL.txt` is its license. |

The formats RML and RCSS are similar to HTML and CSS. They come from the library RmlUi 6.3, and its [documentation](https://mikke89.github.io/RmlUiDoc/) has everything that isn't on this page.

## Replacing files

To replace a file, copy it from `ui` into the game's folder or another folder that is [searched before `ui`](/formats/opents-ini/#the-order-files-are-searched-for-in), such as `INI`, and change the copy. Each file can be replaced on its own. Changes in the `ui` folder itself also work, but can be lost when the game is updated.

For example, copy `kit.rcss` into `INI` and change this line to give the buttons orange text:

```css title="kit.rcss"
button
{
	/* the lines before it */
	color: #ffa030;         /* was #70ff00 */
	/* the lines after it */
}
```

- Copy the whole file, because the game doesn't read the original one anymore. After an update of the game, compare your copies with the new files.
- A copy in a MIX archive doesn't replace a file from `ui`, because files in folders come first. It works for files that aren't in `ui`, such as most [pictures](#pictures) and [fonts](#game-fonts).
- Files are found by their name only. The game ignores the folder in `images/logo.png` and looks for `logo.png` in all of its folders and archives, so give new files a name that isn't used yet.

The game reads a document and the style sheet of a side again each time the screen opens. The other style sheets, `dialog.rml` and pictures are only read again when a match or mission starts or ends. The [game fonts](#game-fonts) from `.FNT` files and `dlgsys` are read again after a match, or when a match with another side starts. Restart the game after changing the tooltips, `cursor.png`, `icon.png`, a font of your own or a picture that was broken.

## Style sheets

To change only a few rules, add a style sheet of your own instead of copying `kit.rcss`. Copy `dialog.rml` into `INI` and link the new file after `kit.rcss`:

```html title="dialog.rml"
<head>
	<link type="text/rcss" href="kit.rcss"/>
	<link type="text/rcss" href="mymod.rcss"/>
</head>
```

```css title="mymod.rcss"
button { color: #ffa030; }
```

If two rules have equally specific selectors, the later one is used. The style sheet of the screen comes after those in `dialog.rml`, and that of the side is last. `restate.rml` and `gametip.rml` don't use the template, so link your style sheet in copies of them too if it should apply there.

Set sizes in `dp`. One `dp` is one pixel of the game's resolution, and grows or shrinks with the picture when the game is [scaled](/systems/game-options/#scaling). A size in `px` doesn't.

These parts of RCSS don't work in the game:

- `box-shadow`, `filter`, `backdrop-filter` and `mask-image`
- the decorators `linear-gradient`, `radial-gradient` and `conic-gradient`, also with `repeating-`, and `shader`. Use `horizontal-gradient` or `vertical-gradient`.

## Documents

To change what is on a screen, copy its document and edit the copy. This is the document of the version screen:

```html title="version.rml"
<rml>
<head>
	<title>Version</title>
	<link type="text/template" href="dialog.rml"/>
	<link type="text/rcss" href="version.rcss"/>
</head>
<body template="dialog" data-model="version">
	<div id="lines" class="list"><div class="rows">
		<p class="item" data-for="line : lines">{{line}}</p>
	</div></div>
	<button id="ok" data-event-click="queue('ok')">[[TXT_OK]]</button>
</body>
</rml>
```

You can move, restyle or remove controls, change their text and add text and pictures. You can't add new functions, because each screen only has the values and commands that the game offers for it. The original document shows which ones there are:

- `data-model` is the name of the screen. If it is wrong, the screen doesn't open.
- `{{line}}` and attributes such as `data-for`, `data-if` and `data-class-disabled` use values from the game.
- `queue('ok')` sends a command to the game. Copy the whole expression when you move a control, because some commands need more than the name, such as `queue('select', it_index)`.

Keep each `id`, `class` and `data-` attribute of the controls that you use. The game looks for many of them. For example, the map preview needs the `<surface>` with `id="preview"`, `keyboard.rml` needs `id="capture"` to enter a new hotkey, and a list can only be used with the arrow keys if it has the class `list` and its rows are built like those in `campaign.rml`.

:::caution

Don't remove `id="page"` from `restate.rml` or give it a font that doesn't exist, or the player can't close the mission objectives. The game always breaks their lines at about `400dp` and shows at most 14 lines at a time. In `desync.rml`, keep the buttons, because the host needs them to continue or end the match.

:::

Close every tag, and write `&amp;&amp;` for "and" in an attribute, as in `data-visible="done &amp;&amp; video"`.

With `tip="Some text"`, a control shows a tooltip when the mouse pointer rests on it. This works on all screens with the template.

Most screens slide in from the middle with a sound. Add `reveal="none"` to the `<body>` to show the screen immediately.

## Pictures

Style sheets and documents can use PNG, TGA and PCX files:

- PNG and TGA files can be partly transparent.
- PCX files need 256 colors, a palette at the end of the file, and run-length encoding. Magenta (`255,0,255`) is transparent.
- The limit is 4096 pixels on each side, or less on old graphics cards. With pixel-art scaling, it applies to the enlarged picture, so if the game is shown at more than twice and up to three times its size, a picture can have at most 1365 pixels on each side.

Most pictures on the screens are PCX files in the game's archives, such as `dbak6440.pcx`, the background. Their names are in the style sheets. To replace one, put a file with the same name into one of the game's folders or into an archive that is [searched first](/formats/mix/#search-order), such as an `ECACHE` archive.

If a picture is missing, it is invisible, and the debug log doesn't mention it. Set a `background-color` too, as the buttons in `kit.rcss` do, so that the control can be seen without it.

## Game fonts

Every style sheet can use these fonts:

| `font-family` | Original use | Font file | Height |
| --- | --- | --- | --- |
| `dlgsys` | Titles and buttons | `dlgsysi.pcx`, `dlgsysa.pcx` | 16 |
| `dlg-sans` | Lists, text fields and the tooltips in the menus | MS Sans Serif from Windows | Any |
| `fullfnt` | Mission objectives | Arial from Windows | Any |
| `wwfont-kia6pt` | Tooltips during a match | `KIA6PT.FNT` | 9 |
| `wwfont-6point` | | `6POINT.FNT` | 10 |
| `wwfont-8point` | | `8POINT.FNT` | 11 |
| `wwfont-editfnt` | | `EDITFNT.FNT` | 8 |
| `wwfont-grad6fnt` | | `GRAD6FNT.FNT` | 16 |
| `wwfont-12metfnt` | | `12METFNT.FNT` | 16 |

The heights of the `wwfont-` fonts are those of the original files. For sharp letters, set `font-size` to the height or a multiple of it, such as `font-family: wwfont-kia6pt; font-size: 9dp;`.

`dlgsys` and the `wwfont-` fonts only have Western European letters, and normally show a `?` for others. For Russian or Polish, for example, use [another font](#your-own-fonts). `font-weight: bold` has no effect on them.

If the files of `dlgsys` or a Windows font are missing, `Arimo.ttf` is used. Without one of the `.FNT` files, the game doesn't start. To replace one, put the new file into an `ECACHE` archive: the game's other texts use the same fonts, but [ignore a copy in a folder](/formats/mix/#caching).

### Font effects

`font-effect: shadow(1dp 1dp #000000);` adds a shadow to text in any font. `outline`, `glow` and `blur` only work on TrueType and OpenType fonts. They work on `fullfnt`, but on `dlg-sans` only with [`BitmapSystemFont=no`](/keys/bitmapsystemfont/) or when the picture of the game is [scaled](/systems/game-options/#scaling).

The `wwfont-` fonts have a shadow, an outline and shades in the font file. The shadow and the outline are invisible until you give them a color. The shades have the color of the text in `wwfont-editfnt`, `wwfont-grad6fnt` and `wwfont-12metfnt`, and are invisible in the others. These effects only work on `wwfont-` fonts:

| Effect | Sets the color of |
| --- | --- |
| `ww-shadow(#000000)` | The shadow |
| `ww-outline(#000000)` | The outline |
| `ww-gradient(#ffffff)` | All shades |
| `ww-role(5 #ffffff)` | One color number of the font: `2` is the shadow, `3` the outline, `4` to `15` are the shades |

Separate several effects with commas: `font-effect: ww-shadow(#000000), ww-outline(#000000);`. If two of them set the same color, the later one is used.

## Your own fonts

A style sheet can load a TrueType or OpenType font. Put the font file into the same folder as the style sheet:

```css title="mymod.rcss"
@font-face {
	font-family: modfont;
	src: modfont.ttf;
}

button { font-family: modfont; font-size: 14dp; }
```

- Write only the file name after `src`, without `url()`. If the file is missing or broken, the screen doesn't open, or its text is invisible.
- `font-family` can't be one of the [game fonts](#game-fonts). To replace one of those everywhere, use your font in all rules that have the old name.
- For a separate bold or italic file, add another `@font-face` block with the same `font-family` and `font-weight: bold` or `font-style: italic`.
- Load the font in every style sheet that uses it. If all screens with the template should have it, the [style sheet that you link in `dialog.rml`](#style-sheets) is enough.
- The first file that is loaded for a font, or for its bold or italic version, is used until the game is closed. For a different font on each side, use different names, such as `modfont-gdi` and `modfont-nod`.

## Text

Many texts, such as "Game Settings", are written directly in the documents. To translate them, copy the documents, change the text and save the files as UTF-8.

`[[TXT_CANCEL]]` is replaced by the text with this name from `Language.dll`. The names are in `code/language/language.h` in the source code and are case-sensitive. This works in the text of a document and in `tip`, but not in other attributes. If the name doesn't exist, it appears on the screen with its brackets.

Texts in double braces, such as `{{title}}`, come from the game and can't be changed in the document.

## Sides

During a match or mission, the game adds the style sheet `side-<name>.rcss` to every screen, with the name of the player's side from [`[Sides]`](/formats/rules-registries/#sides) in lowercase. Such a file is optional. The original ones for GDI and Nod set the color of the mission objectives, with the classes `line`, `fade` and `ink`. For a new side `SOMESIDE`:

```css title="side-someside.rcss"
/* mission objectives: the lines while they appear, then the text */
.line.fade { color: #ffe0a0; font-effect: outline(3dp #ffe0a0); }
.line.ink { color: #ffa030; }

/* buttons on all screens */
button { color: #ffa030; }

/* only the title of the diplomacy panel */
body[data-model="diplomacy"] #title { color: #ffffff; }
```

The side also needs its own [`SIDEC<nn>.MIX`](/formats/mix/#side-archives). Otherwise the game uses the archives and the style sheet of the first side. The style sheet isn't used in the menus outside of a match.

A side can also have its own pictures and fonts, such as `score.pcx`, the background of the mission objectives. Put them into the archives of the side, with the same names for every side. A copy in a folder, in `PATCH.MIX`, or in an `EXPAND`, `PCACHE` or `ECACHE` archive is used for all sides instead. If the menus outside of a match use the same picture, put a copy for them into an archive that is searched later, such as `LOCAL.MIX`.

## Tooltips

`gametip.rcss` sets the font, colors, border and padding of the tooltips on the map and the sidebar. In `max-width`, you can set the width at which long texts are wrapped. An [`@` in the text](/formats/ini-syntax/#line-breaks-in-text) starts a new line.

The game sets the position, so `left` and `top` have no effect. On the map, a tooltip appears below the mouse pointer, or above it if there isn't enough room. On the sidebar, it appears beside the button or cameo, on the side that faces the middle of the screen.

Don't remove `pointer-events: none`, or the tooltip can block clicks. In `gametip.rml`, keep the element with `id="gametip"`, or no tooltips appear.

## Mouse pointer

`cursor.png` is the mouse pointer in the graphical main menu and on all [screens](#screens) listed on this page. Its tip is the pixel at the top left. [`CursorScale`](/keys/cursorscale/) sets how much it is enlarged. With [`SystemCursor=yes`](/keys/systemcursor/), or if the file is missing, the Windows pointer is used. The cursors for moving, attacking and so on aren't in this file. A style sheet can show a Windows cursor over a control with `cursor: pointer`, `text`, `move` or `not-allowed`.

## Window icon

To replace the icon of the game's window, which the taskbar shows too, put a square PNG file with the name `icon.png` into the `ui` folder, for example with 256 × 256 pixels. It can't be in a MIX archive. The icon of the executable in Explorer doesn't change.

## Errors

If something important is missing or broken, the screen doesn't open, and a window with `Cannot open` and the name of the document shows the reason. The game then normally continues as if the player had canceled the screen. The game closes if even the classic main menu can't be opened. Typical reasons are:

- The document, `dialog.rml` or a linked style sheet is missing, or a style sheet has no rules.
- A tag isn't closed, or `data-model` is wrong.
- A font from `@font-face` is missing or broken.
- A picture in an `<img>` is broken.

If the tooltips, the diplomacy panel, the reconnect screen or the messages during saving and loading can't be opened, they don't appear, and only the debug log says why.

Most other mistakes, such as an unknown property or value, only cause a line in the [debug log](/using/debug-logging/). Search it for `UI error:`, `UI warning:` and `UI:`. For a mistake in a style sheet, it shows the file and the line.

## Screens

| Document | Screen |
| --- | --- |
| `menu.rml` | The [classic main menu](/systems/developer-mode/#menu-codes), the multiplayer menu, and the choice between the original game and Firestorm |
| `version.rml` | Version |
| `campaign.rml` | Campaign selection |
| `skirmish.rml` | Skirmish |
| `scenario.rml` | Map selection |
| `mapgen.rml` | Random map generator |
| `netlobby.rml` | List of LAN games |
| `netgame.rml` | Lobby of a LAN game. Its `data-model` is `netlobby`. |
| `mainopt.rml` | Options in the main menu |
| `display.rml`, `confirm.rml` | Display options, and the question whether to keep the new resolution |
| `sound.rml` | Sound options |
| `gamectrl.rml` | Game settings, such as speed and scrolling |
| `keyboard.rml` | Hotkeys |
| `gameopt.rml` | Options during a match |
| `abort.rml` | Question whether to abort the mission |
| `restate.rml` | Mission objectives |
| `savegame.rml` | Loading, saving and deleting saved games |
| `message.rml` | Message boxes, except for errors like `Cannot open` |
| `wait.rml` | Messages while a game is saved or loaded |
| `diplomacy.rml` | [Diplomacy panel](/systems/chat/#diplomacy-panel) |
| `reconnect.rml` | [Waiting for players](/systems/reconnect-dialog/) with a bad connection |
| `desync.rml` | Out of sync |
| `gametip.rml` | [Tooltips](#tooltips) on the map and the sidebar |

The graphical main menu, the sidebar, the campaign map, the loading screens and the score screens don't use these files.
