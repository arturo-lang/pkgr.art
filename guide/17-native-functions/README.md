# A C library: functions

Data in, data out: compression, hashing, parsing, conversions. (here: zstd)

| Package | Example | |
|---|---|---|
| `pkg/` | `example.art` | `native.art` (C, as it is) + a module (Arturo, as it should be) |

- Two layers, always: `native: import.lean ./"native.art"`, inside the module, gives us the first one as a dictionary. The first one is boring, and can be checked against the header line by line. The second one is what people see.
- Pointers, sizes & error codes never leave the package.
- Memory from `allocate` is freed on its own.
- Check every return code, in one place - and throw.
