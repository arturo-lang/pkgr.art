# Words that take code

## What it's for

`retry`, `timed`, `temporary`: they're given a block & run it in their own way.

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | public & `.inline` methods |

## How to write it

- `.inline`: whatever the block sets, stays set - as with `loop` or `if`.
- The block sees our parameters: hence the underscore (`_action`). And we have no variables of our own: what has to be remembered while the block runs, becomes a parameter of a private method (not a field: there may be another `retry` inside the block).
- To give the block a value with a name of the user's choice, `loop @[value] _name _action` does exactly that - and cleans up after.
- Cleaning up, no matter what: `try`, clean up & `throw` the very same error again - it still points to the line that failed, and not to ours.
