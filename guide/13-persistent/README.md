# Something that remembers

Settings, caches, history: what has to be there next time too.

| Package | Example | |
|---|---|---|
| `pkg/` | `example.art` | a `store`: for settings - small, readable & saved on its own |
| `pkg-database/` | `example-database.art` | SQLite: for a lot of data, or many programs at once |

- `get` & `set` magic methods: `config\theme: "dark"` is all it takes.
- Have an option for where things are saved.
- What's read back is data: never `do` it.
