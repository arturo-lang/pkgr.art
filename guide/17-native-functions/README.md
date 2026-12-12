# A C library: functions

## What it's for

Data in, data out: compression, hashing, parsing, conversions. (here: zstd)

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | `native.art` (C, as it is) + a module (Arturo, as it should be) |

## How to write it

- Two layers, always: `import ./"native.art"`, inside the module, makes the first one ours alone: `\compress ...`. The first one is boring, and can be checked against the header line by line. The second one is what people see.
- If some C name would clash with one of ours - or a type needs them too - give them a name instead, after the library: `cairo: import.lean ./"cairo.art"`, and then `\cairo\paint ...` (see: 18-21).
- Pointers, sizes & error codes never leave the package.
- Memory from `allocate` is freed on its own.
- Check every return code, in one place - and throw.
