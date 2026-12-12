# A new type of value

## What it's for

Vectors, money, versions, matrices: things that should work with `+`, `=`, `print`...

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | a type with magic methods - and one word that creates it |

## How to write it

- No module here: there's nothing to hide. People will want to mention the type in their own code, e.g. `function [v :vector]`. So, a name that says it all (`:vector`, not `:v`). If they already have one, they can rename ours: `import.as: #[vector3: :vector] 'vector`.
- Operations give back a new value; they don't change the one they're called on.
- `block` is the magic method with the most to offer: `map`, `loop`, `select`, `fold`... all work because of it.
