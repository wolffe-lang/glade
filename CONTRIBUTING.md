# Contributing

## Sources

glade is written from public knowledge: published specifications, user guides and black-box runs. **Do not read the source of
another file manager, toolkit or font library**, whatever its licence, while working on this one. The organization's own
repositories may be read. [docs/SOURCES.md](docs/SOURCES.md) lists what was used; add to it when you use something new.

## Tests come first

1. Write the row. Run it and see it fail, for the reason you expect.
2. Commit it failing. Then make it pass, in another commit.

A test that has never failed proves nothing, so every kind of mistake we guard against also has a planted fault in
`tests/plants.toml`, and `tools/check-plants` demands that the named rows catch it.

## Where it is tested

A request is tested on Linux by the hosted runners, and on macOS on an Apple silicon machine at the head that is to land,
with the same rows and all planted faults; the request says with what result. The hosted macOS run is nightly.

## The code

- `glade.lu` is the program, and `start/` reads the words behind it.
- `names/` is the order of names, which is the file library's, and how a name is written for a reader.
- `model/` holds a folder's entries, their order and the selection. It reads no clock, file or environment.
- `command/` is the table of everything glade does, with its keys. Keys, menus and scripts go by it.
- `settings/` says what the user may set and what each setting may be. It knows nothing of the file.
- `panes/` holds a window's tabs, their one or two panes, and where each pane has been.
- `shelf/` is what stands in the sidebar, and what may be done to it.
- `visit/` says which folder must be read for which pane, and takes in what the readers answer.
- `session/` joins all of this for one window: commands that go somewhere, the readers, and what each pane shows.
- `window/` is what one sees: it says after every turn what is in the window, and does what is clicked and pressed.
- `words/` is what is said about a folder that shows nothing, and about a change that was not made.
- `content/` tells text from other files by their first bytes, and `launch/` starts the program that opens a file.
- `keep/` decides which reader is asked, left behind or given up. It is told what happened and when, and knows nothing else.
- `readers/` is the window's side: it starts, asks, hears and ends the processes that read folders, and never waits for one.
- `reader/` is such a process, and `disk/` the only place that makes a call on a path to read.
- `worker/` is the process that changes files, one for each change, and `change/` the only place that makes a call that changes any.
  Nothing there replaces anything: each step that takes a name uses a call that fails if the name is there.
  A file is copied under a private name first, `.glade-copy-` and sixteen letters, and gets its own when it is whole.
- `publish/` gives a thing its name only if nothing has it, in one step. Wolf's library has no call for that yet, so it says that it cannot.
- `works/` is the window's side of that. It never asks twice: if a worker ends without an answer, the folder is read again.
- `tests/faults/` is a small library, in C, that makes one chosen system call of a worker fail or ends the worker there. The rows use it
  for a full disk, a broken one, and a cut in the middle. On Linux a row for a disk that is really full needs one: `GLADE_SMALL=FOLDER`.
- `child/` starts a process with a pipe to it and one from it, for both.
- `asks/` and `answers/` are the two ends of the conversation between them. They are written by a generator from
  `protocol/files.hzn`; change that and run `tools/messages write`.
- `stand/` holds what stands in for something that does not exist yet, and a disk that has bad days, for the rows. Nothing
  that is released may contain any of it.

`tools/check-source` holds what may use what. A turn of a window's loop has a region of its own for memory, so what outlives a
turn is kept as numbers and bytes in lists made before it.

A time over its budget is printed as `OVER` with both figures, and the last line of the run counts them. It fails at three times
the budget, since machines differ; until then it is work to be done, not a pass.

A row that cannot hold yet is listed in `WAITS` in `tools/check-rows` with what it waits for. It is run and printed all the
same, and it is a failure when it begins to hold, so that it does not stay there. `OPEN` lists rows that are printed and not
judged, because what they show is not understood yet. Neither list may hide a fault: say in it what is known.

PAX runs only static programs, and answers fewer system calls than Linux. `pins/pax-calls` lists those it answers, and the family
`static` fails when glade makes another one. It runs on Linux x86-64 only, so there are three rows and a planted fault less on macOS.

## Style

`wolf fmt` decides the layout. Commits are small, imperative and one line. Text here is public: plain words, no private
names.
