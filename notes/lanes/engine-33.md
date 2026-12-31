# lane engine-33: findings

One entry per conclusion: function, conclusion, evidence and commit, ruled out by which test, not checked.

## Tools
- `variants -j` with a header variant prints the whole function's size as its Vol. 2 count: `old_cmd` (common.sh) strips only
  `-include ...engine.mch`, and a header variant has its own `NAME.mch`, which the older compiler can't read. Not changed (tools/ isn't
  the lane's); fix: `s, -include [^ ]*\.mch,,`. The lane worked with a scratch copy that has it.
- `t->gpReg = ccGetGP()` (inline asm) ends constant folding in the older compiler, as ccVu0ZeroVector does: GoThread's Vol. 2 count of 5
  with ccSpadAlloc is that, not the source.

## thread.cpp (all records and orders clear)
- `ccTscb::GetLink()`, `SetLink()` as members (the file's static SetLink removed): seven `tscb` records; Vol. 2 the same code.
- `~ccTscb()` inline: retail's line 695 holds TerminateThread, DeleteThread, ccFree and the delete; `StepDelete()`: line 674 holds the
  count and the test. `ccSpadAlloc` in GoThread (record of `t`). Whole project and the other games unchanged.
- The `&&` conditions over two lines (ccDeleteThread, ccDeleteAllThread, ccSleepThread) are nested `if`s: see "Conditions and statements".

## A thread started with a function that takes its ccTscb (thread.h, all units)
- `inline ccTscb *ccStartThread( void (*func)( ccTscb * ), int pri, int size )`, an overload that casts and calls the real one. It clears
  the records of `tsm0`/`tsm1` (filelib, stream), `evTscb` (mother) and `tsm` (ccLoadOverlay, with SetParam/GetParam), and refutes
  `ccStartDemoThread` (strdemo): retail has its four statements on four lines; written out they are exact with the overload and 3 words
  off with the explicit cast. `ccStartGameOverThread` (gamectrl) and `ccStartStreamThread` (mother.h) were the same call.
- Against it: ccStreamLoadPlay's RequestStrPlay and RequestStrPlayGH (`pri + 2` ...) load the function's address first, in retail and
  in Vol. 2: they keep the explicit cast. A `short pri` was tried there: worse.
- Tried on every cast site of the project: all the others stay exact, and no local's record gets worse.
- For the orchestrator (units not the lane's): the cast `(void (*)( void * ))` can go in acces, boss, evmng, gmcircle, menu, mpeg, pgrider,
  sdmng, useitem, webnews, main; and `ccStartStreamThread( pri, size )` can be `ccStartThread( ccThExecuteStream, pri, size )` in audio, book,
  evmng, menu, after which the helper in mother.h goes. All of it was compiled: exact.

## stream.cpp, filelib.cpp
- `ccStreamLoadPlay::StartLoadThread()`: retail has the 46 words that start the three threads on one line in RequestStrPlay (970) and
  RequestStrPlayGH (1597). `ccRingBufferTh::GetBlockSize()`: `blocksize` in both reading threads. `rp = gzip ? rb0 : rb1` (one line, v0).
- Open: `afterEventArea` in RequestStrPlayGH (retail v0, on all three Japanese discs too). In the original's order of declarations the
  registers rotate (47 words); `regs` wants its number between AddTbl's temporaries and `tsm01`, the place of a `?:`'s or a
  several-return inline's result. Tried: a `?:` for the table, `&t[offset]`, an offset helper, the table in `strtbl`, `nowtown` or `data`, AddTbl by
  reference, with an index or stepping its parameter. It stands declared after `tsm01`, which is exact.

## Halts of the engine
- 29 `ccASSERT( condition )` have the test and the store on two lines of retail, one or two apart: written `if ( !condition ) { ccASSERT( 0 ); }`,
  as the 44 plain ones already are. The nine with one line (dungeon 1689, field 230 and 357, ungzip 137, system 546 and 548, libccs2 1215; not the
  lane's: effect, ccnavi) keep the condition in the macro.

## The halt is assembly as a whole (system.h, ccASSERT)
- `ccASSERT` was a C store to address 0 and an asm nop. In DUNGEON::MakeRoom retail (and every disc) tests `roomdata->index >= 15` and passes
  `roomdata->index` again two lines later; with the C store our compiler loads `level` and `index` again after it (22 words), with
  `asm( "sw $0,0($0)" ); asm( "nop" );` it doesn't, and the function is exact with no invented accessor (GetRoomIndex, GetRoomType gone).
  `*(unsigned int *)0`, `float`, pointer, `volatile` stores: all 22 words off; `asm volatile`: 474 words. All 87 sites of the project stay exact.
- So AGENTS.md's "a `ccASSERT` ends common subexpressions at its place" no longer holds with this macro.

## dungeon.cpp
- SetIDOL and SetItemBox: the item codes stood in the functions (six and nine statements on lines of their own), in an `int[4]` that is
  kept in registers and so leaves no record: `id` is then in `a1` as recorded. MakeItemEditText and MakeBoxItemEditText are gone.
- SetFogParam and DoorSe were never helpers: each site has its ten statements on their own lines.
- Draw: `xp`, `yp` are the 12 of the map's place (two free lines before `tex`). MakeMiniMap: `ret`, `length`.
- SetDoor and OpenDoor: `flag` isn't ccCheckActiveObject's result (that would be recorded in `v1`); it was probably set in the empty
  loop over the edited dungeon's places, which has room for an `if` in retail's table. Not known, so a neutral 0.
- MakeRoom: `rpos` is recorded by Vol. 2, `rpos[2] = 0.0f` still has its code there, and `idx` is set after it.

## Small ones
- `GetChunk( name )` for `GetChunkAdrsF( name, 0 )`: DrawLensFlare, LENSFLARE::Draw, changeTEX (three records and more).
- calc: ccSetRadDisperse's AddRad was `nr += ccRandF( dsp )` and two tests (retail's three lines); ccSetDist `if ( d = td - *ndp )`: matches in Outbreak
  and Quarantine too. common: ConditionTimeCount's `t = GetType()`.
- strdemo: `ccPartCreate::GetBirthNum()` (26 words on one line; `num` in `v0`), `ccRandInt` with a `return` per branch (`rnum` in `v0`), SetRock
  written out (four lines), `opa` is the angle: `sceVu0RotMatrixZ( m, m, opa )` on a line of its own, in two functions.
- stfroll Except: `a = &orgnStrBuffer[i]` in the loop; ccThStaffRoll: `tsm` set after `new`. town01: the nearest surface's place is left by the helper itself.
- message Disp: `line` counts the shown lines, `iy` is the other branch's. fractal: the ends' tangents use `localVal[i + 1] - localVal[i]`; FIREFLY2::Draw's `x`, `y` are squares.
- dfcomplete Main: `xs = 0.0f; xo = xs;` has the right record but moves away from Vol. 2 (0 to 3 words, as every form that keeps `xs` in a
  variable of its own does): Vol. 2 records it as retail does, so what stood there isn't found; left.

## uprollstr.cpp
- `ccDamUprStr::GetEntry( ccList2 * )` clears both records of `damupr`; `ccGetSpc/Enemy/BossParam` those of `bprm`, `eprm`, `sprm`. CtrlAll's 53 words on
  one line are `ccCalcTagPos( vec, ivec, FZeroVector )`, a function of the group. Ctrl: `yd = now->addly; if ( yd != 0 )`.
- Lines 459 and 460 are a wrapped condition: `f = ...` first is 69 words off, `tpc = ...` 4.

## A texture's description (libcc3d.h, invented names)
- `ccTexChunkDesc::Init( flag, psm, tw, th, aref, mipmap )` and `ccBuffPos::Set( x, y )`: retail has the six stores on one line, in that
  order (not the members'), and the two on the next, at all six sites (town01-03, dungeon, world twice). Vol. 2's distance is unchanged.

## world.cpp
- DrawObject: `k = WrapCell( i ); l = WrapCell( j );` (two lines of 12 words; Vol. 2 the same code). SetMagicCircle: `k`, `l` are the random
  offsets and `w = i + k; h = j + l;` the place used twice, which clears three records. GetHeight: `x`, `y` copies of the parameters.
- `size = fieldrand( 10 ); MakeHill( size + 20 )`, `cnt++;` before its test, DrawRain's angle in three statements: retail's lines.
- Nothing left of their use: `idx` (SetSpecialObj), `cnt` (Generate, SetLake), `skip` (AddCenter), `err` (SetCover): neutral 0. A
  counting `cnt` in SetLake's loop leaves code (10 words).
- DrawMiniMap, provisional: with the halt now assembly the three `ccASSERT( 1 )` still do it, and a C store in their place doesn't.
  Tried instead: `subx` and `suby` through helpers that change their parameter in two steps: 21 unpaired, only the order of the two
  arguments and the registers of `subx`, `suby`, `alpha`; one-step, one-sided, `<<` and `+` forms 45 to 76. Left.
- Confirmed by the other games: SetMagicCircle (this form) and changeTEX (`GetChunk`) now match in Outbreak and Quarantine as well.
- MakeHill, provisional: an even-cell helper for SetHeight's arguments (`n /= 2; n *= 2;` or one step) leaves 53 to 64 words. The cast stays.

## Engine units, records and lines
- font: `GetPlName()`/`GetPlRealName()` (six sites, records of `name`); ccInitKanji's `ln` by `if`/`else` (a `?:` would record `v0`); Strcat's
  steps on their lines; `code` declared where it is set and Disp's later locals after the first loop (the original's order); `SetSize( afi, v )`.
  `dxo` (Disp) is in no other disc: neutral 0.0f.
- fade SendPacket: the two pairs of `i`, `e` belong to `if ( !flipFlag )` and `if ( pn )`, not to a bare block.
- ungzip: `GetByte()` returns `int` (records of `len`, `stamp`; the mangled name doesn't tell; `unsigned int` does it too).
- syspcm PlayThread: `tsm->GetParam( 1 )`, record of `f`. sysmem _ccFree: `size` set and then tested, three times; AddTbl:
  `ccHeapFreeList2::AddNext`, `AddBefore` (invented; five lines of retail hold the four stores each). sysaxis a2m: `c = sinf( a[3] )` first.
- world_man GetWordParamFromEvCode: `res` is set in the `if` in the first three passes; in the fourth too it is 9 words off, so that one returns
  `&top[i]`.
- libhit _ccHitCheckLM: a `while` (retail's lines). `mhit` is recorded in `v0`: an inline for the list's head or for the next element each
  clears it, and nothing tells which one: open.

## libcc3d.cpp, shadow.cpp, sprite.cpp
- Helpers of ours that retail's lines show written out in place, removed: DuplicateMaterial (ccMmat::Duplicate, with `data` set in the `if` that
  tests the member: five records), UpdateDirc, GetInvertMatrix (Direct, Spot, Omni), ChangeClut, ccSetScissor (its two depths are an array kept in registers,
  which leaves no record), `ccSprite::GetLayer` (four sites: `l = layer; if ( !l ) { l = ccLayer::GetActive(); }`, three lines of retail; the
  record of `l` comes from `GetActive()`).
- Helpers restored (invented): `ccMaterial::GetTexChunk()`; `ccDrawModelParam::SetModel( m )` and `SetMmat( m, n )` (four and ten stores on one line each);
  `SetDrawModelParam` (sysdrawenv.h) at six sites, with a fog argument; `ccShadowSubIVector` (five sites); `d[3] = 1` belongs to `ccShadowCross`.
- `layer->GetWork( size )`, not `packetCtrl.GetWork`: record of `pk` in TransFrameBuffer; used at every such site of the three units.
- ccObj::Draw has the same eight stores on one line, but the common inline with a flag for the primitive is 19 unpaired (the primitive is worked out
  first): written out.
- FOBJECT2::Draw: `x`, `y` hold the squares (records; Vol. 2 too). Plain copies are 2 unpaired.
- ccSetFogBlendColor: the tests read `ccDrawEnv::active` anew. ccSetColor: its locals belong to two inner blocks.
- Open: `bf` in ccModel::Draw (`v0`): `else bf = 2` 3 words, `int bf = 2` 4 words.
- Left: DuplicateBbox (its local is in no record, so it was a helper; its lines are only a body in the same file), wrapped arguments, macros of assembly.

## One line of retail, one call
- Existing functions that ours spelled out, now called: `ccSetFileListGcmn()` (nine ccSetFileList*; -inline auto expands it), `SetSmoke2d( i )`
  (WORLD::DrawEffect), `deleteAllObject()` (ccThEntryCtrlDelete), `GetScreenClip( vec )` (its int overload), the five-argument `SetFog`
  (its three-argument overload: 0 and 100 percent fold to the constants we had by hand).
- world.cpp is built with `-inline auto`: DrawEffect expands SetSmoke2d, which Init calls. `flags`: 40 match with auto at every level from 2, 39 without.
  MakeHill's cast and SetCenter were tried again under it: no change (63 unpaired without the cast).
- `tsm->SetDelete( func, data )` (exists in thread.h) at every thread of the lane: func and tmng are set on one line. **For the orchestrator:** the bosses,
  fellows, demo, desktop and others still store both by hand (`grep -B1 "tmng = "`).
- Helpers restored (invented names): `ccEntryCtrl::Routine`, `deleteOutsideRoot`, `saveEntry`; `WORLD_MAN::Draw`; `ccView::SetLayerScreen` (SetAspect,
  SetLayerCenter); `ccPad::SetDigitalStick` (twice in Read); `ccSysMenuItem::SetStatusColor` (five), `DispName` (two); `ccFreeMmatData`.
  ccEntryCtrl::Routine with the four loops in one body is 81 words off: the per-list helpers stay under it.
- Chains and conditions as one statement: `push = unpush = repeat = direct = 0`, `ep.param[0] = ... = -1`, ccPad::Ctrl's seven `scePadInfoAct`,
  the two chunk name compares.
- Left, one-line layout only: loops and `if`/`else` on one line (dungeon, field, opening, world's fobj2 tests, stfroll 488 and 489), `if ( entc ) delete entc;`
  (the test is in the code: the class has no destructor), ccDfComp's `cou0`/`cou1`.
- Other games: entryCircleObject and ccInitKanji now match in Outbreak and Quarantine.

## libccs.cpp, libccs2.cpp, system.cpp
- `ccLayer::GetView()` (invented): record of `saveView` in ccAnm::Draw, which then matches in Outbreak and Quarantine too.
- ccStream::InitScene: `new ccStreamDrawLayerList` with an inline constructor; `obj->index` read in place; its locals declared where they are used, which
  was the cause of all its differing records (same-named locals of several blocks). InitCCSys the same (`i` twice, `gs_limage`, `dma0`).
- Removed, since retail's lines show them written out: ccGetPcmBlock (record of `adrs`), ccSetBltGrpIndex (through `index`, a pointer, 10 unpaired otherwise),
  ccSetBbox (11 lines), ccDefaultShadowChunk.
- Statements split as retail has them: Decode_Layer (`pri`), Decode_Texture, Decode_Mmat01, Decode_Mmat02, nested `if`s in CompleteChunk, CompleteIndexChunkAdrs.
- Decode_Model: `c = ( max - min ) >> 1; min = ( min << 1 ) + c * -1;`: retail negates on the next line, and only a written factor of -1 gives that
  (`- c`, `+ -c`, `* 2 - c`, `+ ( 0 - c )`: 12 unpaired). Vol. 2 is nearer as well (137 to 122 words).
- DmacVIF1: its three tests are statements of their own, but three plain `if ( x ) { return; }` are 3 unpaired (an empty delay slot retail keeps), as with `goto`, a
  `switch`, nested or joined conditions; an `else` round the last test is exact. Which test had it isn't known: alt. forms with one or two are exact alike.
- `ccReadPads()` (invented): both pads' steps and reads, 70 words on one line of ccSystem::Ctrl.
- Declaration orders of libccs2: all as recorded.
- Open: `d16` in Decode_Mmat02 (`v0`: a cast of `&d32[5]`, `d32 += 5` first, an inline: no change); `model` in CompleteChunk (retail `v1`, ours `v0`: a macro
  form 2, the test after the assignment 3 unpaired).
- Left, layout only: `ccPageNum( ... ) * 64` on two lines (SetScreenModeMain), CompleteChunk 2865 (`n` and its test on one line).
- `calls` rows of ConvALCNum_*, ApplyClump, ~ccAnm, DelModelChunk, DelSceneObject, DecodeF_Note, PlayScene: only delay slots and one register order of the older
  compiler; the calls and their order are the same. ccAnmFindCntIndex with `return` in the loop 3, `| 1` 1 unpaired; index, pointer, reference: no difference.

## Conditions and statements (the `S` rows of every unit)
- **Two `&&` conditions on two retail lines are two nested `if`s, not one wrapped condition.** Some 55 `if`s of the lane changed, all exact. Evidence: the original
  put its brace at the end of the line (`} else if` shares a line with the statement before it), so a nested `if` stands on the very next line; after
  the block, retail's next line number leaves room for both closing braces, in seven places for exactly those and no blank line (town03 1012, dungeon 3158, 3221, 7373,
  7417, message 909, world 3609); in ccDeleteThread, EVENTAREAB8::Move and ~FOBJECT2 the second line holds the test and its statement; ConditionTimeCount's second
  line holds `ccMenu != 0` with the CheckMenuType test after it; CalcBattleDamage 1868/1869 had tested PPcount, PP and maxPP twice: once in each `if`.
  Which `&&` is the border was taken from the instructions' lines. Vol. 2's distance didn't change where it was tried (about ten of them). **For the orchestrator:** the units of the other lanes
  have the same rows (`lines -m`, `S` on an `if` with `&&`).
- A `for` whose set-up, test and step have lines of their own is a `while` (gamectrl's walks of the target lists, DrawCircleOnMiniMap).
- `x = y = 1.0f;` is two statements (opening, fractal, ccEntryFlyFontNew, CLOUD::SetPos); `x = f(); x &= 3;` (changeRoute), `* 3` (townSetup),
  `r = -1.0f * r;` (snow), `proj = tanf( proj );` in ccView::SetView. calcLeafPos, CheckSceneReplace, CollisionDetection, ccTransCode2Name, ConditionBattleEffect
  and cameraSoftResetParam match in Outbreak and Quarantine since then.
- Locals that had no use before and have one now: `deg0` and `cofst` (cameraPosCalc), `pcdist`, `step`, `bp` (rtownnpc), `openfile` (ccFileListLoad), `limit`
  (ccChar::Draw), `t` (ConditionBattleEffect: the type, not the job), `tpc` (the result of ccCalcTagPosChar), `cmnd` (_ChangeMode: `m_cmd`),
  `pBuffer` (mwBload: the address parameter; it isn't what stores through `argp`: 1 unpaired, so the marker stays), `z` (FCOVER::SetPosition: the parameter is set to 2.5).
- `bgcol = ccSys->bgColor;` before the test (DUNGEON::Draw) and, unused, in WORLD_MAN::RoomSelect, where retail loads ccSys on that line. ccGetBGColor
  (invented) is gone.
- ccCamDegMin fits cameraSoftResetParam as well, with `dd = 1950.0f; df = ( dd - dist ) / ( dd - 280.0f );`.
- ccDrawPacket::ReleaseCheckWork (invented) is gone: its statements have three lines. `i` holds the size (its recorded register); that `i` was used isn't proven.
- collisionQM: the three zero tests of an edge have an empty block and an `else` two lines below: the branch's target carries the `else`'s line. A negated
  condition, `||`, `goto` or wrapping keep the row.
- ccKanji::Init: `scw` and `sch` recorded, unread; the 8 of `new` is loaded on a line of its own, so one of the two is set to 8. Which one isn't known.
- ccRestoreSpcCondition: `return` for the event, then the second test (six lines apart).
- Declaration orders of all units but four functions as recorded. DrawMap of town02, 04 and 05: retail declares `px` first and spills `py`; with that order ours spills
  the other one (declared at use, other conditions, no casts: 8 to 34 unpaired). RequestStrPlayGH: `afterEventArea` isn't exact in retail's place.

### Left as it is
- `calls` rows: ChangeRequest (another overload in the older version), DrawRock, `_Random` (Vol. 2's Japanese font code), strdemo's
  Func_str9001, 0350, 0130, 0301 (the older compiler's array construction): nothing to change.
- FileReadTh, ccLoadStreamOnMemReadTh: `( rsize + 2047 ) / 2048` has a line of its own, but no recorded local takes it (`sect`, `rsize`, `blocksize`: 4 to 26 unpaired;
  a new local is exact and unrecorded).
- SetReadPointer: `cnt /= blockSize` is exact and gives `cnt` a register retail doesn't record. PlayThread 665: `data` or a wrapped call, same rows.
- SetAnalogStick (StickPow written out leaves an unrecorded `n`), NOISE (`DungeonFogOff` written out 4 unpaired), collisionLM and collisionQM 1258 and 1470 (`||` with
  its second half three lines below), ccMaterial::Init (two nested tests with one `else`), ccChatMsg::Disp 940 (only the load of the party's first member),
  ccChar::Draw 492 and boss.cpp's twin (only the load of `game->area`).

## `GetChunk( name )` for `GetChunkAdrsF( name, 0 )`
- The helper of libccs2.h (invented name) at all 232 sites of the lane's units. No change in Infection; in Outbreak and Quarantine the two STATICOBJECT constructors,
  EVENTAREA02::ChangeBlock, EVENTAREA07::ChangeBlock and the EVENTAREA06 constructor match with it and didn't before: their compiler
  tells the two apart. **For the orchestrator:** the other units still write the 0 (areab0 37 sites, effect 9, bosses, kyvia, gm*, merchan, fellow, skill, menu):
  `sed -E 's/GetChunkAdrsF\( (NAME), 0 \)/GetChunk( \1 )/'`, then `port` for the gains.
- Tried the same way and left, since no build tells them apart: `GetSubst( name )` for `GetSubstAdrsF( name, 0 )` (86 sites; ccStream would need its own), `GetObj( name )` for
  `GetObjAdrsF( name, 0, 0 )` (rtownnpc, 12 sites).
- Vol. 2 by site: no GetChunk site of ROOTTOWN03's constructor changes its count.

## Last `S` and `J` rows
- GetFreeWork: `while` loops with the step as a statement; the tag after the found one is worked out once, into `stag`. EigenVector: `f = fabs( f );` on its own
  line. DrawBoneType: `matOld = matNow;` stands after `dp++`. changeRoute: `randomize %= 4;` (with `& 3` the mask moves to the next statement).
- ccModelDmaTag_SetVertex, SetColor (`dp += sk2;`): `dp = dp + sk2`, `&dp[sk2]` and the step in the `for` keep the row, one sum is 16 unpaired. ccClump::Init 4877 (the
  store of `new`'s result on the next line): wrapping before or after `new` keeps it; no local is recorded. ccSetMaterialPacket 5982: only the load of
  `clutChunk`, four lines before its test (what a dropped test leaves; which one isn't known).
- Macros of assembly keep one row for each instruction (ccVu0*, _ccCheckBoundingBoxEx, ccSetLoadImageDL, ccSetBuffTransUV); ccModelDmaTag_GetUseSize and
  ccSetModelPacket: a wrapped sum and a wrapped argument.
- ccObjPartCreate0580::Ctrl 3243: `return ++time < timeEnd ? 0 : 1;` 3, `return ++time >= timeEnd;` 10 unpaired: statements on one line, as in the other `J` rows left (dungeon,
  field, opening, stfroll, world, CompleteChunk 2865, ccObj::Draw).
- ccSysMenu::MenuFunc 1138/1141: the call (expanded) and the test of its result, three lines apart. No local is recorded and the function has none; left.
