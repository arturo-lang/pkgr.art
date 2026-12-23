# Writing an Arturo package

(For AI agents. Copy this file into your package's repository.)

## Read first

- The language: https://arturo-lang.io/llms.txt
- How a package should look: https://github.com/arturo-lang/pkgr.art/tree/main/guide - its README (conventions, `!`, "Good to know") and the example closest to what you're making: see "Which one is yours?". Each example has the package (`package/recommended/`) & how it's used (`usage/recommended.art`).

Follow the guide's conventions. When it and your habits from other languages disagree, the guide wins.

## How to work

1. Find the closest example(s) in the guide. Copy their structure: `info.art`, `src/<name>.art`, `export module [...]`.
2. Every public word: `method.public`, with `;;` docs - description, every option, what it returns, an example.
3. Errors: one `:errorKind` per thing people may handle differently, defined on top, outside of the module.
4. Write a usage file that runs without keys, servers or a screen - and run it.
5. Go through "Before publishing", at the end of the guide's README.

## Mistakes that are easy to make

- `->` takes *one* expression. More than one: a block, `[...]`.
- Something made while the program runs (a function, an object from a package's word) needs `!` before it's used below: `bot: client key!`.
- A function in a variable is *called* as soon as it's mentioned. Call it with arguments: `action item`. Keep it: `var 'action`.
- Package files are loaded with `import` (or `import.lean`), never with `do`.
- A character is `'c'` - quotes on both sides.
- `[#[a: 1]]` is not evaluated: the dictionary is still code. For values, `@[#[a: 1]]`.
- An object is `to :ring [size items]`, not `to :ring @[size items]`: `to` evaluates the block itself. With `@`, it's evaluated twice - and that's slower.
- `write` takes what to write first, then where: `write "text" "notes.txt"`.
- `~"..."` (`render`) leaves any `|...|` in the inserted values as it is. `render.recursive` runs them, too: never with text from outside (files, requests, other programs).
- A word of yours named like a builtin hides it, even for code you call. Check first: `print set? 'name`.
- Arturo checks types itself: `[name :string]`, not code that does it.

## Checking your work

- `import` the package in an empty file: no output, no warnings.
- Run every usage file. A warning is as bad as an error.
- Look up a word, rather than guessing: `info 'word` (or `arturo -e "info 'word"`).
