# A package with many files

## What it's for

When it no longer fits in one file (here: a calculator, with a lexer & a parser).

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | one file with everything public, and an inner module per file |

## How to write it

- Where you `import` a file, is who it's for. On top, for everybody: `import ./"errors.art"`. Inside the module, just for us: `import ./"inner/node.art"`.
- Every inner file says what it's called: `lexer: module [...]`. So, it's `\lexer` - and reading the main file is enough to know where everything comes from.
- Once it's installed, nobody can import an inner file by its path, either: only what's in `provides:` can be asked for (see: 09 & 16).
- Reading the main file should be enough to know what the package does.
