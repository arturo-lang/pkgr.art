# The operating system itself

## What it's for

No library to install: it's already there, in every computer.

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | `foreign`, without any `import.library` |

## How to write it

- Whatever's different between platforms (names, constants) is decided once, in `native.art`.
- `errno` is a function - and has to be read right after the call that failed.
- Say which platforms are supported, as soon as it's imported.
