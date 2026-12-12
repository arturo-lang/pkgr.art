# Another program, doing the work

## What it's for

`git`, `ffmpeg`, `pandoc`, `docker`: it already does it - we just make it easy to use from Arturo.

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | `execute.code.args:`, in one place |

## How to write it

> [!CAUTION]
> The arguments go in a block, with `.args:` - never a command line put together from strings: a file called `a; rm -rf ~` stays a file.

- One word runs the program, and only there is its exit code checked: anything but `0` becomes an error of ours. `127` means it's not installed - say so, once.
- If the program has output meant for other programs (`--porcelain`, `--json`, `-z`), use it: what it shows to people may change from one version to the next.
- What we give back is values - not text meant for a terminal.
