# glade

The file manager of aurora, a desktop for [PAX](https://github.com/wolffe-lang/pax), written in
[wolf](https://github.com/wolffe-lang/wolf-lang).

**Status: early.** There is a window with tabs that shows folders and goes from one to another. F7 makes a new folder, and Ctrl+Z
takes it back while it is empty. Ctrl+D copies the selected files beside themselves. Ctrl+C and Ctrl+V copy them into another folder,
also from one window to another and from other programs. What was cut elsewhere is not moved yet, and glade says so. The other mouse button, and the button with three lines, open menus with what can
be done. Beside the files stand
the home folder, those of its usual folders that are there, and the root of all; Ctrl+B hides them. Moving and all else that changes
files is not there yet, nor are disks and labels beside the files. The files are shown as a list with their sizes and
the times they were changed, or as icons in six sizes, and sorted by any of the three. Each file has the icon of its kind, by how its name ends, and a link that of what it leads to, with an arrow. The
window is light or dark as the desktop is, and changes with it.

Above the files stands the way to the folder, from the home folder or the root on, and each part of it can be pressed. `Ctrl+L` turns it
into a field for a path; `~` is the home folder, and Escape leaves everything as it was.

`Ctrl+F` shows only the files of this folder whose names have some letters in them, whatever their case. Escape shows all of them again.

A copy gets its name only when it is whole and on the disk, and nothing is ever replaced: where a name is
taken, glade asks whether to keep both, to skip that file or to stop. Enter keeps both, with a number for the copy; Escape stops. While
it lasts longer than a moment, the line at the bottom says how far it is and has a button that stops it. What copying cannot do yet:

- Folders are left out, and Ctrl+Z does not take copies back.
- A disk without hard links, as most USB sticks are, is refused for now, since there glade cannot give a finished copy its name without the
  risk of replacing something.
- A file with holes, such as the disk of a virtual machine, takes its full size, since glade cannot find the holes.
- Who may use the file and when it was changed last are kept. What else a system attaches to a file, such as Finder tags, is not.

```sh
glade            # the home folder
glade FOLDER     # this one
```

A text file is opened in [yew](https://github.com/wolffe-lang/yew), in a window of
[hollow](https://github.com/wolffe-lang/hollow): glade starts `/bin/hollow -e /bin/yew FILE`, without a shell. What is text is decided
by the first 4,096 bytes: UTF-8 without control characters. Of every other file it says that there is no program for it yet.

`Ctrl+Shift+.` shows hidden files and hides them again, and `Ctrl+R` reads the folder again: glade does not see by itself that
something has changed in it.

How files are shown is remembered: as a list or as icons, in which size, sorted by what, whether folders are first,
and whether the places beside them are there. Folders are first until somebody says otherwise.
It is the same for all folders. A new window begins as it was left last, and windows that are open keep their own. Hidden files are
hidden again in each new window. All this is in one small text file, `~/.local/state/aurora/glade/remembered`, or below
`XDG_STATE_HOME`. A loss of power leaves the old file or the new one, whole, and two windows that change different things keep both. If
a line of it is wrong, or a newer glade wrote it, glade says so, begins as usual, and leaves the file as it is.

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
python3 -I tools/check-source        # licenses, copied files, formatting, what may use what
python3 -I tools/messages check       # what the window and its other processes say to each other is as described
python3 -I tools/check-rows          # every row, on every engine that can run it
python3 -I tools/check-plants        # each planted fault turns its own rows red; ci runs them in parts, --part NAME
```

[docs/DESKTOP.md](docs/DESKTOP.md) says what an image installs.

Python 3.11 or later. [CONTRIBUTING.md](CONTRIBUTING.md) has the rules, among them which sources may be read.

## License

GPL-3.0-or-later, with the wolf Training Data Permission
([LICENSE](LICENSE), [LICENSE-TRAINING-DATA](LICENSE-TRAINING-DATA)).
