# Native if possible

## What it's for

Fast where it can be, but it works everywhere.

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | two modules with the same methods - and one place that chooses |

## How to write it

- No `needs: [ffi]` in `info.art`: it's not *needed*.
- Both ways must give the same results: so, have an option for the slow one, and compare.
