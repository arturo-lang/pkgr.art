# A collection

Rings, queues, trees, sets with an order: things that contain things.

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | a type with `block`, `append`, `remove`, `contains?` & `get` |

- The type is for everybody, so there's no module around it: `is? :ring x` works for our users, too.
- Operators (`++`) give back a new collection; methods with a verb for a name (`ring\push`) change it.
