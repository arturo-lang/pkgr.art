# Something that remembers

## What it's for

Settings, caches, history: what has to be there next time too.

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | a `store`: for settings - small, readable & saved on its own |
| `database/` | `database.art` | SQLite: for a lot of data, or many programs at once |

## How to write it

> [!CAUTION]
> What's read back is data: never `do` it.

- `get` & `set` magic methods: `config\theme: "dark"` is all it takes.
- Have an option for where things are saved.
