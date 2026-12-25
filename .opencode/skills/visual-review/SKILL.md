---
name: visual-review
description: Review TraceDSA TUI screens with Textual snapshot tests. Use after any change to tracedsa/screens/*, tracedsa/widgets/*, or the CSS, and before you call a UI change done. Captures screens with App.run_test() and export_screenshot(), checks layout, and checks Modern UI rules. Never uses a browser or Playwright.
---

# Visual Review — TraceDSA TUI

Use this skill to check the look of the Textual app after a UI change.
This is a terminal app. Do not use browser screenshots, Playwright, or a preview URL.

A snapshot is an SVG image that Textual draws from the real screen tree.
It shows the exact layout, colors, borders, and text at one terminal size.

## When to use

- After you change a file in `tracedsa/screens/`, `tracedsa/widgets/`, or CSS.
- Before you report that a UI change is done.
- When the user says a screen "looks off" or asks for a layout review.

## Setup (once per machine)

Run from the project root.

```bash
python3 -m venv .venv
. .venv/bin/activate
pip install -e .
```

If the venv already exists, only activate it.
`textual>=0.80.0` is installed by `pip install -e .`.
`export_screenshot()` is built in. You do not need extra packages.

## Capture the screens

Write a short script to `/tmp/snap.py` and run it with the venv active.
The images go to `.snapshots/` in the project root. Do not commit them.

```python
import asyncio
from pathlib import Path
from tracedsa.__main__ import TraceDSApp
from tracedsa.screens.help_screen import HelpScreen
from tracedsa.screens.confirm_dialog import ConfirmDialog
from tracedsa.screens.info_screen import ModuleInfoScreen
from tracedsa.screens.trace_screen import TraceWindow

OUT = Path(".snapshots")
OUT.mkdir(exist_ok=True)

async def shot(app, name):
    (OUT / f"{name}.svg").write_text(app.export_screenshot(), encoding="utf-8")

async def main():
    app = TraceDSApp()
    async with app.run_test(size=(120, 40)) as pilot:
        # SplashScreen starts 9 C++ binaries with timers. Wait for them.
        await pilot.pause(1.5)
        await shot(app, "01-splash")

        await pilot.press("s")
        await pilot.pause(0.3)
        await shot(app, "02-menu")

        # Type in the search box and capture the filtered list.
        await pilot.press("/", "q", "u", "e", "u", "e")
        await pilot.pause(0.3)
        await shot(app, "03-menu-search")

        # Open a module info screen, then the trace screen.
        app.push_screen(ModuleInfoScreen("stack", "Stack (Array)"))
        await pilot.pause(0.3)
        await shot(app, "04-info")

        app.push_screen(TraceWindow("stack", "Stack (Array)"))
        await pilot.pause(0.5)
        await shot(app, "05-trace-empty")

        # One good action, so the trace screen shows data and a log line.
        # The stack PUSH input id is "push_btn_input". Other ids follow
        # the pattern "<button_id>_input".
        await pilot.click("#push_btn_input")
        await pilot.press(*"5", "enter")
        await pilot.pause(0.5)
        await shot(app, "06-trace-after-push")

        app.push_screen(HelpScreen())
        await pilot.pause(0.2)
        await shot(app, "07-help")

        app.push_screen(ConfirmDialog())
        await pilot.pause(0.2)
        await shot(app, "08-confirm")

        await pilot.press("escape")
        await pilot.press("escape")
        await pilot.pause(0.2)

    # Close the child C++ processes. Do not leave zombies.
    for bridge in app.bridges.values():
        bridge.close()

asyncio.run(main())
```

Then look at each file in `.snapshots/`.
Open the SVG in a viewer, or read it. An agent can also read the text elements inside the SVG to check labels and values.

Notes:

- Check the widget ids in `MODULE_CONFIGS` in `trace_screen.py`. Each input has the id `<button_id>_input`.
- Run at more than one size: `(120, 40)` is the normal case. Also try `(80, 24)` to find overflow and clipped text.
- If a screen fails to open or raises, fix that first. Do not take a snapshot of a broken screen and call it fine.
- The splash screen has a 0.08 s ASCII animation and a 0.1 s timer per binary. `pilot.pause(1.5)` lets both finish.
- The files in `tracedsa/bins/linux/*` may lose their execute bit when unzipped. `bridge.py` runs `chmod` at start, but check for `Permission denied`.

## Optional: keep snapshots as tests

For repeatable checks, add a test per screen with `pytest-textual-snapshot`:

```bash
pip install pytest-textual-snapshot
pytest --snapshot-update   # write the baseline SVGs
pytest                     # compare later changes against the baseline
```

Only add these tests when the user asks for them.

## Layout checklist

Check each snapshot against this list:

- [ ] Nothing is cut off. No text touches or crosses the panel border.
- [ ] No overlap. No widget covers another widget.
- [ ] The header is at the top. The action bar is at the bottom. The order is the same on every screen.
- [ ] Every panel has a clear title or role. The user knows what each area shows.
- [ ] One primary action stands out. Support actions are quieter.
- [ ] Inputs have a visible label or placeholder. The user knows what to type.
- [ ] Focus is visible. The user can see where Enter will act.
- [ ] Empty state tells the user what to do first. It is not a blank panel.
- [ ] Error state is visible and says what was wrong. It is not only in the log.
- [ ] The current state shows after every action. The screen and the log agree.
- [ ] The Footer shows the keys that work on this screen.
- [ ] The same screen at 80x24 still works. It scrolls or wraps. It does not clip.
- [ ] Quit still asks for confirmation. Escape still goes back one level.

## Modern UI rules

Check each snapshot against these rules:

1. **One palette.** Use the app colors only:
   - background `#1a1a2e`
   - panel `#16213e`
   - border `#0f3460`
   - accent `#00d4ff`
   - body text `#e0e0e0`
   - muted text `#666680`
   - main text `#ffffff`

   Do not add a new color in a screen. Add it once in the app CSS if it is needed.

2. **Color has meaning.** Accent color marks the active control, focus, and the main action. Muted color marks secondary text and disabled controls. Do not use color for decoration only.

3. **Spacing scale.** Use `0`, `1`, `2` cells. Use the same padding inside panels. Use the same gap between panels. Do not mix `padding: 1 2` and `padding: 0 1` on panels at the same level.

4. **Fewer boxes.** Do not put a bordered box inside a bordered box. Use one border per region. Use a title or a divider instead of a third border.

5. **Short text.** Labels are 1 to 3 words. Titles are short. No sentences in buttons. No "please".

6. **Clear feedback.** Every action shows its result at once. Errors use a clear message, not a raw exception. Success and error use different icons or words, not only color.

7. **Keep it simple.** No animation on data changes. Keep the splash animation only. Do not add a new font style, underline, or italic style unless it marks a state.

8. **Same pattern on every screen.** Trace screens keep the same two-panel layout: visual on the left, log on the right, actions at the bottom. Do not move panels from screen to screen.

9. **Accessible without color.** A user who cannot see color still knows focus, errors, and the main action. Use borders, bold, and words for that.

10. **No dead controls.** Do not show a button or key hint if it does nothing. The "Algorithms" category and any "coming soon" item must say so before the click.

## Report format

When you finish, report:

- Which screens you captured and at which sizes.
- Each layout checklist item that failed, with the screen name and the fix.
- Each Modern UI rule that failed, with the screen name and the fix.
- What you could not check, for example a screen that needs a missing binary.

Do not say a UI "looks right" if you did not open the snapshot.
