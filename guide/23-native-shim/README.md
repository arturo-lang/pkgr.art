# C code of our own

When something has to be really fast - or a C library is too awkward to be used directly.

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | a `.c` file, compiled the first time it's needed |

- Keep the C part tiny: numbers & memory in, numbers out.
- `import.library "something.c"` does it all: it's compiled once, and again only if it - or any header next to it - changes.
- No compiler around? It's an error that says so. (Or have another way: see 24)
- Flags & other libraries: the usual `CC`, `CFLAGS` & `LDFLAGS`.
- The same trick works for C++ libraries, macros & inline functions: anything `foreign` cannot reach.
