# A server

## What it's for

Webhooks, a mock of some web service, a small web framework: something that answers requests.

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | routes built from values, `serve.async` |

## How to write it

> [!CAUTION]
> Putting values into code: `render.once`. A plain `~` would also run whatever `|...|` the values have in them.

- Start it in the background, & give back the `:task`: whoever started it, can `cancel` it - and the port is free again. Don't return before it answers.
- A port option, and `.silent`: the same as `serve`.
- In the background, the server is a process of its own, and gets the routes as *code*: everything they need goes in them, as values (`express`) - none of our words, none of our variables.
- If the script stops with an error, the server keeps running: stop it, before anything else can go wrong.
