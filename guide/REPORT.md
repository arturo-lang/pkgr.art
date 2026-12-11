# Packages in v0.11.0: is anything missing?

**In short: no.** All 24 kinds of package can be written, in pure Arturo, without workarounds that would put people off.

Everything here runs on `master` (0.10.1-dev+249), macOS, Intel: 38 examples, no errors & no warnings. It won't on 0.10.0, though: 12 needs `import` inside a module, 23 needs `import.library` with C files, 09 & 16 need `provides:` - and 18 & 21, types that are private to a module.

## What was missing - and isn't any more

| | Before | Now |
|---|---|---|
| NULL in callbacks | an error: only functions with no types would do | `null`: plain blocks are fine (19) |
| what a C library gives us | closed by hand, every time | `foreign.free` (18) - 200 images of 1000x1000 left open were 763 MB |
| *values* backed by a C library | impossible to write properly | `pkg-value`, in 18 |
| throwing an error again | `throw.as: e\kind e\message`, pointing to the wrong line | `throw e` (08, 18, 20) |
| `info`, for words that come from a module | no description | the same as for any other function |
| `numeric? "("` | an error | `false` |
| types | global, all of them: `:gitRepository`, `:claudeClient`, `:cairoBox` - and if two packages had the same one, the second silently replaced the first | private, if they're in the module: `:repository`, `:client`, `:box`. Otherwise, a clash is an error (& there's `.as`) |
| optional parts of a package | a word that sets them up (`likenessOperators!`) | `provides:` & `import "likeness/operators"` (09, 16) |
| dependencies nobody sees | `slugs: import.lean 'slug` & `\slugs\slug title` | `import 'slug` in the module & `\slug title` (12) |

## Bundles

A program using any of these packages can be bundled, too: what's imported goes into the executable - `import 'slug` (& what it depends on), `import ./"folder"`, `.only`, `.lean`, as well as `import.library "zstd"` and `import.library ./"fast.c"`. The result needs neither the sources, nor a C compiler. Tried with 12, 17 & 23.

## Worth knowing about

**Values nobody uses.** They stay on the stack when a function is done, and whatever comes next may take them for an argument - silently:

```arturo
noisy: function [][ 0 ]
f: function [x y][ noisy x + y ]
print (f 1 2) - 10          ; 3, not -7
```

`discard noisy` is the answer (and it's in the conventions), but one has to know. It's the same thing as #1749, really.

## What I expected to be missing - and isn't

- private parts, even between files: `import ./"inner/lexer.art"`, inside the module - types included
- words that exist only inside a block: `using.flat`
- blocks that behave, when given to a package's words: `method.inline`
- C unions, output parameters, nested structs, variadics, strings without a zero at the end
- binary formats: `define.packed` + `to.big` describe a PNG header in 9 lines
- colors to numbers: `extract`
- using methods from inside background tasks

## Where there's more than one way

| | Recommended | Rather the other one, if... |
|---|---|---|
| 01 | module | it's a few lines, with nothing to hide |
| 02 | separate words | they answer the same question (→ one word with options) · they're many, or too common (→ namespace) |
| 06 | a client object | it's for scripts, and there'll only ever be one (→ singleton) · there are dozens of endpoints (→ resources) |
| 07 | execute the block | it comes from someone you don't trust, or its words would clash (→ dialect) |
| 12 | private dependencies | their words are meant to be used along with yours |
| 13 | `store` | there's a lot of it, or many programs at once (→ SQLite) |
| 15 | tasks, with results | it never ends (→ service, with events) |
| 18 | an object with a `close` + a block | it's something people calculate with (→ value) |

## C libraries

Six very different ones, plus the system's own:

| Library | What's hard about it | |
|---|---|---|
| zstd | buffers of unknown size, errors inside sizes | no problem |
| libgit2 | handles that own other handles, `**out`, nested structs | no problem |
| expat | callbacks kept for later, `char **`, text without a zero | no problem |
| cairo | big & stateful, errors one has to ask for | no problem |
| SDL2 | main loop, unions, main thread | no problem |
| zlib | it may not be there | no problem |
| libc | `errno`, `ioctl`, differences between platforms | no problem |
| our own C | it has to be compiled | no problem, if there's a compiler |

What's still out of reach: libraries that call back from threads of their own (audio, mostly). They need a bit of C in between - as in 23.

## Not tested

- Linux & Windows (signatures & constants for Linux are in there, but never ran)
- the real Claude API: the examples talk to a small fake server
- a visible window, with SDL2 (it's hidden, on purpose)
- packages with a UI (`needs: [ui]`): the installed binary comes without it
- publishing through pkgr.art
