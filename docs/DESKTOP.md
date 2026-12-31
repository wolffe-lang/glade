# glade on the desktop

What an image or a package installs, and what whoever starts glade should know.

| File | Where |
|---|---|
| the program, `tools/build --static` | `/bin/glade` or `/usr/bin/glade`, 0755 |
| every `*.svg` of `.deps/timber/icons/set/` | `/usr/share/timber/icons/`, 0644. Without them each icon is a plain frame, and glade says on the standard error which it missed |
| `share/glade.aurora-app` | `/usr/share/aurora/apps/glade.aurora-app`, 0644 |
| `Inter-Regular.ttf` and its `LICENSE.txt` from glyph's `fonts/inter/` | `/usr/share/fonts/inter/`, 0644. Without it glade says so on the standard error and draws with the console's letters |
| the five files in `.work/static/licences/`, and the licence of the C library that the program was linked with | with the other licences, under glade's name |

The offer names a unit, `glade`, and neither a path nor a command: the session's manager looks for a program of that name in its own
directories.

**One start makes one window and two processes, both called glade.** The first is the window. The second is its child, and reads the
folders, so that a disk which does not answer cannot freeze the window. While a disk does not answer there is one more for each such
disk. And while the links of a folder are being followed there is one more, which does nothing else and goes when it has answered: a link may lead to a disk that does not answer, and holds up no folder. So whoever counts must count windows, or processes called glade whose parent is not one. All of them go when the window is
closed, when the display server goes, and when the first is killed.

A text file is opened with `/bin/hollow` and `/bin/yew`. If one of them is missing, the bottom line says so.

Started without a folder, glade opens the home folder. It needs `HOME`, and `HORIZON_SOCKET` or the display server at its usual place.
It must not be started by root. When there is no window, the reason is on the standard error.

`tests/pax/run` shows glade on PAX itself: it needs a shell, a static glade and a static `horizon-headless`, and no screen.
