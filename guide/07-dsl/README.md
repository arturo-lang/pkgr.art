# A language of its own

HTML, SQL, forms, build files: when a block says it better than arguments do.

| Package | Example | |
|---|---|---|
| `pkg/` | `example.art` | the block is *executed*, with a few more words available in it - variables, loops & functions all work |
| `pkg-dialect/` | `example-dialect.art` | the block is *data*: we read it & decide what it means - safe even for input that cannot be trusted |

- The vocabulary is an inner module & gets used with `using.flat`: its words don't exist outside the block.
- In there, our words win over the user's variables: so, leave out the ones that would be in the way (`title`, `table`...).
- Similar words can be generated, in a loop.
