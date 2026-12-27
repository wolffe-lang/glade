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

## The code

- `model/` holds a folder's entries, their order and the selection. It reads no clock, file or environment.
- `stand/` holds what stands in for something that does not exist yet. Nothing that is released may contain any of it.

## Style

`wolf fmt` decides the layout. Commits are small, imperative and one line. Text here is public: plain words, no private
names.
