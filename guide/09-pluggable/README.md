# Something others can extend

## What it's for

Formats, adapters, themes, back-ends: we come with a few, others may add theirs.

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | a (private) dictionary of functions, a public word that adds to it - and an optional part |

## How to write it

- Every built-in format is a file that adds itself with `reportFormat`: the same door as everybody else's.
- What not everybody needs - above all, if it needs something else too (another package, a C library) - goes in a part of its own: `provides:` in `info.art`. Then, `import "report/csv"` is all it takes.
- When something's unknown, say what *is* known.
