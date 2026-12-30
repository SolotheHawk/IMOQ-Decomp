# lane records-28: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## BOOK::Disp04 / Disp03: all recorded locals agree, open (35 and 29 words, register)
- x and y are set from inline helpers (line x, title y): ccBookLineX, ccBookY (invented). In Disp04 num and id come from the enemy's item and skill getters.
- Disp03's num comes from `ccStrRight( x, s, ofs = 0 )` (invented): only a helper that adds an offset argument gives retail's `addu v0; move v1,v0`, and with the move the short-loop nop of ccGetFriendTotal appears by itself. A plain sum in a helper, a short, long or unsigned return don't.
- Left in both: the msg pointer, x, y take s1, s2, s3 in retail, ours y, x, pointer. Ruled out (variants): accessor or helper for msg[i], title x through a helper (4 words longer), y += 20 in the loop body, cursor helper; permuter 200 s on Disp04: nothing.
- Stall lead used on Disp04 (lines table: kill count in two statements).

## ccSelectTarget: 83 to 61, ccEntryCmnd source corrected
- `GetType()` (existing) in the six pick tests and in ccEntryCmnd (matched, its record v0 now agrees).
- With the sort-list getters cmnd's record agrees; cia, fn, cset, ci1 still differ; f has too high a priority.

## ccSPC::Reboot: MATCH
- The three zero stores are written in Reboot (retail lines 2670-2672, the lead used); the load of body, equipment and weapon is one helper (`LoadRegistry`, invented, one retail line 2675); `spcID = GetID( i )` (existing) gives its v0 record.
- Then `sp = ccSpcStart[..]( i, 0 ); registry[i].charPtr = sp;`: the chained forms leave one word (v0 stored for s1).
- BootRegistry, the stand-in helper of the parked body, is gone from spc.h.

## ccNavi::HeuristicType1: MATCH (was 148 of 167)
- The outer loop is a `goto`: inside `do`, `for` or `for ( ;; )` this compiler puts an alignment nop before each inner loop's head, which retail doesn't have (the two extra nops of the old note). For the reviewer: a goto is plain C and this unit's own shape isn't otherwise explained, but no other spelling was found (do-while: 2 unpaired).
- `buf` is indexed by the neighbour's own expression (`x * 256 + y - 1`, `( x + 1 ) * 256 + y`), `bp` by `n`/`m`: retail's addresses are `buf-1`, `buf+256`. With it n is recorded v0 as in retail; no helper is involved.
## ccSprite::MakePacketStr: MATCH (was 70 of 1145)
- `l = GetLayer()`, `s = (S *)ccSpadAlloc( sizeof( S ) )` as the records say, and GetLayer's read of `ccLayer::active` through a
  static inline of its own (`GetActiveLayer`, the helper effect.cpp has). Without that level the saved registers rotate (481 words):
  a variable set from a deeper inline chain ranks lower. Trans and GetPacket call GetLayer too (still exact; Trans's record now agrees).
- For the orchestrator: `GetActiveLayer` now stands in effect.cpp and sprite.cpp; syslayer.h is its place. Worth trying at
  other rotations: a second inline level under an accessor moves the priority of the variable set from it.
- Disp03, second lead (inline depth): a line x built on a left-edge helper (two levels) puts x in s2 as retail, leaving only y and
  the pointer traded, but 41 words differ; deeper or stepped forms of y didn't put y below the pointer. Disp04: the same forms give 47
  words and more. Not checked: the other pages' helpers built the same way (the left edge `(512 - w) / 2` recurs in the unit).

## SimplePlayStream (audio.cpp): 7 words, open
- tsmStrm is set from an inline that starts the thread (`ccStartStreamThread`, invented): its v0 record now agrees. ccs records s1,
  ours s2. Ruled out: inline waits for the stream and for its state, a thread-end predicate (longer), deeper inline chains.

## SetLink (stfroll.cpp): 5 words, open
- Both recorded locals agree. Ruled out: a typed static const for the type, a getter for the layer (16 words), set-up helpers.

## ccDeleteCmnd: 33 words, open
- Records agree. Ruled out: link getters of one and two levels (besides the forms in the note); permuter pending or nothing.

## ccSelectTarget, what the records leave
- cia records v1 and cset a1 (ours a1, v1: they trade), fn v0, ci1 s0. Ruled out: cia from GetType() (gives v0, not v1), fn or cn
  set from a helper, a two-level sort getter.

## videoCallback, makePacketCell, SetRouteMainLineLink
- videoCallback: permuter 200 s, nothing. makePacketCell: our build reuses the colour helper's destination address as
  makePacket's fourth argument. SetRouteMainLineLink: permuter 200 s and `variants -d`, nothing.

## Second inline levels on the other walls (after MakePacketStr)
- One `variants` batch each: videoCallback (rb, data and str getters two deep: 4), SetLink (layer, type, setter: 5 or 16),
  SetRouteMainLineLink (mask and start distance: 6 or 20), ccDeleteCmnd (link getter: 33). None moved it. Not tried: other
  variables' getters in SetRouteMainLineLink.
- makePacketCell: permuter 200 s saved states only by moving the second colour call inside the `calcFlag` branch, which changes
  behaviour and retail's line table doesn't show: rejected.
- ccDeleteCmnd: permuter 200 s saved states that only add a store changing what becomes the list's last entry: rejected.
