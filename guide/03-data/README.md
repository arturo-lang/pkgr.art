# Data

## What it's for

The package *is* its data: countries, MIME types, emoji, time zones...

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | a data file, loaded the first time it's needed - and only once |

## How to write it

- `./"../data/countries.csv"` is relative to the package's own file, wherever it's called from.
- Keep data in a format others can edit (CSV, JSON), not in code.
- Give back plain values: `select`, `map` & `sort` are already there - no need for a query language.
