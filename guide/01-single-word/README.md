# A single word

## What it's for

The package does one thing: `slug "Hello World"`.

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art`, `recommended-taken.art` | a module with one public method (and whatever it needs, private) |
| `function/` | `function.art` | just a function: fine for a few lines, with nothing to hide |

## How to write it

- The package is named after its word. No `src/` folder needed: `main.art` is the default entry.
- Variants are options (`slug.with: "_"`), not more words.
- `recommended-taken.art`: what to do, when the word is already taken.
