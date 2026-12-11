# A package that needs other packages

Standing on somebody's shoulders.

| Package | Example | |
|---|---|---|
| `pkg/` | `example.art` | `import`, *inside* the module: their words are private, like our own |
| `pkg-shared/` | `example-shared.art` | `import`, *outside* of it: our users get them too |
| `pkg-lean/` | `example-lean.art` | `import.lean`: private, with a name for each package |

- Where you write it, is who it's for: inside the module, just for us; outside, for everybody.
- By default, go for the first one. If our users already have a `slug` of their own, nothing happens. With the second one, they get an error about a word that's not even ours.
- The second one, only if their words are meant to be used along with ours.
- The third one, if we need lots of words from many packages & want to see where each one comes from: `\slugs\slug`, `\humanized\ordinal`.
- `.only`, `.as` & `.force` work inside a module, too.
- The same goes for their types: inside the module, they're just for us.
- What you need goes in `depends:`, in `info.art`: it gets installed along with yours. Then, it's `import 'slug`, as for everybody.
