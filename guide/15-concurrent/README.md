# Things that happen at the same time

Downloads, workers, watchers, servers.

| Package | Example | |
|---|---|---|
| `pkg/` | `example.art` | many tasks, a limit, results in order |
| `pkg-service/` | `example-service.art` | something in the background, that calls us back |

- Tasks are separate processes: they see our variables, but cannot change them. What they have to say, they give back - or `emit`.
- If a task fails, `wait` gives `null`: so, bring the reason back as a value.
- Whatever can be started, can be stopped.
