# An API client

## What it's for

Something that has to be set up first: a web API with a key, a server, an account.

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | a client object - **recommended**: many of them can coexist |
| `singleton/` | `singleton.art` | set up once, then plain words: handy for scripts |
| `resources/` | `resources.art` | `api\models\all`: for APIs with dozens of endpoints |

## How to write it

- The types are *inside* the module: people get a client from `claude`, they never need to know what it's called. So, `:client` is fine - even if there's another one out there.
- There's a single method that talks HTTP. Everything else goes through it: so errors, headers & retries are in one place.
- One kind of error for each thing the user may want to handle differently.
- Give clients a `string` method: otherwise, printing one prints its key.
- Have an option for the server's address: that's how it can be tested (see: `helpers/fake-server.art`) without a key.
