# lane dtmenu: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

- **The unit:** 32 functions (0x169b00-0x171558, `ccDtMenu` and its thread) passed for the SDK's in `config/functions.tsv`, because retail
  has no debug info for them. They are the game's: Metrowerks mangling, between mother.cpp and sdmng.cpp, the game's globals. No other
  function of kind `sdk` has a mangled C++ name outside Metrowerks' runtime.
- **The source** is ccMenuCtrl's, cut down; where the two agree the sibling's wording was exact as it stood, its declaration orders included.
  The buttons' sounds and the cursor differ by `game->GetStatus()` (exact with the accessor, a register off with the member).
- **`ChangeMenu( int m )`** takes the value and tests it: retail tests the value it stored, not the member.
- **Float order:** the constructor and the three two-choice screens rest on the float table (four rows; one for Mutation).
- **Mutation:** 31 of 32. `SaveMenu` is open: in each of the three sound branches (pns 28, 38, 34) the game reads `game` +0x7c and `ccSys` +0x26c
  and clears waitCount, 36 words we don't have. Outbreak's and Quarantine's screens differ by more; not looked at.
- **Not checked:** which header the original declared the class in (evmng.h holds it, as the event system's debug info has its members).
