# A package that needs other packages

## What it's for

When part of the job is already done by somebody else's package: here, `slug` & `humanize`.

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | `import`, *inside* the module: their words are private, like our own |
| `shared/` | `shared.art` | `import`, *outside* of it: our users get them too |
| `lean/` | `lean.art` | `import.lean`: private, with a name for each package |

## How to write it

> [!TIP]
> By default, go for the first one. If our users already have a `slug` of their own, nothing happens. With the second one, they get an error about a word that's not even ours.

- Where you write it, is who it's for: inside the module, just for us; outside, for everybody.
- The second one, only if their words are meant to be used along with ours.
- The third one, if we need lots of words from many packages & want to see where each one comes from: `\slugs\slug`, `\humanized\ordinal`.
- `.only`, `.as` & `.force` work inside a module, too.
- The same goes for their types: inside the module, they're just for us.
- What you need goes in `depends:`, in `info.art`: it gets installed along with yours. Then, it's `import 'slug`, as for everybody.
