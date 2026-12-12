# A file format

## What it's for

PNG, WAV, ZIP, fonts: bytes with a meaning. No C involved.

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | `define.packed` describes the header; `to` reads & writes it |

## How to write it

- `to.big` for formats with big-endian numbers (most of the older ones, and everything from the network).
- The type people work with (`:picture`) knows nothing about the file - and the one that describes the file (`:header`) is inside the module: nobody else has to know about it.
- Check everything: files come from anywhere, and they may be broken.
- Test it against files made by *other* programs, not just your own.
