# A C library: one that calls us

## What it's for

Parsers, event sources, sorting, visitors. (here: expat)

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | callbacks made once, kept in a field |

## How to write it

> [!WARNING]
> If C keeps the function for later, it has to be a `callback` - and somebody has to hold on to it. Otherwise it's gone by the time it's called, and that's a crash.

- C may pass NULL for any `:pointer` or `:string` (here: `data`, always). In Arturo, that's `null`.
- User functions are in a dictionary: a function in a field gets *called*, as soon as it's mentioned.
- Text that doesn't end with a zero: take it as a `:pointer` & read it with `to.size: n :string`.
