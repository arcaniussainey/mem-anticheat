# Who owns the next turn?

Start the battle monitor with `make monitor && ./monitor` and send the
same attack twice, one line at a time.

```text
a 0 100 60 2
a 0 100 60 2
```

The first line describes an attack on turn zero with 100 health, an
enemy at 60 health and two potions. The second line describes a world
that no longer exists. The monitor returns its current state without
granting another attack.

## Two copies of a battle

The game proposes an action and includes its view of the battle.
[The monitor](monitor.c) compares that view with its own and applies
[the battle rules](battle.c) itself. This lets us test what happens
when the client's memory changes without asking the client to decide
how much damage it dealt.

The earlier [guarded integer experiment](Guard.md) addresses a narrower
question about consistency within a process. For instance, `guard_add`
distinguishes a failed read from an overflowing addition. Both leave
the stored value alone.

## Running on Linux

Build both programs with `make game`. Running `./game` starts a monitor
and communicates over pipes. To watch the processes separately, run
these commands in two terminals in the same directory.

```sh
./monitor --socket ./battle.sock
```

```sh
./game --connect ./battle.sock
```

The Unix socket carries requests and replies for one game. Both programs
still run under the player's control. A local process boundary helps us
study disagreement between copies, but a player who controls the monitor
can change the rules too.

Run `make check` for the guard, battle and monitor tests.
