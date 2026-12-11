# A single word

The package does one thing: `slug "Hello World"`.

| Package | Example | |
|---|---|---|
| `pkg/` | `example.art`, `example-2.art` | a module with one public method (and whatever it needs, private) |
| `pkg-function/` | `example-function.art` | just a function: fine for a few lines, with nothing to hide |

- The package is named after its word. No `src/` folder needed: `main.art` is the default entry.
- Variants are options (`slug.with: "_"`), not more words.
- `example-2.art`: what to do, when the word is already taken.
