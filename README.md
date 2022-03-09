# Memory Guard

The idea here is to look at a couple of things we could do to determine if the memory of a game has been altered. For the sake of the example our game has a health value, which we want to be able to modify, and a region of memory (config) which we don't expect to ever modify.

## Using The Project

```
gcc -o guard guard.c main.c
./guard
```

The tests can be run with `make check`. More on the representation in [Guard.md](Guard.md).

## Making The Project

Consider the representation of health for a moment. A fairly normal implementation would just be an int, whose value is both what the game operates on and what the user sees. A scanner can compare the value the user sees against memory, and reduce the number of candidates as health changes.

We don't necessarily need the int in memory to be equal to the int we're operating on. We can store its XOR with another int, and XOR it back out when we need it. We can also change the key when we write, such that two writes of 100 don't necessarily produce the same value in memory. This isn't meant to protect against somebody who knows the representation.

That doesn't stop someone writing garbage into the stored word, though. Hence the check word: derived from both the stored word and the key, so a direct write leaves it stale and `guard_get` reports it.

For data that never changes we don't need any of that. Hash it at startup, and hash it again later.

### What's not here yet

- Checking on a timer. The jitter matters, a fixed interval can be learned.
- Doing anything useful when tampering is detected. Right now we just return 0. Deciding what to do about it (and when, so the cheat author can't tell which check fired) is arguably the interesting design question.
- The OS side of things (VirtualQuery, page protections) which is where a real implementation would live.


For arithmetic on a guarded int we have to get the original value first. `guard_add` returns 0 if we couldn't read it, and -1 if the addition exceeds the range of an int32. Neither should modify the value. These checks are for our own process/allocated buffers, and aren't proof that the process hasn't been modified.
