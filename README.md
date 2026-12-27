# glade

The file manager of aurora, a desktop for [PAX](https://github.com/wolffe-lang/pax), written in
[wolf](https://github.com/wolffe-lang/wolf-lang).

**Status: early.** There is no window yet. What works is what a window will stand on: the entries of a folder, their order,
what is selected, and a reader in a process of its own.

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
python3 -I tools/fetch-filecore      # the file library shared with quarry, into .deps/
python3 -I tools/check-source        # licences, copied files, formatting, what may use what
python3 -I tools/messages check       # what the window and a reader say to each other is as described
python3 -I tools/check-rows          # every row, on every engine that can run it
python3 -I tools/check-plants        # each planted fault turns its own rows red
```

Python 3.11 or later. [CONTRIBUTING.md](CONTRIBUTING.md) has the rules, among them which sources may be read.

## Licence

GPL-3.0-or-later, with the wolf Training Data Permission
([LICENSE](LICENSE), [LICENSE-TRAINING-DATA](LICENSE-TRAINING-DATA)).
