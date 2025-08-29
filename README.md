# Pipeline in C (why? I don't know)

Ok so this is small project.
It is literally four C files. Not library, not framework.
Just four programs that talk to each other.

I did it mostly for fun and to prove I still remember how `fork`, `pipe`,
`dup2`, `exec` work.

---

## What it does

- **letter.c** – makes random 10-letter uppercase string. Forever.
- **numberer.c** – takes letters, turns them into digits with `(int)c % 10`.
- **splitter.c** – takes digits and puts dash `-` between them.
- **runner.c** – the actual parent that spawns the three kids and connects them
  with pipes, like `./generator | ./replacer | ./dashes` but done in C
  instead of shell.

Result: endless lines like this: (this is stdout, some debug on stderr)

```
4-4-4-4-4-4-4-4-4-4
7-7-7-7-7-7-7-7-7-7
1-1-1-1-1-1-1-1-1-1
6-6-6-6-6-6-6-6-6-6
6-6-6-6-6-6-6-6-6-6
7-7-7-7-7-7-7-7-7-7
```

Press **Ctrl+C** when bored.

---

## Why this exists

* I was bored.
* It is **proof of concept** only. Nobody sane runs three processes just to put dashes in a string.
* Good demo if you want to show students how UNIX pipes are just file descriptors and syscalls.
* Could be a starting point for writing your own toy shell. But probably you will never do that.

---

## How to build

Use any C compiler that is not completely broken. Makefile uses `cc`. Should be enough.

```bash
make
```

---

## How to run

```bash
./runner
```

It will print digits with dashes until you stop it. That’s it.


## License

Really? Like, really? You want license?

Get my mail and send me picture of cat if you feel like it, just take this
code and learn from it or use it. It's not like ChatGPT would write something
better is seconds.

If you use this in production and something breaks, don’t come crying to me -
I warned you. No responsibility taken, ever. Seriously, if your server catches
fire, it’s not my fault.
