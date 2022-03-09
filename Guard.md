# Representing a value

There are 2 different types of memory I want to consider here: memory we need to modify, and memory we expect to be static.

    1) GuardedInt: a value which never sits in memory as itself.

        A memory scanner finds health by searching for 100, getting
        a few thousand hits, changing the value in game, then searching
        those hits for the new number. Repeat until one address is left.

        If we store (value XOR key), and pick a NEW key every time the
        value is written, there is nothing to find. The stored word looks
        random, and it changes even when the real value doesn't.

            value:   00000000 00000000 00000000 01100100   (100)
            key:     10110001 01001110 00010010 11100111
            ==========================================
            stored:  10110001 01001110 00010010 10000011

        We also keep a check word derived from the stored word and key.
        Writing to the stored word directly (which is what a scanner
        that "freezes" an address does) leaves the check stale, and
        we notice on the next read.

        Notably the key lives right next to the value, so someone
        who has reversed our binary can defeat this. It's meant to make
        casual tampering expensive, not to be a vault.

    2) Region: a checksum over a block of memory we expect to be constant.


A return of 0 from guard_get means we cannot use the output. In order to check an arithmetic operation we should check both the result AND that a failed operation left the original representation alone. The checksum of a Region is only a comparison with the bytes we originally had. Neither of these makes the memory trustworthy against someone who can write the check alongside the value.
