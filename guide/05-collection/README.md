# A collection

## What it's for

Rings, queues, trees, sets with an order: things that contain things.

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | a type with `block`, `append`, `remove`, `contains?` & `get` |

## How to write it

- The type is for everybody, so there's no module around it: `is? :ring x` works for our users, too.
- Operators (`++`) give back a new collection; methods with a verb for a name (`ring\push`) change it.
