# A command

Something to run from the terminal - and, at the same time, a library.

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` (library), `recommended-command.art` (command) | `entry` for the library, `executable` for the command |

- The library never prints & never exits. The command does nothing else.
- Problems: a message, how to use it - and an exit code other than 0: `panic.unstyled "..."` (or `panic.unstyled.code: 2 "..."`). `exit` is for when everything went fine.
