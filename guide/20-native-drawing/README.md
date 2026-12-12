# A C library: a big, stateful one

Graphics, audio, plots: hundreds of functions around a "context". (here: cairo)

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | the C functions, wrapped in a small language (see: 07) |

- Don't wrap everything: wrap what people want to *say*. `circle.fill: #gold 50 50 30` is six C calls.
- Use Arturo's own types: `:color` in, four numbers out.
- What comes in pairs (save/restore, begin/end) is a block.
