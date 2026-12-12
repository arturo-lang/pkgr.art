# A C library: things that have to be closed

## What it's for

Files, connections, documents, repositories, images. (here: libgit2 & cairo)

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | an object that holds the handle, with a `close` |
| `block/` | `block.art` | a block: opened before, closed after - no matter what |
| `value/` | `value.art` | a value, like any other: nobody ever closes anything |

## How to write it

> [!IMPORTANT]
> Closing twice is fine. Using it after it's closed is an error - *ours*: C would just crash.

- `foreign.free: 'function_that_closes_it 'function_that_opens_it [...] :pointer` - and it gets closed on its own, when nobody uses it any more. Works with `'out` parameters, too.
- For something people *open* (a repository, a connection), offer the first two: the second one is built on top of the first. `.free` is there for whoever forgets - and for everything we open ourselves, along the way.
- For something people *calculate with* (a region, a matrix, a big number), go for the third one: in `(a + b) - c`, there's nobody to close `a + b`.
- To close it right now: `release handle`.
- Copy what's needed into plain values & close the rest right away: the fewer things there are to close, the better.
- `'out` for what C writes to; structs with `define`. They come along with the file of the C functions (`git.art`, `cairo.art`): so, if it's imported inside the module, they're private as well - and `:time` or `:id` are fine as names.
- A type that's *outside* of the module (as in `value/`) doesn't see them. It rarely has to: for an `'out`, `ø` will do.
