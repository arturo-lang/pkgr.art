# A C library: one with a main loop

## What it's for

Games, windows, anything interactive. (here: SDL2)

## What's inside

| Package | Usage | |
|---|---|---|
| `recommended/` | `recommended.art` | the loop belongs to the user: `while [win\open?][ ... ]` |

## How to write it

- C unions: read the first number, then read the same memory again - as the right struct.
- Allocate once, use it at every frame.
- If there's nothing for us in what a function gives back, declare it as `:nothing`.
- Have a way to run without a screen: that's how it gets tested.
