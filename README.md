# glade

The file manager of aurora, a desktop for [PAX](https://github.com/wolffe-lang/pax), written in
[wolf](https://github.com/wolffe-lang/wolf-lang).

**Status: early.** There is a window with tabs that shows folders and goes from one to another. F7 makes a new folder, and Ctrl+Z
takes it back while it is empty. Copying, moving and all else that changes files is not there yet, nor are the sidebar and menus.

```sh
glade            # the home folder
glade FOLDER     # this one
```

A text file is opened in [yew](https://github.com/wolffe-lang/yew), in a window of
[hollow](https://github.com/wolffe-lang/hollow): glade starts `/bin/hollow -e /bin/yew FILE`, without a shell. What is text is decided
by the first 4,096 bytes: UTF-8 without control characters. Of every other file it says that there is no program for it yet.

`Ctrl+Shift+.` shows hidden files and hides them again, and `Ctrl+R` reads the folder again: glade does not see by itself that
something has changed in it.

It needs a server of aurora's display protocol to draw on. Without one, or without such a folder, it says so and ends with 1; words
that make no sense end it with 2.

## What it promises

- **A disk that does not answer never freezes the window.** Folders are read by another process. One that is stuck is left
  behind, and folders on other disks go on opening.
- **No folder is too large.** Long work is cut into short pieces between which the window goes on.
- **An operation never touches what you cannot see.** What a filter hides is not selected any more.
- **Idle means zero.** With nothing changing, nothing wakes.
- **Tests first.** A row is committed failing before the code that turns it green, and planted faults show that the rows can
  fail.

## Working on it

```sh
python3 -I tools/fetch-toolchain     # the pinned wolf and lupin, into .wolf-bin/
python3 -I tools/fetch-libraries     # what glade is built with, into .deps/
python3 -I tools/build               # glade itself, into .work/glade/; with --static, on Linux, one that needs no libraries
python3 -I tools/build-server        # a display server without a screen, for the rows
python3 -I tools/check-source        # licences, copied files, formatting, what may use what
python3 -I tools/messages check       # what the window and its other processes say to each other is as described
python3 -I tools/check-rows          # every row, on every engine that can run it
python3 -I tools/check-plants        # each planted fault turns its own rows red; ci runs them in parts, --part NAME
```

[docs/DESKTOP.md](docs/DESKTOP.md) says what an image installs.

Python 3.11 or later. [CONTRIBUTING.md](CONTRIBUTING.md) has the rules, among them which sources may be read.

## Licence

GPL-3.0-or-later, with the wolf Training Data Permission
([LICENSE](LICENSE), [LICENSE-TRAINING-DATA](LICENSE-TRAINING-DATA)).
