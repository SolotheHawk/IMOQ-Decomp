# lane shape-30: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## SendMessage: exact, still MATCH-PENDING (R17); the added line is located, its wording isn't
- Vol. 1 loads the sender inside `if ( !GetEntryAI( m->sender ) )`: its source has no local. The American version and Vol. 3
  load it on the line of `int result = 0;` (9809; Vol. 3 11022), after `result`'s own store, with 7 more lines before the
  test of the time (3 in Vol. 1). So 4 lines were added there, together with the member `state`.
- What is exact (`variants`): the id in a local used by the call; a local set and never read (`int s = m->sender;`, the call
  reading `m->sender` itself); a dropped inline call that keeps its parameter in a local. The first two leave a record
  retail lacks (census). An inline call that returns 0 into `result` loads before `result`'s store (1 word pair swapped).
- Lines (probe, about 40 statements, compiled as personal.cpp is): a load always gets the line of the statement it was written in, inline
  calls from headers, nested ones, dead branches, loops and switches included. So the original had it on the line of
  `result`, not on one of the free lines after it.
- Records (probe): int, unsigned, short, long and reference locals are always recorded, read or not. A member of a one- or
  two-member struct or union, or an element of a small array, is not. Nothing shows that there was one: not adopted.
- Not checked: the permuter; a class with a constructor on that line.
