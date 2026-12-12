# The operating system itself

No library to install: it's already there, in every computer.

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | `foreign`, without any `import.library` |

- Whatever's different between platforms (names, constants) is decided once, in `native.art`.
- `errno` is a function - and has to be read right after the call that failed.
- Say which platforms are supported, as soon as it's imported.
