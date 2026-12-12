# The subtle art of writing packages for Arturo

27 kinds of package one could want to write, each with working code: what it looks like inside, and what it feels like to use it.

```
18-native-handles/
    README.md               what it's about & what to keep in mind
    package/
        recommended/        the package, written the recommended way
        block/              ...another way to write it, if there's one
    usage/
        recommended.art     how each one is used (same name)
        block.art
    helpers/                anything the usage files need: sample data...
```

The examples import our packages by name, as everybody would: `import 'report!`, `import "report/csv"`.

> [!TIP]
> Writing it with an AI agent? Copy [AGENTS.md](AGENTS.md) into your package's repository: it points the agent to the language, to this guide - and to the mistakes it's likely to make.

> [!NOTE]
> To run them: `arturo check.art` (or, for just some of them: `arturo check.art 09 18 --show`). It installs all the packages in a temporary folder first - as if they came from here.

## Which one is yours?

| I want to... | Look at |
|---|---|
| add a word or two | [01](01-single-word) · [02](02-word-family) |
| share some data | [03](03-data) |
| add a new type of value | [04](04-value-type) · [05](05-collection) |
| talk to a web service | [06](06-client) |
| create a small language | [07](07-dsl) |
| run people's code in some special way | [08](08-blocks) · [15](15-concurrent) |
| let others extend it | [09](09-pluggable) |
| split it into many files, or build on other packages | [10](10-multi-file) · [12](12-dependencies) |
| make a command for the terminal | [11](11-command-line) |
| keep things on disk | [13](13-persistent) |
| read & write a file format | [14](14-binary-format) |
| add an operator | [16](16-operators) |
| use a C library | [17](17-native-functions) - and, depending on the library: [18](18-native-handles) · [19](19-native-callbacks) · [20](20-native-drawing) · [21](21-native-loop) |
| use the operating system, or C code of my own | [22](22-native-system) · [23](23-native-shim) |
| be fast where possible, but work everywhere | [24](24-native-optional) |
| make another program easy to use (git, ffmpeg...) | [25](25-program) |
| answer requests: webhooks, a mock server... | [26](26-server) |
| make functions or types: memoize, once, records... | [27](27-makers) |

> [!TIP]
> Most real packages are two or three of them together.

## The skeleton

```
mypackage/
    info.art
    src/mypackage.art
```

```arturo
; info.art
entry: {src/mypackage}          ; (without it: main.art)
provides: #[                    ; optional parts: import "mypackage/extras"
    extras: {src/extras}
]
requires: [> 0.10.0]
needs: [ffi]                    ; only if it can't do without it
depends: [[slug >= 1.0.0]]      ; other packages
executable: {cli}               ; only if it's a command too
```

```arturo
; src/mypackage.art
export module [
    ; private: nobody outside can see it
    ; (that goes for types, too)
    separator: "-"
    cleaned: method [text][ ... ]

    ; public: these are the words people get
    slug: method.public [title :string][
        ;; description: « get URL-friendly version of given title
        ;; options: [
        ;;      with: :string « use given separator (default: "-")
        ;; ]
        ;; returns: :string
        ;; example: {
        ;;      slug "Hello World!"         ; => "hello-world"
        ;; }
        sep: (attr 'with) ?? \separator
        ...
    ]
]
```

And to use it:

```arturo
import 'mypackage!

print slug "Hello World!"
```

## Conventions

**Words first - namespaces, when they make sense.** If it's something people would use on its own, just make it a word: `slug title`, rather than `strings\slugify title`. But if there are many of them, if their names are too common, or if they only make sense together, then a namespace is the better choice: one word that gives back an object, or a dictionary - `humanize\bytes 2048` (02, 06).

**Few words, with options.** `zstd.level: 19 data`, not `zstdWithLevel data 19`. A word without any arguments takes no options: what would be an option is another word.

**Names.** Words are `camelCase`; questions (predicates) end with `?`: `empty?`, `connected?`. Check that it doesn't exist already: `print set? 'tally`.

> [!WARNING]
> That goes for what's inside, too: something of yours called `render` would break every `~"|template|"` after it.

**A module is for hiding things.** Private words, types, whatever you import: that's what it's there for. If it'd be just one function, or a type for everybody & the word that creates it, skip it: `slug: function [...][...]` is a fine package (01, 04, 05).

**Types: yours, or everybody's?**

- *Inside* the module, a type is just for the module: call it `:client`, `:node` or `:header`, it doesn't matter who else has one. That's what most of them should be: people get a client from your words, they don't have to know what it's called (06, 10, 18).
- *Outside* of it, only if they'd want to mention it in their own code: `function [v :vector]`, `is? :ring x` (04, 05).

**Errors are global.** People have to be able to tell them apart: so, they go on top, outside the module - with a name that can only be yours: `gitFailed`.

**What not everybody needs is a part.** Operators, one more format, support for some other package: in a file of its own & in `provides:`. Whoever wants it, says so: `import "likeness/operators"` (09, 16). Once your package is installed, nothing else in its folders can be imported from outside.

**Errors that can be told apart.** One `:errorKind` for each thing people may want to deal with differently, and messages that say what to do about it:

```arturo
slugTooShort: to :errorKind "Slug Too Short"
throw.as: slugTooShort ~"at least |minimum| characters, please"
```

**Document every option** (if possible). It's what `info` shows - and what lets Arturo warn people about the ones that don't exist.

**What you depend on is your own business.** `import` it *inside* the module: the words - and types - are there for you (`\slug title`) & for nobody else. Outside of it, only if people are supposed to use them along with yours (12).

```arturo
export module [
    import 'slug
    import.only: [ordinal] 'humanize

    permalink: method.public [title :string number :integer][
        ~"/|\ordinal number|/|\slug title|"
    ]
]
```

**Plain data stays plain.** If what you give back is just data - a list of commits, a row, some numbers - a block, a dictionary, a `:date` is best: people can `print` it, `sort` it, `map` over it, `write.json` it. A type of your own is for things that *mean* something, with a behavior of their own: a vector, a record, a client (04, 06, 27) - with magic methods, so that `print`, `=` or `+` work with them too.

**Don't do anything slow on import.** Load data, open connections, compile code... the first time it's needed. (A C library is different: if it's missing, better to find out right away)

**Print only if that's the point.** A word that works something out gives it back, it doesn't print it on the side. Words that are *about* the terminal (a progress bar, a prompt, a logger) print, of course - and, if they can, also give the string to whoever wants it.

**Never `exit`, unless that's the explicit intention:** it would end the user's program. Throw an error instead. A command (11) decides when to stop: if something went wrong, `panic.unstyled "what went wrong"` (exit code 1, or another one: `.code: 2`) - not `exit`, which means "everything went fine".

## `!`

It means: *the rest of this block needs what we've just made, to be understood*. So, it goes after something new that's *called* right below it:

```arturo
import 'claude!                          ; new words...
bot: claude env\ANTHROPIC_API_KEY!       ; ...and an object with methods of its own
print bot\ask "Hello!"

double: function args body!              ; a function made on the fly
print double 21
```

Inside methods & modules, too:

```arturo
repo: repository path!
repo\close
```

Where it's *not* needed:

- **At the end** of a block, or of a file: there's nothing after it. So, a package never ends with `]!`.
- **If it's just a value**: `room: region 0 0 10 8`, and then `room + hall`, or `print room`.
- **If it's only used inside other blocks** - the methods of a module, a `loop`: by the time these run, it's all there.

## Good to know

- **Is the module the last thing in the file?** Then `export module ::` will do, with everything below it: no closing bracket, and one level less of indentation - nice for the long ones (02, 14, 18). If anything has to run after it (09), it's `export module [...]`.
- **`import` is for code you use, `do` for code you run.** Inside a module, whatever you `import` - words & types - is just for the module. With `do`, it's as if the code was executed right there: what it sets is for everybody. So, your own files are imported as well: `import ./"inner/node.art"`.
- **Want a name for all of it?** `cairo: import.lean ./"cairo.art"` gives back a dictionary, with whatever the file defines: `\cairo\paint`.
- **A private type has to be written as it is**: `to :node [...]`. From a string (`to :type "node"`), it won't be found.
- **Is there already a type with that name?** Then importing it is an error, as with words - and the solution's the same: `import.as: #[vector3: :vector] 'vector`.
- **Passing an error on**: `err: try [ ... ]`, clean up, `if error? err -> throw err`. It's the very same error, pointing to the line that really failed (08).
- **Read your options first.** They belong to whoever asks first: in `to :ring @[size (attr 'of) ?? []]`, it's `@` that gets `.of`. So: one line for each option, at the top.
- **`.import` & `.export`**, for functions & methods alike. `.import: [fields]` gives what you make the values it needs, as they are right then (27). `.export: [total]` leaves some of its variables set, for whoever called it: in a package, normally don't - unless there's a specific reason, give back a value instead.
- **`\field` is yours, `field` is not.** Inside a method, `\count: 1` stays; `count: 1` is gone when it ends.
- **Functions in fields get called** as soon as they're mentioned. To keep one for later: a dictionary, `\listeners\[name]: var 'action` & then `call \listeners\[name] @[...]`.
- **Words that take a block are `.inline`**, their parameters start with `_` & they have no variables of their own: what they need to remember while the block runs is a parameter too, so that they work one inside the other (08).
- **Files next to yours** are `./"data/words.txt"`, no matter where you're called from.
- **What you don't use, `discard`.** A value nobody picks up is still there when your word is done - and it may end up as an argument to whatever comes next: `discard repo\save`.
- **A dot starts an option**, even in names: `event 'mypackage.done` is an event called `mypackage`. With quotes, then: `event "mypackage.done"`.
- **What isn't there is an error**: `env\MY_KEY`, if there's no such variable. Use `key? env "MY_KEY"`, if that's fine.

## C libraries

1. **Two files.** One with the C functions, exactly as they are in the header - and the structs they need. The other one: what people actually use. Nobody outside should be able to tell there's C in there. The first one gets imported inside the module - and nobody else will see any of it:
    - `import ./"native.art"`, if only the module's own methods call them & none of their names is one of ours: `\compress ...` (17, 22)
    - otherwise, a file & a name after the library: `cairo: import.lean ./"cairo.art"`, and then `\cairo\paint ...` - just like `cairo_paint` in its docs (18-21)
2. **No pointer leaves the package.** Nor sizes, nor return codes.
3. **Every return code is checked**, in one place, and becomes an error. If it's of no interest: `:nothing`.
4. **What's opened, gets closed.** What you `allocate` is freed on its own. What *the library* gives you is too, if you say how: `foreign.free: 'cairo_surface_destroy 'cairo_image_surface_create [...] :pointer`. For things people want closed at a given moment (files, connections), also: a `close` (that can be called twice), a block version of it, and an error for whoever uses it afterwards.
5. **Whatever C keeps, you keep.** A `callback` has to live in a field, for as long as C may call it.
6. **Callbacks come from the same thread**, always. If a library calls back from a thread of its own, use its polling functions - or a bit of C (23).
7. **Libraries by their bare name**: `import.library "zstd"` finds `libzstd.dylib`, `libzstd.so.1` or `zstd.dll`. More than one name? `import.library ["SDL2" "SDL2-2.0"]`.

| In C | In `foreign` |
|---|---|
| `int`, `size_t`, `double` | `:cint`, `:csize`, `:f64` |
| `const char *` | `:string` |
| `const void *data, size_t n` | `data :binary n :csize` |
| `void *buffer` (it writes there) | `:pointer` + `allocate` |
| `thing *` (opaque) | `:pointer` - with `foreign.free`, if it's ours to close |
| `thing **out`, `int *out` | `'out :pointer`, `'out :cint` |
| `struct point *p` | `'p :point` + `define :point [x :cint y :cint]` |
| `double values[3]` | `'values [3 :f64]` |
| `union` | `:pointer` + `to :oneOfThem pointer` |
| `void (*done)(int)` | `done [[n :cint] :nothing]` - or `:pointer`, for a `callback` |
| `...` | `...` |

## Before publishing

- [ ] `import` it in an empty file: no output, no warnings
- [ ] every type outside the module: does it really have to be there?
- [ ] every public word has a description, all of its options & an example
- [ ] an example that runs without keys, servers or a screen
- [ ] errors: at least one example of each
- [ ] with C: what happens if the library isn't there? if something's closed twice?
