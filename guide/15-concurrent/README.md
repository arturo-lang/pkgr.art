# Things that happen at the same time

## What it's for

Downloads, workers, watchers, servers.

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | many tasks, a limit, results in order |
| `service/` | `service.art` | something in the background, that calls us back |

## How to write it

- Tasks are separate processes: they see our variables, but cannot change them. What they have to say, they give back - or `emit`.
- If a task fails, `wait` gives `null`: so, bring the reason back as a value.
- Whatever can be started, can be stopped.
