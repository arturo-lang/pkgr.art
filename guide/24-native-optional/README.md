# Native if possible

Fast where it can be, but it works everywhere.

| Package | Example | |
|---|---|---|
| `pkg/` | `example.art` | two modules with the same methods - and one place that chooses |

- No `needs: [ffi]` in `info.art`: it's not *needed*.
- Both ways must give the same results: so, have an option for the slow one, and compare.
