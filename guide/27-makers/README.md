# Words that make words

## What it's for

`once`, `memoize`, `debounce`, `curry`; records, enums: the package doesn't do the work - it makes something that does.

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | functions with `function.import:`, a type filled in with `define` & `method.import:` |

## How to write it

- A function we make sees nothing of ours, unless we give it with `.import`: the values it gets are the ones they had when it was made.
- For something it has to change (a counter, a cache), give it a dictionary: what it changes there, it remembers.
- It's made while the program runs: whoever gets it, needs a `!` (`settings: once [...]!`).
- A type belongs to the file that named it. So the user names it (`record :point [x y]`), and we fill it in: then it's theirs, like any other.
- Methods get what they need with `.import`, just like functions (here, `fields`).
