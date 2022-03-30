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


## A game

`make game` should give us both a game and a monitor (on Linux). Run `./game`, and the game will start the monitor for us. The monitor can also be compiled/ran on its own, ie:

```
make monitor
./monitor
```

The initial state it prints out is `1 100 60 2 0` (return value, health, enemy health, number of potions, turn). We can send `a 0 100 60 2` to attack. Sending this again won't give us another attack, as the turn and other values have changed.

The way we're doing this now is fairly different from the initial project. For a client we have to assume that some amount of its memory will be modified. Rather than ask it how much damage we did (which would be rather stupid), we can ask what action it's doing. We know how much damage an attack does, and so does our monitor. The player can change the values in their game, but that doesn't change the values used by the monitor to do the operations. If the copies differ, we give the game its state back and don't do the requested action.

Notably this isn't some way of preventing someone from modifying memory. We keep the two processes separate, but on a normal computer the user could also modify the monitor. They could even replace the monitor with another executable. We'd need to have that portion of the game run somewhere the player doesn't control if we actually cared about the result. The checks on the client are still useful for looking at modifications to our own memory.

For the sake of testing, `GAME_ADDR=1 ./game` prints out the addresses of the health value and its encoded value. With a memory editor one can change either while the game is waiting for input. On the next attack, the game should get its state back with no change in turn. It doesn't try to attach to other programs, or to identify the memory editor.

We can also run the monitor before running the game now. Given some directory we own (for the socket), in one terminal:

```
./monitor --socket ./battle.sock
```

And from another terminal in the same directory:

```
./game --connect ./battle.sock
```

The socket gives us both directions of communication (the two FILEs in game actually use the same connection). It's a local socket and we only accept one game, not a service for a bunch of users. If the monitor dies we have no more game. It's much like the pipe implementation, barring how we get our descriptors in the first place. There isn't any authentication between the two programs, so don't consider this a way of trusting arbitrary clients or of trusting the monitor on someone else's computer.
