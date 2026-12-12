# A new type of value

Vectors, money, versions, matrices: things that should work with `+`, `=`, `print`...

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | a type with magic methods - and one word that creates it |

- No module here: there's nothing to hide. People will want to mention the type in their own code, e.g. `function [v :vector]`. So, a name that says it all (`:vector`, not `:v`). If they already have one, they can rename ours: `import.as: #[vector3: :vector] 'vector`.
- Operations give back a new value; they don't change the one they're called on.
- `block` is the magic method with the most to offer: `map`, `loop`, `select`, `fold`... all work because of it.
