// strdemo.cpp -- the effects the streamed cutscene demos run over their
// scenes, one thread function a demo, driven by the scenes' notes

#include "source/strdemo.h"
#include "source/sdmng.h"
#include "source/calc.h"
#include "source/effect.h"
#include "source/sndlib.h"
#include "source/stream.h"
#include "system/syshelper.h"
#include <math.h>
#include <string.h>

// invented names: the events of a scene's notes
enum
{
    NOTE_EVENT_MSG = 0x8001,
    NOTE_EVENT_EX = 0x8010,
    NOTE_EVENT_MSG_CLEAR = 0x8011,
};

static void Func_str7100( ccTscb *tscb );
static void Func_str8000( ccTscb *tscb );
static void Func_str8800( ccTscb *tscb );
static void Func_str0001( ccTscb *tscb );
static void Func_str0090( ccTscb *tscb );
static void Func_str0110( ccTscb *tscb );
static void Func_str0120( ccTscb *tscb );
static void Func_str0130( ccTscb *tscb );
static void Func_str0150( ccTscb *tscb );
static void Func_str0240( ccTscb *tscb );
static void Func_str0250( ccTscb *tscb );
static void Func_str0300( ccTscb *tscb );
static void Func_str0301( ccTscb *tscb );
static void Func_str0305( ccTscb *tscb );
static void Func_str0350( ccTscb *tscb );
static void Func_str0570( ccTscb *tscb );
static void Func_str0580( ccTscb *tscb );
static void Func_str0581( ccTscb *tscb );
static void Func_str0610( ccTscb *tscb );
#if GAME >= 2
static void Func_str9003( ccTscb *tscb );
static void Func_str0710( ccTscb *tscb );
static void Func_str0770( ccTscb *tscb );
static void Func_str0780( ccTscb *tscb );
static void Func_str0820( ccTscb *tscb );
static void Func_str0821( ccTscb *tscb );
static void Func_str0880( ccTscb *tscb );
static void Func_str0932( ccTscb *tscb );
static void Func_str1040( ccTscb *tscb );
static void Func_str1041( ccTscb *tscb );
static void Func_str1050( ccTscb *tscb );
static void Func_str1070( ccTscb *tscb );
static void Func_str1090( ccTscb *tscb );
static void Func_str9903( ccTscb *tscb );
static void Func_str9204( ccTscb *tscb );
static void Func_str9902( ccTscb *tscb );
static void Func_str3000( ccTscb *tscb );
#endif
static void Func_str9000( ccTscb *tscb );
static void Func_str9001( ccTscb *tscb );

static demoFuncTbl StreamDemoFuncTbl[] = {
    { "str7100", Func_str7100 },
    { "str8000", Func_str8000 },
    { "str8800", Func_str8800 },
    { "str0001", Func_str0001 },
    { "str0090", Func_str0090 },
    { "str0110", Func_str0110 },
    { "str0120", Func_str0120 },
    { "str0130", Func_str0130 },
    { "str0150", Func_str0150 },
    { "str0240", Func_str0240 },
    { "str0250", Func_str0250 },
    { "str0300", Func_str0300 },
    { "str0301", Func_str0301 },
    { "str0305", Func_str0305 },
    { "str0350", Func_str0350 },
    { "str0570", Func_str0570 },
    { "str0580", Func_str0580 },
    { "str0581", Func_str0581 },
    { "str0610", Func_str0610 },
    { "str9101", Func_str9001 },
    { "str9104", Func_str9000 },
    { "str9102", Func_str8000 },
#if GAME >= 2
    { "str0710", Func_str0710 },
    { "str0770", Func_str0770 },
    { "str0780", Func_str0780 },
    { "str0820", Func_str0820 },
    { "str0821", Func_str0821 },
    { "str0880", Func_str0880 },
    { "str0885", Func_str0880 },
    { "str0932", Func_str0932 },
    { "str1040", Func_str1040 },
    { "str1041", Func_str1041 },
    { "str1050", Func_str1050 },
    { "str1070", Func_str1070 },
    { "str1090", Func_str1090 },
    { "str9204", Func_str9204 },
    { "str9205", Func_str9204 },
    { "str9206", Func_str9204 },
    { "str9201", Func_str9001 },
    { "str9301", Func_str9001 },
    { "str9202", Func_str8000 },
    { "str9302", Func_str8000 },
    { "str9203", Func_str9003 },
    { "str9303", Func_str9003 },
    { "str9207", Func_str9000 },
    { "str9304", Func_str9000 },
    { "str9902", Func_str9902 },
    { "str9903", Func_str9903 },
    { "str3010", Func_str3000 },
    { "str3020", Func_str3000 },
    { "str3030", Func_str3000 },
    { "str3040", Func_str3000 },
#endif
    { "", 0 },
};

// the heights of the characters, for the effect of a transfer
static float charHeightTbl[18] = {
    160.0f, 190.0f, 190.0f, 190.0f, 185.0f, 220.0f, 180.0f, 180.0f, 210.0f,
    190.0f, 150.0f, 170.0f, 170.0f, 175.0f, 170.0f, 165.0f, 160.0f, 210.0f
};

// the positions the transfer effects are started at, used in turn
static float vecWork[8][4];

// the directions of the hit marks, in degrees
static float hitRot0240[7][4] = {
    { 0.0f, 30.0f, 180.0f, 0.0f }, { 0.0f, 30.0f, 0.0f, 0.0f },
    { 0.0f, 30.0f, 180.0f, 0.0f }, { 0.0f, 30.0f, 0.0f, 0.0f },
    { 0.0f, 30.0f, 180.0f, 0.0f }, { 0.0f, 30.0f, 0.0f, 0.0f },
    { 0.0f, 30.0f, 180.0f, 0.0f }
};
static float hitRot0120a[3][4] = {
    { 0.0f, 30.0f, 180.0f, 0.0f }, { 0.0f, 30.0f, 0.0f, 0.0f },
    { 0.0f, 30.0f, 180.0f, 0.0f }
};
static float hitRot0250[1][4] = { { 0.0f, 0.0f, 0.0f, 0.0f } };
static float hitRot0301[1][4] = { { 0.0f, 30.0f, 180.0f, 0.0f } };
#if GAME >= 2
static float hitRot0880[4][4] = {
    { 0.0f, 30.0f, 180.0f, 0.0f }, { 0.0f, 30.0f, 0.0f, 0.0f },
    { 0.0f, 30.0f, 180.0f, 0.0f }, { 0.0f, 30.0f, 0.0f, 0.0f }
};
#endif

// the names of the bosses' skills: the stream, its texture and the name's line
#if GAME >= 2
static BossSkillNameTbl bossSkillNameTbl[7] = {
#else
static BossSkillNameTbl bossSkillNameTbl[6] = {
#endif
    { "xeffect", "TEX_detadrain", 0 }, { "x01", "TEX_kbi_skl", 2 },
    { "x02", "TEX_kbi_skl", 2 },       { "x03", "TEX_kbi_skl", 2 },
    { "x04", "TEX_kbi_skl", 2 },       { "x51", "TEX_gol_skl", 1 },
#if GAME >= 2
    { "x71", "TEX_tal_skl", 1 }
#endif
};

// the parts str0580 and str0581 throw, and the notes and objects they are
// thrown at
static ccEffPartParam0580 p0580 = {
    { 0.0f, 0.0f, 12.0f, 0.0f }, { 0.0f, 0.0f, -0.01f, 0.0f },
    6.0f, 6.0f, 0.5f, 0.5f, 1.0f, -0.05f, 360.0f, 100.0f, 0.0f, 0.0f,
    1, 1, 0x80606060
};
static ccEffPartParam0580 p0580_1 = {
    { 10.0f, 0.0f, 4.0f, 0.0f }, { 0.0f, 0.0f, -0.05f, 0.0f },
    2.0f, 2.0f, 0.1f, 0.1f, 1.0f, -0.05f, 360.0f, 70.0f, 0.0f, 0.0f,
    3, 0, 0x80606060
};
static ccEffPartParam0580 p0580_2 = {
    { 0.0f, 0.0f, 25.0f, 0.0f }, { 0.0f, 0.0f, -0.01f, 0.0f },
    6.0f, 6.0f, 0.5f, 0.5f, 1.0f, -0.04f, 360.0f, 800.0f, 0.0f, -100.0f,
    5, 0, 0x80606060
};
static ccEffPartParam0580 p0580_4 = {
    { 7.0f, -7.0f, 0.5f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f },
    2.0f, 1.0f, 0.1f, 0.1f, 1.0f, -0.01f, 360.0f, 300.0f, 0.0f, -100.0f,
    20, 0, 0x40606060
};
static ccObjPartParam0580 p0580_3 = {
    15.0f, -0.0f, 80.0f, 20.0f, -6.0f, 800.0f, 1.0f, 10.0f, 2.0f, 20.0f,
    { 0x3000, 0x2000, 1 }
};
static ccPartParam0580 p0580_0 = { &p0580_2, &p0580_3 };
static ccEventObjTbl eventObjTbl_0580[104] = {
    { 0, "EXT_t0", 2, &p0580_0 },
    { 500, "OBJ_pas_center01", 2, &p0580_0 },
    { 501, "OBJ_pas_center02", 2, &p0580_0 },
    { 502, "OBJ_pas_center03", 2, &p0580_0 },
    { 503, "OBJ_pas_center05", 2, &p0580_0 },
    { 504, "OBJ_pas_center04", 2, &p0580_0 },
    { 505, "OBJ_pas_center26", 2, &p0580_0 },
    { 506, "OBJ_pas_center06", 2, &p0580_0 },
    { 507, "OBJ_pas_center07", 2, &p0580_0 },
    { 508, "OBJ_pas_center08", 2, &p0580_0 },
    { 509, "OBJ_pas_center09", 2, &p0580_0 },
    { 510, "OBJ_pas_center10", 2, &p0580_0 },
    { 511, "OBJ_pas_center11", 2, &p0580_0 },
    { 512, "OBJ_pas_center12", 2, &p0580_0 },
    { 513, "OBJ_pas_center13", 2, &p0580_0 },
    { 514, "OBJ_pas_center14", 2, &p0580_0 },
    { 515, "OBJ_pas_center15", 2, &p0580_0 },
    { 516, "OBJ_pas_center26", 2, &p0580_0 },
    { 517, "OBJ_pas_center06", 2, &p0580_0 },
    { 518, "OBJ_pas_center07", 2, &p0580_0 },
    { 519, "OBJ_pas_center08", 2, &p0580_0 },
    { 520, "OBJ_pas_center09", 2, &p0580_0 },
    { 521, "OBJ_pas_center10", 2, &p0580_0 },
    { 522, "OBJ_pas_center11", 2, &p0580_0 },
    { 523, "OBJ_pas_center12", 2, &p0580_0 },
    { 524, "OBJ_pas_center13", 2, &p0580_0 },
    { 525, "OBJ_pas_center14", 2, &p0580_0 },
    { 526, "OBJ_pas_center15", 2, &p0580_0 },
    { 527, "OBJ_pas_center16", 2, &p0580_0 },
    { 528, "OBJ_pas_center17", 2, &p0580_0 },
    { 529, "OBJ_pas_center18", 2, &p0580_0 },
    { 530, "OBJ_pas_center19", 2, &p0580_0 },
    { 531, "OBJ_pas_center20", 2, &p0580_0 },
    { 532, "OBJ_pas_center21", 2, &p0580_0 },
    { 533, "OBJ_pas_center27", 2, &p0580_0 },
    { 534, "OBJ_pas_center22", 2, &p0580_0 },
    { 535, "OBJ_pas_center23", 2, &p0580_0 },
    { 536, "OBJ_pas_center24", 2, &p0580_0 },
    { 537, "OBJ_pas_center25", 2, &p0580_0 },
    { 538, "OBJ_pas_center28", 2, &p0580_0 },
    { 539, "OBJ_pas_center30", 2, &p0580_0 },
    { 540, "OBJ_pas_center31", 2, &p0580_0 },
    { 541, "OBJ_pas_center32", 2, &p0580_0 },
    { 542, "OBJ_pas_center34", 2, &p0580_0 },
    { 543, "OBJ_pas_center35", 2, &p0580_0 },
    { 544, "OBJ_pas_center36", 2, &p0580_0 },
    { 545, "OBJ_pas_center37", 2, &p0580_0 },
    { 546, "OBJ_pas_center38", 2, &p0580_0 },
    { 547, "OBJ_pas_center39", 2, &p0580_0 },
    { 548, "OBJ_pas_center40", 2, &p0580_0 },
    { 549, "OBJ_pas_center41", 2, &p0580_0 },
    { 550, "OBJ_pas_center42", 2, &p0580_0 },
    { 551, "OBJ_pas_center43", 2, &p0580_0 },
    { 552, "OBJ_pas_center44", 2, &p0580_0 },
    { 553, "OBJ_pas_center45", 2, &p0580_0 },
    { 554, "OBJ_pas_center46", 2, &p0580_0 },
    { 555, "OBJ_pas_center47", 2, &p0580_0 },
    { 556, "OBJ_pas_center48", 2, &p0580_0 },
    { 557, "OBJ_pas_center49", 2, &p0580_0 },
    { 558, "OBJ_pas_center50", 2, &p0580_0 },
    { 559, "OBJ_pas_center51", 2, &p0580_0 },
    { 560, "EXT_ex0b_l06b", 2, &p0580_0 },
    { 561, "OBJ_pas_center53", 2, &p0580_0 },
    { 562, "EXT_ex0b_l04", 2, &p0580_0 },
    { 563, "OBJ_pas_center34", 2, &p0580_0 },
    { 564, "OBJ_pas_center35", 2, &p0580_0 },
    { 565, "OBJ_pas_center36", 2, &p0580_0 },
    { 566, "OBJ_pas_center37", 2, &p0580_0 },
    { 567, "OBJ_pas_center38", 2, &p0580_0 },
    { 568, "OBJ_pas_center39", 2, &p0580_0 },
    { 569, "OBJ_pas_center40", 2, &p0580_0 },
    { 570, "OBJ_pas_center41", 2, &p0580_0 },
    { 571, "OBJ_pas_center42", 2, &p0580_0 },
    { 572, "OBJ_pas_center43", 2, &p0580_0 },
    { 573, "OBJ_pas_center44", 2, &p0580_0 },
    { 574, "OBJ_pas_center45", 2, &p0580_0 },
    { 575, "OBJ_pas_center46", 2, &p0580_0 },
    { 576, "OBJ_pas_center47", 2, &p0580_0 },
    { 577, "OBJ_pas_center48", 2, &p0580_0 },
    { 578, "OBJ_pas_center49", 2, &p0580_0 },
    { 579, "OBJ_pas_center50", 2, &p0580_0 },
    { 580, "OBJ_pas_center51", 2, &p0580_0 },
    { 581, "EXT_ex0b_l06b", 2, &p0580_0 },
    { 582, "OBJ_pas_center01", 0, &p0580 },
    { 583, "EXT_ex0b_l03", 2, &p0580_0 },
    { 584, "EXT_ex0b_l04", 0, &p0580 },
    { 585, "EXT_ex0b_l02", 0, &p0580 },
    { 586, "EXT_ex0b_l01", 0, &p0580 },
    { 587, "OBJ_pas_center34", 2, &p0580_0 },
    { 588, "OBJ_pas_center35", 2, &p0580_0 },
    { 589, "OBJ_pas_center36", 2, &p0580_0 },
    { 590, "OBJ_pas_center37", 2, &p0580_0 },
    { 591, "OBJ_pas_center38", 2, &p0580_0 },
    { 592, "OBJ_pas_center39", 2, &p0580_0 },
    { 593, "OBJ_pas_center40", 2, &p0580_0 },
    { 594, "OBJ_pas_center41", 2, &p0580_0 },
    { 595, "OBJ_pas_center42", 2, &p0580_0 },
    { 596, "OBJ_pas_center43", 2, &p0580_0 },
    { 597, "OBJ_pas_center44", 2, &p0580_0 },
    { 598, "OBJ_pas_center45", 2, &p0580_0 },
    { 599, "OBJ_pas_center46", 2, &p0580_0 },
    { 600, "OBJ_pas_center47", 2, &p0580_0 },
    { 601, "OBJ_eda_center01", 2, &p0580_0 },
    { 100000, 0, 0, 0 }
};
static ccEventObjTbl eventObjTbl_0581[6] = {
    { 0, "EXT_t0", 2, &p0580_0 },
    { 602, "EXT_t0", 0, &p0580_1 },
    { 603, "EXT_t0", 0, &p0580_1 },
    { 604, "EXT_t0", 0, &p0580_1 },
    { 607, "OBJ_marker01", 0, &p0580_4 },
    { 100000, 0, 0, 0 }
};

#if GAME >= 2
// the notes and objects str0710 throws str0580's effects from
static ccEventObjTbl eventObjTbl_0710[6] = {
    { 0, "EXT_t0", 2, &p0580_0 },
    { 602, "EXT_t0", 0, &p0580_1 },
    { 603, "EXT_t0", 0, &p0580_1 },
    { 604, "EXT_t0", 0, &p0580_1 },
    { 607, "OBJ_marker01", 0, &p0580_4 },
    { 100000, 0, 0, 0 }
};
static char str0710mes00[] = "We had come so far,\nbut we knew so little...";
static char str0710mes00p[] = "\x82\xa8\x82\xea\x82\xbd\x82\xbf\x82\xcd\x81"
    "A\x89\xbd\x82\xe0\x82\xed\x82\xa9\x82\xc1\x82\xbf\x82\xe1\x82\xa2"
    "\x82\xc8\x82\xa9\x82\xc1\x82\xbd\x81" "B";
static char str0710mes01[] = "And now, the true battle is\nabout to begin...";
// retail addresses it outside small data, so its declared size is over 8 bytes
// (the size is invented)
static char str0710mes01p[16] = "\x82\xc6\x81" "c\x81" "c";
#endif

#if GAME >= 2
// the lines of str1040, and their parody forms
ccEvMsgData strMsg1040[4] = {
    { 0, 0, "I must... " },
    { 0, 0, "To go where she is..." },
    { 0, 0, "But I must..." },
    { 0, 0, "Emma, please give me a little more" }
};
ccEvMsgData strMsg1040p[4] = {
    { 0, 0, "\x82\xa8\x82\xa9\x82\xa0\x82\xb3\x82\xf1\x81" "c\x81" "c" },
    { 0, 0,
      "\x82\xbb\x82\xea\x82\xc5\x82\xe0\x81" "A\x82\xda\x82\xad\x82\xcd"
      "\x81" "A\x91\xb6\x8d\xdd\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb7"
      "\x81" "B" },
    { 0, 0, "\x82\xa8\x82\xa9\x82\xa0\x82\xb3\x82\xf1\x81" "c\x81" "c" },
    { 0, 0, "\x90S\x82\xa9\x82\xe7\x81H\x81\\\x81\\" }
};
#endif
static float str0581Fog[2] = { 30000.0f, 50000.0f };

// the scales of the three rocks of str0580
static float rockScaleTbl[4] = { 0.2f, 0.4f, 1.0f, 1.0f };

#if GAME >= 2
// the chunk and size of each of str1070's rocks
static Part1070Tbl part1070Tbl[10] = {
    { 4, 1.5f }, { 5, 0.8f }, { 4, 1.2f }, { 2, 0.6f }, { 4, 0.9f },
    { 4, 0.6f }, { 1, 0.4f }, { 0, 0.2f }, { 2, 1.0f }, { 1, 0.7f }
};
#endif


#if GAME >= 2
// the rocks of str1070
static ccObjPartParam1070 param1070_1 = {
    2900.0f, 1000.0f, -15.0f, 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, 20.0f, 50.0f,
    1.0f, 5.0f, 2.0f, 10.0f, { 2048, 0, 300 }
};
static ccObjPartParam1070 param1070_1s = {
    2900.0f, 1000.0f, -15.0f, 10.0f, 0.0f, 0.0f, 0.0f, 500.0f, 20.0f, 50.0f,
    1.0f, 5.0f, 2.0f, 10.0f, { 65536, 0, 1 }
};
static ccObjPartParam1070 param1070_2 = {
    4000.0f, 2200.0f, 20.0f, 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, 20.0f, 50.0f,
    1.0f, 5.0f, 2.0f, 10.0f, { 2048, 0, 200 }
};
static ccObjPartParam1070 param1070_2s = {
    4000.0f, 2200.0f, 20.0f, 10.0f, 0.0f, 0.0f, 0.0f, 500.0f, 20.0f, 50.0f,
    1.0f, 5.0f, 2.0f, 10.0f, { 65536, 0, 1 }
};
static ccObjPartParam1070 param1070_4 = {
    3000.0f, 2000.0f, 120.0f, 120.0f, 0.0f, 1.0f, 500.0f, 1000.0f, 20.0f, 50.0f,
    1.0f, 5.0f, 2.0f, 10.0f, { 3072, 0, 200 }
};
static ccObjPartParam1070 param1070_4s = {
    3000.0f, 2000.0f, 150.0f, 120.0f, 0.0f, 1.0f, 1000.0f, 2000.0f, 20.0f, 50.0f,
    1.0f, 5.0f, 2.0f, 10.0f, { 65536, 0, 1 }
};
static ccObjPartParam1070 param1070_5 = {
    1000.0f, 4000.0f, 15.0f, 200.0f, 0.0f, 1.0f, 0.0f, 3000.0f, 10.0f, 30.0f,
    1.0f, 5.0f, 2.0f, 10.0f, { 262144, 0, 1 }
};
#endif
int eventMsg = -2;
static int vecWorkCnt;
static ccTscb *eventExTscb;
static ccTscb *eventExTscb2;
static unsigned int eventExNum;
static ccAnmNote eventExNoteTbl[8];
static unsigned int eventExNoteParamTbl[8];

// invented name: a stream of the scene's, under its name or under its name
// with a p added
static inline ccStream *ccGetStreamCcs( char const *name )
{
    ccStream *ccs;
    char buf[16];
    int len;

    ccs = ccStream::GetCCSAdrsNE( name );
    if ( !ccs )
    {
        len = strlen( name );
        strcpy( buf, name );
        buf[len] = 'p';
        buf[len + 1] = 0;
        ccs = ccStream::GetCCSAdrs( buf );
    }
    return ccs;
}

// the name's sprite is made only on the screens that show the game
inline BossSkillName::BossSkillName( int no )
{
    BossSkillNameTbl *tbl = &bossSkillNameTbl[no];

    if ( !game )
    {
    none:
        // RULE-EXCEPTION: R17, PROVISIONAL-GOTO: Func_str9000 (AGENTS.md; to be revisited)
        // retail has this block once, and jumps back to it from the test below; no form without a label gives that
        layer = 0;
        mask = 0;
    }
    else if ( game->status == 2 || game->status == 7 )
    {
        goto none;
    }
    else
    {
        layer = new ccLayer( 101, 0 );
        mask = new ccMask( 128, 0 );
        mask->SetLayer( layer );
        mask->SetTex( (char *)tbl->ccsName, (char *)tbl->texName, 1 );
        index = tbl->index;
    }
}

// invented name: a random value from 0 up to max
static inline float ccRandMax( float max )
{
    return max * rand() / 2147483648.0f;
}

// invented name: switches the fog of the stream's objects named in a list
// that ends with an empty name
static inline void ccSetStreamFogSw( ccStream *ccs, char **names, int sw )
{
    int i;
    ccObj *obj;

    for ( i = 0; names[i][0]; i++ )
    {
        obj = (ccObj *)ccs->GetSubstAdrsF( names[i], 0 );
        if ( obj )
        {
            ccSetObjFogSw( obj, sw );
        }
    }
}

// invented name: takes the latest of the queued notes and its parameter
static inline ccAnmNote *ccGetEventExNote( unsigned int &param )
{
    if ( eventExNum )
    {
        eventExNum--;
        param = eventExNoteParamTbl[eventExNum];
        return &eventExNoteTbl[eventExNum];
    }
    param = 0;
    return 0;
}

// invented name: a transfer effect at the object a note names, as tall as
// that character
static inline void ccTransferStrNote( ccAnmNote *note, int chara, ccLayer *layer )
{
    if ( layer )
    {
        note->coord->SetLWMatrix();
        sceVu0CopyVector( vecWork[vecWorkCnt], note->coord->lwMatrix[3] );
        effTransferStr( vecWork[vecWorkCnt], charHeightTbl[chara], layer );
        vecWorkCnt++;
        if ( vecWorkCnt >= 8 )
        {
            vecWorkCnt = 0;
        }
    }
}

// invented name: a hit mark at the object a note names, turned by rot degrees
static inline void ccHitMarkStrNote( ccAnmNote *note, float *rot, ccLayer *layer )
{
    float r[4];

    if ( layer )
    {
        r[0] = rot[0] * PI / 180.0f;
        r[1] = rot[1] * PI / 180.0f;
        r[2] = rot[2] * PI / 180.0f;
        note->coord->SetLWMatrix();
        sceVu0CopyVector( vecWork[vecWorkCnt], note->coord->lwMatrix[3] );
        effHitMarkStr( vecWork[vecWorkCnt], r, layer );
        vecWorkCnt++;
        if ( vecWorkCnt >= 8 )
        {
            vecWorkCnt = 0;
        }
    }
}

#if GAME >= 2
/*
================
ccStrMsgLine::ccStrMsgLine
================
*/
ccStrMsgLine::ccStrMsgLine()
{
    kanji = new ccKanji( 3, 8 );
    mes[0] = 0;
    mesNum = 0;
    xpos = 0;
    ypos = 0;
    SetSpriteColor( kanji, 7 );
    kanji->SetAlpha( 128 );
}

/*
================
ccStrMsgLine::~ccStrMsgLine
================
*/
ccStrMsgLine::~ccStrMsgLine()
{
    delete kanji;
    kanji = 0;
    mes[0] = 0;
    mesNum = 0;
}

/*
================
ccStrMsg::Ctrl

steps the alpha to its end and sets it on the lines
================
*/
void ccStrMsg::Ctrl()
{
    int i;

    if ( alphaAdd != 0.0f )
    {
        alpha += alphaAdd;
        if ( alphaAdd < 0.0f )
        {
            if ( alpha < alphaEnd )
            {
                alpha = alphaEnd;
                alphaAdd = 0.0f;
            }
        }
        else if ( alpha > alphaEnd )
        {
            alpha = alphaEnd;
            alphaAdd = 0.0f;
        }
        for ( i = 0; i < lineNum; i++ )
        {
            ml[i].kanji->SetAlpha( (int)( 128.0f * alpha ) );
        }
    }
}

/*
================
ccStrMsg::SetMes

splits a text into the lines of the message
================
*/
void ccStrMsg::SetMes( const char *mes )
{
    int i;
    int mesNum;
    int j;
    const char *mesTop;

    for ( i = 0; i < lineNum; i++ )
    {
        ml[i].mes[0] = 0;
    }
    lineNum = 0;
    for ( i = 0; i < 10; i++ )
    {
        mesTop = mes;
        mesNum = 0;
        while ( *mes != '\n' && *mes )
        {
            mes++;
            mesNum++;
        }
        if ( mesNum > 40 )
        {
            mesNum = 40;
        }
        for ( j = 0; j < mesNum; j++ )
        {
            ml[i].mes[j] = mesTop[j];
        }
        ml[i].mes[j] = 0;
        ml[i].mesNum = mesNum;
        ml[i].xpos = 0;
        ml[i].ypos = fontDy * i;
        if ( !*mes )
        {
            lineNum = i + 1;
            return;
        }
        mes++;
    }
    lineNum = i;
}

/*
================
ccStrMsg::SetMes

the same, up to line lnum
================
*/
void ccStrMsg::SetMes( const char *mes, int lnum )
{
    int i;
    int mesNum;
    int j;
    const char *mesTop;

    for ( i = 0; i < lineNum; i++ )
    {
        ml[i].mes[0] = 0;
    }
    lineNum = 0;
    for ( i = 0; i < 10; i++ )
    {
        mesTop = mes;
        mesNum = 0;
        while ( *mes )
        {
            mes++;
            mesNum++;
        }
        if ( mesNum > 40 )
        {
            mesNum = 40;
        }
        for ( j = 0; j < mesNum; j++ )
        {
            ml[i].mes[j] = mesTop[j];
        }
        ml[i].mes[j] = 0;
        ml[i].mesNum = mesNum;
        ml[i].xpos = 0;
        ml[i].ypos = fontDy * i;
        if ( i >= lnum )
        {
            lineNum = i + 1;
            return;
        }
        mes++;
    }
    lineNum = i;
}
#endif

/*
================
ccEventObj::SetObj
================
*/
ccCoord *ccEventObj::SetObj( unsigned int eventNum )
{
    ccEventObjTbl *l_tbl;

    l_tbl = Tbl();
    if ( l_tbl->eventNum < eventNum )
    {
        do
        {
            l_tbl++;
            if ( eventNum == l_tbl->eventNum )
            {
                goto found;
            }
        } while ( eventNum < l_tbl->eventNum );
    }
    else if ( eventNum < l_tbl->eventNum )
    {
        do
        {
            l_tbl--;
            if ( eventNum == l_tbl->eventNum )
            {
                goto found;
            }
        } while ( eventNum > l_tbl->eventNum );
    }
    return 0;

found:
    SetCoord( l_tbl );
    tbl = l_tbl;
    return coord;
}

/*
================
ccStrPart::~ccStrPart
================
*/
ccStrPart::~ccStrPart()
{
}

/*
================
ccPartCreate::~ccPartCreate
================
*/
ccPartCreate::~ccPartCreate()
{
}

/*
================
ccStrPart::Ctrl
================
*/
int ccStrPart::Ctrl()
{
    return 1;
}

/*
================
ccPartCreate::Ctrl
================
*/
int ccPartCreate::Ctrl()
{
    return 1;
}

/*
================
ccSetStreamDemoNote
================
*/
static void ccSetStreamDemoNote( ccAnmNote *anmNote )
{
    switch ( anmNote->event )
    {
    case NOTE_EVENT_EX:
        if ( eventExTscb )
        {
            if ( eventExNum < 8 )
            {
                eventExNoteTbl[eventExNum] = *anmNote;
                eventExNoteParamTbl[eventExNum] = anmNote->param;
                eventExNum++;
            }
        }
        break;
    case NOTE_EVENT_MSG_CLEAR:
        eventMsg = -1;
        break;
    case NOTE_EVENT_MSG:
        eventMsg = anmNote->param;
        break;
    }
    ccSndStreamSE( anmNote );
}

/*
================
ccGetStreamDemoMsg
================
*/
int ccGetStreamDemoMsg()
{
    int value;

    value = eventMsg;
    eventMsg = -2;
    return value;
}

/*
================
Func_str8000
================
*/
static void Func_str8000( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            default:
                switch ( eventExNoteParam % 10 )
                {
                case 1:
                    rn->Start();
                    break;
                case 2:
                    rn->Stop();
                    break;
                case 3:
                    br->flag = 1;
                    break;
                case 4:
                    br->flag = 0;
                    break;
                case 5:
                    bs->Reflex( 1.015f, 0x50808080 );
                    break;
                case 6:
                    bs->Stop();
                    break;
                case 7:
                    fd->Fade( 1, 0xffffff, 0x80ffffff );
                    break;
                case 8:
                    fd->Fade( 1, 0x80ffffff, 0xffffff );
                    break;
                }
                break;
            case 55:
                bs->Reflex( 1.125f, 0x48808080 );
                break;
            case 999:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0xffffff, 0x80ffffff );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
    while ( 1 )
    {
        tscb->Breath( 1 );
    }
}

/*
================
Func_str8800
================
*/
static void Func_str8800( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            default:
                switch ( eventExNoteParam % 10 )
                {
                case 1:
                    rn->Start();
                    break;
                case 2:
                    rn->Stop();
                    break;
                case 3:
                    br->flag = 1;
                    break;
                case 4:
                    br->flag = 0;
                    break;
                case 5:
                    bs->Reflex( 1.005f, 0x60808080 );
                    break;
                case 6:
                    bs->Stop();
                    break;
                case 7:
                    fd->Fade( 1, 0xffffff, 0x80ffffff );
                    break;
                case 8:
                    fd->Fade( 1, 0x80ffffff, 0xffffff );
                    break;
                }
                break;
            case 999:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0xffffff, 0x80ffffff );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
    while ( 1 )
    {
        tscb->Breath( 1 );
    }
}

/*
================
Func_str9001sub
================
*/
static void Func_str9001sub( unsigned int eventExNoteParam, ccStrEffectCtrl *ectrl, ccStream *ccs )
{
    unsigned int tim;

    switch ( eventExNoteParam )
    {
    default:
        switch ( eventExNoteParam % 10 )
        {
        case 1:
            ectrl->rn->Start();
            break;
        case 2:
            ectrl->rn->Stop();
            break;
        case 3:
            ectrl->br->Start();
            break;
        case 4:
            ectrl->br->Stop();
            break;
        case 5:
            ectrl->bs->Reflex( 1.0f, 0x48808080 );
            ectrl->bs->SetFadeOut( 60 );
            break;
        case 6:
            ectrl->bs->StartFadeOut();
            break;
        case 7:
            ectrl->fd->Fade( 1, 0xffffff, 0x80ffffff );
            break;
        case 8:
            ectrl->fd->Fade( 1, 0x80ffffff, 0xffffff );
            break;
        }
        break;
    case 999:
        tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
        ectrl->fd->Fade( tim, 0xffffff, 0x80ffffff );
        break;
    }
}

/*
================
Func_str9001
================
*/
static void Func_str9001( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;

    ccs = (ccStream *)tscb->GetParam( 0 );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records these four; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            Func_str9001sub( eventExNoteParam, ectrl, ccs );
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
    while ( 1 )
    {
        tscb->Breath( 1 );
    }
}

/*
================
Func_str9000
================
*/
static void Func_str9000( ccTscb *tscb )
{
    ccStream *ccs;
    ccView *view;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    view = ccs->defaultLayer->view;
    view->SetFrame( 0.0f, 30.0f, 512.0f, 324.0f, 256.0f, 162.0f, 1.0f, 0.84375f );
    ccs->drawEnv->SetFog( 1500.0f, 12000.0f, 0.0f, 70.0f, 0x1e1e1e );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    ectrl->bsn = new BossSkillName( 0 );
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            default:
                switch ( eventExNoteParam % 10 )
                {
                case 1:
                    rn->Start();
                    break;
                case 2:
                    rn->Stop();
                    break;
                case 3:
                    br->flag = 1;
                    break;
                case 4:
                    br->flag = 0;
                    break;
                case 5:
                    bs->Reflex( 1.01f, 0x50808080 );
                    bs->SetFadeOut( 15 );
                    break;
                case 6:
                    bs->StartFadeOut();
                    break;
                case 7:
                    fd->Fade( 1, 0xffffff, 0x80ffffff );
                    break;
                case 8:
                    fd->Fade( 1, 0x80ffffff, 0xffffff );
                    break;
                }
                break;
            case 989:
                fd->Fade( 4, 0xffffff, 0x80ffffff );
                break;
            case 910:
                fd->Fade( 12, 0x80ffffff, 0xffffff );
                break;
            case 999:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0xffffff, 0x80ffffff );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    delete ectrl;
    ccDeleteThread( tscb );
    while ( 1 )
    {
        tscb->Breath( 1 );
    }
}

#if GAME >= 2
/*
================
Func_str9003
================
*/
static void Func_str9003( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    ccs->drawEnv->SetFog( 1500.0f, 12000.0f, 0.0f, 70.0f, 0x1e1e1e );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records rn and br; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 5:
                bs->Reflex( 1.01f, 0x60808080 );
                bs->SetFadeOut( 15 );
                break;
            case 6:
                bs->StartFadeOut();
                break;
            case 900:
                fd->Fade( 15, 0x80ffffff, 0xffffff );
                break;
            case 899:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0xffffff, 0x80ffffff );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
    while ( 1 )
    {
        tscb->Breath( 1 );
    }
}
#endif

/*
================
Func_str7100
================
*/
static void Func_str7100( ccTscb *tscb )
{
    ccStream *ccs;
    int ccsnum;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;

    ccs = (ccStream *)tscb->GetParam( 0 );
    ccsnum = ccs->ccsName[4] - '0';
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd; // the debug info records it; nothing reads it
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam % 10 )
            {
            case 5:
                // the original's two branches ask for the same reflection
                if ( ccsnum == 2 )
                {
                    bs->Reflex( 1.015f, 0x50808080 );
                }
                else
                {
                    bs->Reflex( 1.015f, 0x50808080 );
                }
                break;
            case 6:
                bs->Stop();
                break;
            case 3:
                br->flag = 1;
                break;
            case 4:
                br->flag = 0;
                break;
            case 1:
                rn->Start();
                break;
            case 2:
                rn->Stop();
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
    while ( 1 )
    {
        tscb->Breath( 1 );
    }
}

/*
================
Func_str0001
================
*/
static void Func_str0001( ccTscb *tscb )
{
    static float fogt[2] __attribute__( ( section( ".data" ) ) ) = { 7500.0f, 20000.0f };
    static char *fogOffObj[5] = {
        "OBJ_se1_6bac1", "OBJ_se1_6clo1_1", "OBJ_se1_6clo1_2",
        "OBJ_se1_6moo1", ""
    };
    ccStream *ccs;
    ccObj *obj;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    obj = (ccObj *)ccs->GetSubstAdrsF( "OBJ_se1_6flo1", 0 );
    obj->SetRenderState( CC_RENDER_STATE_TYPE( 1 ), 0 );
    ccSetStreamFogSw( ccs, fogOffObj, 0 );
    ccs->drawEnv->SetFog( fogt[0], fogt[1], 0 );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br; // the debug info records it; nothing reads it
    bs->layer = (ccLayer *)ccs->GetSubstAdrsF( "LYR_jm", 0 );
    bs->Reflex( 1.015f, 0x58808080 );
    fd->Fade( 30, 0x80000000, 0 );
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 5:
                bs->Reflex( 1.015f, 0x58808080 );
                break;
            case 15:
                bs->Reflex( 1.015f, 0x60808080 );
                break;
            case 6:
                bs->Reflex( 1.015f, 0x50808080 );
                break;
            case 11:
                rn->Start();
                break;
            case 12:
                rn->Stop();
                break;
            case 999:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0xffffff, 0x80ffffff );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str0150
================
*/
static void Func_str0150( ccTscb *tscb )
{
    static char *fogObj0150[2] = { "OBJ_sfp7bac2", "" };
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccScFade_sc *fd;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ccs->drawEnv->SetFog( 1000.0f, 7500.0f, 0.0f, 85.0f, 0x144870 );
    ccSetStreamFogSw( ccs, fogObj0150, 0 );
    ectrl = new ccStrEffectCtrl( ccs );
    fd = ectrl->fd;
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 500:
                ccTransferStrNote( eventExNote, 0, strEffLayer );
                break;
            case 899:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0, 0x80000000 );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
    while ( 1 )
    {
        tscb->Breath( 1 );
    }
}

/*
================
Func_str0300
================
*/
static void Func_str0300( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 55:
                bs->Reflex( 1.125f, 0x48808080 );
                break;
            case 75:
                bs->Reflex( 1.015f, 0x40808080 );
                break;
            case 999:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0xffffff, 0x80ffffff );
                break;
            default:
                switch ( eventExNoteParam % 10 )
                {
                case 1:
                    rn->Start();
                    break;
                case 2:
                    rn->Stop();
                    break;
                case 3:
                    br->flag = 1;
                    break;
                case 4:
                    br->flag = 0;
                    break;
                case 5:
                    bs->Reflex( 1.015f, 0x50808080 );
                    break;
                case 6:
                    bs->Stop();
                    break;
                case 7:
                    fd->Fade( 1, 0xffffff, 0x80ffffff );
                    break;
                case 8:
                    fd->Fade( 1, 0x80ffffff, 0xffffff );
                    break;
                }
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str0240
================
*/
static void Func_str0240( ccTscb *tscb )
{
    ccStream *ccs;
    ccObj *kite;
    int hitRotCnt;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    // the debug info records it; nothing reads it
    kite = (ccObj *)ccs->GetSubstAdrsF( "OBJ_trall", 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    hitRotCnt = 0;
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records rn, bs and br; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 610:
            case 611:
            case 600:
            case 601:
            case 602:
            case 603:
            case 604:
            case 605:
                ccHitMarkStrNote( eventExNote, hitRot0240[hitRotCnt++], strEffLayer );
                break;
            case 899:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0, 0x80000000 );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str0250
================
*/
static void Func_str0250( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 5:
                bs->Reflex( 1.015f, 0x50808080 );
                bs->SetFadeOut( 15 );
                break;
            case 15:
                bs->Reflex( 1.03f, 0x40808080 );
                bs->SetFadeOut( 15 );
                break;
            case 25:
                bs->Reflex( 1.015f, 0x40808080 );
                break;
            case 900:
                fd->Fade( 10, 0x80ffffff, 0xffffff );
                break;
            case 910:
            case 920:
            case 930:
                bs->Reflex( 1.0f, 0.4f * PI / 180.0f, 0x50808080 );
                fd->Fade( 10, 0x80ffffff, 0xffffff );
                break;
            case 940:
                bs->Stop();
                fd->Fade( 10, 0x80ffffff, 0xffffff );
                break;
            case 989:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0xffffff, 0x80ffffff );
                break;
            case 601:
                ccHitMarkStrNote( eventExNote, hitRot0250[0], strEffLayer );
                break;
            default:
                switch ( eventExNoteParam % 10 )
                {
                case 1:
                    rn->Start();
                    break;
                case 2:
                    rn->Stop();
                    break;
                case 3:
                    br->Start();
                    break;
                case 4:
                    br->Stop();
                    break;
                case 6:
                    bs->StartFadeOut();
                    break;
                }
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str0570
================
*/
static void Func_str0570( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        if ( ccs->frameNow == 1455 )
        {
            fd->Fade( 10, 0x80ffffff, 0xffffff );
        }
        if ( ccs->frameNow == 1470 )
        {
            fd->Delete();
        }
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 15:
                bs->Reflex( 1.001f, 0x61808080 );
                break;
            case 25:
                bs->Reflex( 1.001f, 0x61808080 );
                bs->SetFadeOut( 64 );
                break;
            case 45:
                bs->Reflex( 1.015f, 0x40808080 );
                break;
            case 55:
                bs->Reflex( 1.015f, 0x40808080 );
                bs->SetFadeOut( 32 );
                break;
            case 999:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0xffffff, 0x80ffffff );
                break;
            case 500:
                ccTransferStrNote( eventExNote, 0, strEffLayer );
                break;
            default:
                switch ( eventExNoteParam % 10 )
                {
                case 1:
                    rn->Start();
                    break;
                case 2:
                    rn->Stop();
                    break;
                case 3:
                    br->flag = 1;
                    break;
                case 4:
                    br->flag = 0;
                    break;
                case 5:
                    bs->Reflex( 1.015f, 0x50808080 );
                    break;
                case 6:
                    bs->StartFadeOut();
                    break;
                case 7:
                    fd->Fade( 1, 0xffffff, 0x80ffffff );
                    break;
                case 8:
                    fd->Fade( 1, 0x80ffffff, 0xffffff );
                    break;
                }
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
ccObjPart0580::Ctrl
================
*/
int ccObjPart0580::Ctrl()
{
    sceVu0AddVector( pos, pos, spd );
    sceVu0AddVector( spd, spd, acl );
    ccRotate( rot[1], rotspd[1] );
    ccRotate( rot[2], rotspd[2] );
    obj.SetMatrix_PosRotXYZScale( pos, rot, scale );
    if ( !obj.CheckBoundingBox() )
    {
        return 1;
    }
    obj.Draw( 1.0f );
    return 0;
}

/*
================
ccObjPartCreate0580::Ctrl
================
*/
int ccObjPartCreate0580::Ctrl()
{
    class S
    {
    public:
        sceVu0FMATRIX m0;
        sceVu0FVECTOR v0;
        sceVu0FVECTOR v1;
        sceVu0FVECTOR v2;
    };

    int i;
    int num;
    S *s;
    ccObjPart0580 *op;
    float opa;
    int rnum;

    if ( coord && param )
    {
        num = GetBirthNum();
        for ( i = 0; i < num; i++ )
        {
            s = (S *)ccSpadAlloc( sizeof( S ) );
            op = new ccObjPart0580;
            grp->root.Add( op );
            coord->SetLWMatrix();
            ccVu0ZeroVector( s->v0 );
            ccVu0ZeroVector( s->v1 );
            ccVu0ZeroVector( s->v2 );
            sceVu0UnitMatrix( s->m0 );
            opa = PI * ( ccRandMax( 360.0f ) - 180.0f ) / 180.0f;
            sceVu0RotMatrixZ( s->m0, s->m0, opa );
            s->v0[0] = ccRandMax( param->offsetPosR );
            s->v1[0] = ccRandMax( param->xyspd );
            s->v2[0] = ccRandMax( param->xyacl );
            sceVu0ApplyMatrix( s->v0, s->m0, s->v0 );
            sceVu0ApplyMatrix( s->v1, s->m0, s->v1 );
            sceVu0ApplyMatrix( s->v2, s->m0, s->v2 );
            sceVu0AddVector( s->v0, s->v0, coord->lwMatrix[3] );
            s->v1[2] = param->zspd + ccRandMax( param->zspd2 );
            s->v2[2] = param->zacl;
            sceVu0CopyVector( op->pos, s->v0 );
            sceVu0CopyVector( op->spd, s->v1 );
            sceVu0CopyVector( op->acl, s->v2 );
            ccVu0ZeroVector( s->v0 );
            ccVu0ZeroVector( s->v1 );
            s->v0[0] = PI * ( -180.0f + ccRandMax( 360.0f ) ) / 180.0f;
            s->v0[1] = PI * ( -180.0f + ccRandMax( 360.0f ) ) / 180.0f;
            s->v1[1] = PI * ( param->yrot + ccRandMax( param->yrot2 ) ) / 180.0f;
            s->v1[2] = PI * ( param->zrot + ccRandMax( param->zrot2 ) ) / 180.0f;
            sceVu0CopyVector( op->rot, s->v0 );
            sceVu0CopyVector( op->rotspd, s->v1 );
            rnum = ccRandInt( 3 );
            s->v0[0] = s->v0[1] = s->v0[2] = rockScaleTbl[rnum];
            sceVu0CopyVector( op->scale, s->v0 );
            op->obj.Init( chunk[rnum], 0, 0 );
            ccSys->spadAdrs = (unsigned int)s;
        }
    }
    time++;
    if ( time < timeEnd )
    {
        return 0;
    }
    return 1;
}

/*
================
ccEffPart0580::Ctrl
================
*/
int ccEffPart0580::Ctrl()
{
    sceVu0AddVector( pos, pos, spd );
    sceVu0AddVector( spd, spd, acl );
    xscale += xscaleSpd;
    yscale += yscaleSpd;
    tr += trSpd;
    if ( tr < 0.01f )
    {
        return 1;
    }
    eff.transparency = tr;
    eff.scaleX = xscale;
    eff.scaleY = yscale;
    eff.Draw( pos, patNow );
    return 0;
}

/*
================
ccEffPart0580::Create
================
*/
void ccEffPart0580::Create( ccStrPartGrp *grp, ccEffChunk *chunk, ccCoord *coord, ccEffPartParam0580 *param )
{
    class S
    {
    public:
        sceVu0FMATRIX m0;
        sceVu0FVECTOR v0;
    };

    S *s;
    int num;
    int i;
    ccEffPart0580 *pt;
    float opa;

    if ( coord && param )
    {
        s = (S *)ccSpadAlloc( sizeof( S ) );
        num = param->birthNum + ccRandInt( param->birthNum2 );
        for ( i = 0; i < num; i++ )
        {
            pt = new ccEffPart0580;
            grp->root.Add( pt );
            coord->SetLWMatrix();
            ccVu0ZeroVector( s->v0 );
            sceVu0UnitMatrix( s->m0 );
            opa = PI * ( ccRandMax( param->offsetPosA ) - 180.0f ) / 180.0f;
            sceVu0RotMatrixZ( s->m0, s->m0, opa );
            s->v0[0] = ccRandMax( param->offsetPosR );
            sceVu0ApplyMatrix( s->v0, s->m0, s->v0 );
            sceVu0AddVector( s->v0, s->v0, coord->lwMatrix[3] );
            s->v0[2] += param->offsetPosZ + ccRandMax( param->offsetPosZ2 );
            pt->eff.Init( chunk, 1 );
            sceVu0CopyVector( pt->pos, s->v0 );
            sceVu0CopyVector( pt->spd, param->spd );
            sceVu0CopyVector( pt->acl, param->acl );
            pt->xscale = param->xscale;
            pt->yscale = param->yscale;
            pt->xscaleSpd = param->xscaleSpd;
            pt->yscaleSpd = param->yscaleSpd;
            pt->tr = param->tr;
            pt->trSpd = param->trSpd;
            pt->patNow = rand() % 4;
            pt->patNum = chunk->patNum;
            pt->eff.color = param->color;
        }
        ccSys->spadAdrs = (unsigned int)s;
    }
}

/*
================
Func_str0580
================
*/
static void Func_str0580( ccTscb *tscb )
{
    ccStream *ccs;
    ccStream *ccse;
    ccEffChunk *smeff;
    ccObjChunk *rockChunk[4];

    ccs = (ccStream *)tscb->GetParam( 0 );
    ccse = ccGetStreamCcs( "str0580e" );
    smeff = (ccEffChunk *)ccse->GetChunk( "EFF_x001" );
    {
        int i; // the chunks'
        ccChunkSearchResult res( 64 );

        ccse->GetChunkAdrs( "OBJ_se1_6ro*", &res );
        if ( res.num != 4 )
        {
            ccASSERT( 0 );
        }
        for ( i = 0; i < 4; i++ )
        {
            rockChunk[i] = (ccObjChunk *)res.tbl[i].adrs;
        }
    }
    ccs->defaultLayer->view->divZ = 2000.0f;
    ccEventObj *evobj = new ccEventObj( ccs, eventObjTbl_0580 );
    ccStrPartGrp *part = new ccStrPartGrp;
    ccStrEffectCtrl *ectrl = new ccStrEffectCtrl( ccs );
    ccRasterNoizeSDM_sc *rn = ectrl->rn;
    ccScFade_sc *fd = ectrl->fd;
    ccBufferSampling_sc *bs = ectrl->bs;
    ccBufferReverce_sc *br = ectrl->br;
    ccBufferShade_sc *sd = ectrl->sd; // the debug info records it; nothing reads it
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        switch ( ccs->frameNow )
        {
        case 1500:
        case 1575:
        case 1630:
        case 1664:
        case 1682:
        case 1694:
        case 1706:
        case 1718:
        case 1730:
        case 1741:
            bs->Reflex( 1.0f, 0x4c808080 );
            bs->oy = 0.16f;
            break;
        case 1565:
        case 1592:
        case 1640:
        case 1670:
        case 1685:
        case 1697:
        case 1709:
        case 1721:
        case 1733:
        case 1744:
            bs->StartFadeOut();
            break;
        }
        ccAnmNote *eventExNote;
        unsigned int eventExNoteParam;
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            if ( eventExNoteParam >= 500 && eventExNoteParam <= 610 )
            {
                if ( evobj->SetObj( eventExNoteParam ) )
                {
                    switch ( evobj->Tbl()->type )
                    {
                    case 0:
                        ccEffPart0580::Create(
                            part, smeff, evobj->Coord(),
                            (ccEffPartParam0580 *)evobj->Param() );
                        break;
                    case 1:
                        ccObjPartCreate0580::Create(
                            part, rockChunk, evobj->Coord(),
                            (ccObjPartParam0580 *)evobj->Param() );
                        break;
                    case 2:
                        ccEffPart0580::Create(
                            part, smeff, evobj->Coord(),
                            ( (ccPartParam0580 *)evobj->Param() )->param0 );
                        ccObjPartCreate0580::Create(
                            part, rockChunk, evobj->Coord(),
                            ( (ccPartParam0580 *)evobj->Param() )->param1 );
                        break;
                    }
                }
            }
            else
            {
                switch ( eventExNoteParam )
                {
                case 999:
                    fd->Fade( 30, 0xffffff, 0x80ffffff );
                    break;
                default:
                    switch ( eventExNoteParam % 10 )
                    {
                    case 1:
                        rn->Start();
                        break;
                    case 2:
                        rn->Stop();
                        break;
                    case 3:
                        br->Start();
                        break;
                    case 4:
                        br->Stop();
                        break;
                    case 5:
                        bs->Reflex( 1.0f, 0x4c808080 );
                        bs->oy = 0.16f;
                        break;
                    case 6:
                        bs->Stop();
                        break;
                    case 7:
                        fd->Fade( 1, 0xffffff, 0x80ffffff );
                        break;
                    case 8:
                        fd->Fade( 1, 0x80ffffff, 0xffffff );
                        break;
                    case 0:
                        break;
                    }
                    break;
                }
            }
        }
        ccLayer::active = ccs->defaultLayer;
        part->Ctrl();
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    eventExTscb2 = tscb;
    bs->Stop();
    ectrl->Exec();
    tscb->Breath( 1 );
    delete part;
    delete evobj;
    while ( tscb->param[1] != 2 )
    {
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    for ( int i = 0; i < 3; i++ )
    {
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str0581
================
*/
static void Func_str0581( ccTscb *tscb )
{
    static char *fogOffObj[4] = {
        "EXT_se1_6bac1", "EXT_se1_6clo1_1", "EXT_se1_6clo1_2", ""
    };
    ccStream *ccs;
    ccStream *ccse;
    ccEffChunk *smeff;
    ccEventObj *evobj;
    ccStrPartGrp *part;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccBufferShade_sc *sd;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;

    ccs = (ccStream *)tscb->GetParam( 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ccs->defaultLayer->view->divZ = 3000.0f;
    ccse = ccGetStreamCcs( "str0580e" );
    smeff = (ccEffChunk *)ccse->GetChunk( "EFF_x001" );
    ccs->drawEnv->SetFog( 30000.0f, 50000.0f, 0 );
    ccSetStreamFogSw( ccs, fogOffObj, 0 );
    evobj = new ccEventObj( ccs, eventObjTbl_0581 );
    part = new ccStrPartGrp;
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    sd = ectrl->sd;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        ccs->drawEnv->SetFog( str0581Fog[0], str0581Fog[1], 0 );
        switch ( ccs->frameNow )
        {
        case 1050:
            bs->Reflex( 1.005f, 0x58808080 );
            break;
        case 1155:
            bs->Stop();
            break;
        case 2:
            break;
        }
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            if ( eventExNoteParam >= 600 && eventExNoteParam <= 610 )
            {
                if ( evobj->SetObj( eventExNoteParam ) )
                {
                    switch ( evobj->Tbl()->type )
                    {
                    case 0:
                        ccEffPart0580::Create(
                            part, smeff, evobj->Coord(),
                            (ccEffPartParam0580 *)evobj->Param() );
                        break;
                    }
                }
            }
            else
            {
                switch ( eventExNoteParam )
                {
                case 699:
                    ccTransferStrNote( eventExNote, 17, strEffLayer );
                    break;
                case 900:
                    fd->Fade( 45, 0x80ffffff, 0xffffff );
                    break;
                case 901:
                case 902:
                case 903:
                case 904:
                    fd->Fade( 5, 0x80ffffff, 0xffffff );
                    break;
                case 899:
                    fd->Fade( 30, 0, 0x80000000 );
                    break;
                case 55:
                    sd->Start();
                    bs->Reflex( 1.01f, 0x50808080 );
                    bs->z = 1000.0f;
                    break;
                case 56:
                    sd->Stop();
                    bs->Stop();
                    break;
                case 65:
                    bs->Reflex( 1.005f, 0x40808080 );
                    bs->SetFadeOut( 15 );
                    break;
                default:
                    switch ( eventExNoteParam % 10 )
                    {
                    case 1:
                        rn->Start();
                        break;
                    case 2:
                        rn->Stop();
                        break;
                    case 3:
                        br->Start();
                        break;
                    case 4:
                        br->Stop();
                        break;
                    case 5:
                        bs->Reflex( 1.02f, 0x40808080 );
                        break;
                    case 6:
                        bs->StartFadeOut();
                        break;
                    case 7:
                        fd->Fade( 1, 0xffffff, 0x80ffffff );
                        break;
                    case 8:
                        fd->Fade( 1, 0x80ffffff, 0xffffff );
                        break;
                    case 0:
                        break;
                    }
                    break;
                }
            }
        }
        ccLayer::active = ccs->defaultLayer;
        part->Ctrl();
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    tscb->Breath( 1 );
    delete part;
    delete evobj;
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str0090
================
*/
static void Func_str0090( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;

    ccs = (ccStream *)tscb->GetParam( 0 );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records rn, fd and br; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    ccs->drawEnv->SetFog( 200.0f, 7000.0f, 0x141e00 );
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 5:
            case 15:
                bs->Reflex( 1.001f, 0x6c808080 );
                break;
            case 6:
            case 16:
                bs->StartFadeOut();
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str0301
================
*/
static void Func_str0301( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccScFade_sc *fd;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    fd = ectrl->fd;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 601:
                ccHitMarkStrNote( eventExNote, hitRot0301[0], strEffLayer );
                break;
            case 899:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0, 0x80000000 );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str0350
================
*/
static void Func_str0350( ccTscb *tscb )
{
    static char *fogOffObj[2] = { "OBJ_sfp7bac2", "" };
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccScFade_sc *fd;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    fd = ectrl->fd;
    ccs->drawEnv->SetFog( 1000.0f, 7500.0f, 0.0f, 85.0f, 0x144870 );
    ccSetStreamFogSw( ccs, fogOffObj, 0 );
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 899:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0, 0x80000000 );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str0305
================
*/
static void Func_str0305( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records rn and br; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 5:
                bs->Reflex( 1.001f, 0x40808080 );
                bs->SetFadeOut( 20 );
                break;
            case 6:
                bs->StartFadeOut();
                break;
            case 500:
                ccTransferStrNote( eventExNote, 0, strEffLayer );
                break;
            case 899:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0, 0x80000000 );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str0110
================
*/
static void Func_str0110( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;

    ccs = (ccStream *)tscb->GetParam( 0 );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    ccs->drawEnv->SetFog( 200.0f, 7000.0f, 0x141e00 );
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 5:
                bs->Reflex( 1.015f, 0x40808080 );
                bs->SetExecTime( 10 );
                bs->SetFadeOut( 15 );
                break;
            case 15:
                bs->Reflex( 1.04f, 0x66808080 );
                bs->SetExecTime( 44 );
                bs->SetFadeOut( 32 );
                break;
            case 16:
                bs->StartFadeOut();
                break;
            case 25:
                bs->Reflex( 1.02f, 0x40808080 );
                break;
            default:
                switch ( eventExNoteParam % 10 )
                {
                case 1:
                    rn->Start();
                    break;
                case 2:
                    rn->Stop();
                    break;
                case 3:
                    ccs->drawEnv->SetFog( 0.0f, 0.0f, 0.0f, 0.0f, 0 );
                    br->Start();
                    break;
                case 4:
                    br->Stop();
                    break;
                case 6:
                    bs->StartFadeOut();
                    break;
                }
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str0120
================
*/
static void Func_str0120( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    int hitRotCntA;
    int hitRotCntB;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;

    ccs = (ccStream *)tscb->GetParam( 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    hitRotCntA = 0;
    hitRotCntB = 0;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 999:
                fd->Fade( 9, 0xffffff, 0x80ffffff );
                break;
            case 899:
                fd->Fade( 1, 0x80000000, 0x80000000 );
                break;
            case 800:
                fd->Fade( 10, 0x80ffffff, 0xffffff );
                break;
            case 601:
            case 602:
            case 603:
                ccHitMarkStrNote( eventExNote, hitRot0120a[hitRotCntA++],
                                  strEffLayer );
                break;
            case 610:
            case 611:
            case 612:
            case 613:
            case 614:
                ccHitMarkStrNote( eventExNote, hitRot0120a[hitRotCntB++],
                                  strEffLayer );
                bs->Reflex( 1.02f, 0x60808080 );
                bs->SetExecTime( 2 );
                bs->SetFadeOut( 10 );
                break;
            case 5:
                bs->Reflex( 1.04f, 0x66808080 );
                bs->SetExecTime( 24 );
                bs->SetFadeOut( 32 );
                break;
            case 12:
                ccs->defaultLayer->view->divZ = 500.0f;
                rn->Stop();
                break;
            default:
                switch ( eventExNoteParam % 10 )
                {
                case 1:
                    rn->Start();
                    break;
                case 2:
                    rn->Stop();
                    break;
                case 3:
                    br->Start();
                    break;
                case 4:
                    br->Stop();
                    break;
                case 5:
                    bs->Reflex( 1.03f, 0x30808080 );
                    break;
                case 6:
                    bs->Stop();
                    break;
                }
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str0130
================
*/
static void Func_str0130( ccTscb *tscb )
{
    ccStream *ccs;
    ccView *view;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    view = ccs->defaultLayer->view;
    view->SetFrame( 0.0f, 48.0f, 512.0f, 288.0f, 256.0f, 192.0f, 0.75f, 0.75f );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records rn and br; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 899:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0, 0x80000000 );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str0610
================
*/
static void Func_str0610( ccTscb *tscb )
{
    static char *fogObj0610[2] = { "OBJ_sfp7bac2", "" };
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ccs->drawEnv->SetFog( 1000.0f, 7500.0f, 0.0f, 85.0f, 0x144870 );
    ccSetStreamFogSw( ccs, fogObj0610, 0 );
    ectrl = new ccStrEffectCtrl( ccs );
    fd = ectrl->fd;
    bs = ectrl->bs;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 500:
                ccTransferStrNote( eventExNote, 0, strEffLayer );
                break;
            case 510:
                ccTransferStrNote( eventExNote, 17, strEffLayer );
                break;
            case 5:
                bs->Reflex( 1.01f, 0x40808080 );
                bs->SetFadeOut( 10 );
                break;
            case 6:
                bs->StartFadeOut();
                break;
            case 899:
                fd->Fade( 30, 0, 0x80000000 );
                break;
            case 800:
                fd->Fade( 20, 0x80000000, 0 );
                break;
            case 889:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0, 0x80000000 );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

#if GAME >= 2
/*
================
Func_str0710
================
*/
static void Func_str0710( ccTscb *tscb )
{
    ccStream *ccs;
    ccStream *ccse;
    ccEffChunk *smeff;
    ccEventObj *evobj;
    ccStrPartGrp *part;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccBufferShade_sc *sd;
    ccStrMsg *msg1;
    ccStrMsg *msg2;
    ccLayer *msgLayer;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;

    ccs = (ccStream *)tscb->GetParam( 0 );
    ccs->defaultLayer->view->divZ = 3000.0f;
    ccse = ccGetStreamCcs( "str0710e" );
    smeff = (ccEffChunk *)ccse->GetChunk( "EFF_x001" );
    evobj = new ccEventObj( ccs, eventObjTbl_0710 );
    part = new ccStrPartGrp;
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    sd = ectrl->sd;
    msg1 = new ccStrMsg;
    msg2 = new ccStrMsg;
    msgLayer = new ccLayer( 1000, sysLayer.view );
    msg1->SetLayer( msgLayer );
    msg1->SetAlpha( 0.0f );
    msg1->SetColor( 2 );
    msg2->SetLayer( msgLayer );
    msg2->SetAlpha( 0.0f );
    msg2->SetColor( 2 );
    fd->Fade( 1, 0x80000000, 0x80000000 );
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        switch ( ccs->frameNow )
        {
        case 1050:
            bs->Reflex( 1.005f, 0x58808080 );
            break;
        case 1155:
            bs->Stop();
        case 465:
            sd->Stop();
            break;
        }
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            if ( eventExNoteParam >= 602 && eventExNoteParam <= 610 )
            {
                if ( evobj->SetObj( eventExNoteParam ) )
                {
                    switch ( evobj->Tbl()->type )
                    {
                    case 0:
                        ccEffPart0580::Create(
                            part, smeff, evobj->Coord(),
                            (ccEffPartParam0580 *)evobj->Param() );
                        break;
                    }
                }
            }
            else
            {
                switch ( eventExNoteParam )
                {
                case 55:
                    sd->Start( 64, 250.0f, 1.0f, 7, 2 );
                    bs->Reflex( 1.01f, 0x50808080 );
                    bs->z = 1000.0f;
                    break;
                case 56:
                    sd->Stop();
                    bs->Stop();
                    break;
                case 65:
                    bs->Reflex( 1.005f, 0x40808080 );
                    bs->SetFadeOut( 15 );
                    break;
                case 800:
                    fd->Fade( 30, 0x80000000, 0 );
                    break;
                case 999:
                    fd->Fade( 1, 0x80000000, 0x80000000 );
                    break;
                case 900:
                    fd->Fade( 16, 0x80ffffff, 0xffffff );
                    break;
                case 901:
                case 902:
                case 903:
                case 904:
                    fd->Fade( 10, 0x80ffffff, 0xffffff );
                    break;
                case 600:
                    fd->Fade( 20, 0, 0x40000000 );
                    break;
                case 601:
                    fd->Fade( 20, 0x40000000, 0x80000000 );
                    break;
                case 700:
                    msg1->SetMes( saveData->parodyFlag == 0 ? str0710mes00
                                                        : str0710mes00p );
                    msg1->SetPosX( 256 );
                    msg1->SetPosY( 175 );
                    msg1->FadeIn();
                    break;
                case 709:
                    msg1->FadeOut();
                    break;
                case 710:
                    msg2->SetMes( saveData->parodyFlag == 0 ? str0710mes01
                                                        : str0710mes01p );
                    msg2->SetPosX( 256 );
                    msg2->SetPosY( 175 );
                    msg2->FadeIn();
                    break;
                case 719:
                    msg2->FadeOut();
                    break;
                default:
                    switch ( eventExNoteParam % 10 )
                    {
                    case 1:
                        rn->Start();
                        break;
                    case 2:
                        rn->Stop();
                        break;
                    case 3:
                        br->Start();
                        break;
                    case 4:
                        br->Stop();
                        break;
                    case 5:
                        bs->Reflex( 1.02f, 0x40808080 );
                        break;
                    case 6:
                        bs->StartFadeOut();
                        break;
                    case 7:
                        fd->Fade( 1, 0xffffff, 0x80ffffff );
                        break;
                    case 8:
                        fd->Fade( 1, 0x80ffffff, 0xffffff );
                        break;
                    case 0:
                        break;
                    }
                    break;
                }
            }
        }
        ccLayer::active = ccs->defaultLayer;
        part->Ctrl();
        msg1->Ctrl();
        msg1->Disp();
        msg2->Ctrl();
        msg2->Disp();
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    tscb->Breath( 1 );
    delete msg1;
    delete msg2;
    delete msgLayer;
    delete part;
    delete evobj;
    delete ectrl;
    ccDeleteThread( tscb );
}
/*
================
Func_str0770
================
*/
static void Func_str0770( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccBufferShade_sc *sd;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records rn, bs and br; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    sd = ectrl->sd;
    ccs->drawEnv->SetFog( 0.0f, 4000.0f, 0.0f, 50.0f, 0x8c5000 );
    sd->Start( 64, 310.0f, 2.0f, 8, 2 );
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 899:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0, 0x80000000 );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str0780
================
*/
static void Func_str0780( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccBufferShade_sc *sd;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records rn, bs and br; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    sd = ectrl->sd;
    ccs->drawEnv->SetFog( 0.0f, 4000.0f, 0.0f, 50.0f, 0x8c5000 );
    sd->Start( 64, 1000.0f, 3.0f, 8, 2 );
    while ( !tscb->param[1] )
    {
        switch ( ccs->frameNow )
        {
        case 287:
        case 2540:
            sd->Start( 64, 310.0f, 2.0f, 8, 2 );
            break;
        case 2469:
            sd->Start( 64, 800.0f, 2.0f, 8, 2 );
            break;
        }
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 899:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0, 0x80000000 );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str0820
================
*/
static void Func_str0820( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccBufferShade_sc *sd;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records rn, br and sd; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    sd = ectrl->sd;
    fd->Fade( 1, 0x80ffffff, 0x80ffffff );
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 500:
                ccTransferStrNote( eventExNote, 0, strEffLayer );
                break;
            case 510:
                ccTransferStrNote( eventExNote, 15, strEffLayer );
                break;
            case 900:
                fd->Fade( 20, 0x80ffffff, 0xffffff );
                break;
            case 999:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0xffffff, 0x80ffffff );
                break;
            case 5:
                fd->Fade( 10, 0x80c0c0c0, 0xc0c0c0 );
                bs->Reflex( 1.01f, 0x34808080 );
                break;
            case 15:
            case 25:
                bs->Reflex( 1.01f, 0x50808080 );
                bs->SetFadeOut( 20 );
                break;
            case 6:
            case 16:
            case 26:
                bs->StartFadeOut();
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str0821
================
*/
static void Func_str0821( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records rn, bs and br; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    fd->Fade( 1, 0x80ffffff, 0x80ffffff );
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( ccs->frameNow )
            {
            case 2:
                fd->Fade( 20, 0x80ffffff, 0xffffff );
                break;
            }
            switch ( eventExNoteParam )
            {
            case 501:
                ccTransferStrNote( eventExNote, 17, strEffLayer );
                break;
            case 502:
                ccTransferStrNote( eventExNote, 15, strEffLayer );
                break;
            case 900:
                fd->Fade( 20, 0x80ffffff, 0xffffff );
                break;
            case 899:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0, 0x80000000 );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str0880
================
*/
static void Func_str0880( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    int hitRotCnt;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;

    ccs = (ccStream *)tscb->GetParam( 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd; // the debug info records it; nothing reads it
    bs = ectrl->bs;
    br = ectrl->br;
    ccs->drawEnv->SetFog( 0.0f, 4000.0f, 0.0f, 60.0f, 0x78145a );
    hitRotCnt = 0;
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 601:
            case 602:
            case 603:
            case 604:
                ccHitMarkStrNote( eventExNote, hitRot0880[hitRotCnt++], strEffLayer );
                break;
            default:
                switch ( eventExNoteParam % 10 )
                {
                case 1:
                    rn->Start();
                    break;
                case 2:
                    rn->Stop();
                    break;
                case 3:
                    br->Start();
                    break;
                case 4:
                    br->Stop();
                    break;
                case 5:
                    bs->Reflex( 1.015f, 0x50808080 );
                    break;
                case 6:
                    bs->Stop();
                    break;
                }
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str0932
================
*/
static void Func_str0932( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br; // the debug info records it; nothing reads it
    ccs->drawEnv->SetFog( 200.0f, 4000.0f, 0.0f, 60.0f, 0x19140a );
    while ( !tscb->param[1] )
    {
        switch ( ccs->frameNow )
        {
        case 1700:
            ccs->drawEnv->SetFog( 0.0f, 0.0f, 0.0f, 0.0f, 0 );
            break;
        }
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 899:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0, 0x80000000 );
                break;
            default:
                switch ( eventExNoteParam % 10 )
                {
                case 1:
                    rn->Start();
                    break;
                case 2:
                    rn->Stop();
                    break;
                case 5:
                    bs->Reflex( 1.02f, 0x48808080 );
                    break;
                case 6:
                    bs->Stop();
                    break;
                }
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str1040
================
*/
static void Func_str1040( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccBufferShade_sc *sd;
    ccStrMsgEasy *mes;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    sd = ectrl->sd;
    mes = new ccStrMsgEasy;
    while ( !tscb->param[1] )
    {
        switch ( ccs->frameNow )
        {
        case 621:
        case 1586:
        case 2106:
        case 2961:
        case 3411:
        case 4416:
            sd->Stop();
            break;
        case 340:
            sd->Start( 0, 310.0f, 2.0f, 8, 2 );
            sd->SetAlphaFade( 96, 20 );
            break;
        case 1331:
            sd->Start( 64, 1000.0f, 1.6f, 8, 2 );
            break;
        case 1676:
            sd->Start( 80, 150.0f, 2.0f, 8, 2 );
            break;
        case 1752:
            sd->Start( 64, 1000.0f, 1.6f, 8, 2 );
            break;
        case 2400:
            sd->Start( 80, 335.0f, 2.0f, 8, 2 );
            break;
        case 2566:
            sd->Start( 80, 750.0f, 2.0f, 8, 2 );
            break;
        case 3170:
            sd->Start( 64, 1500.0f, 2.0f, 8, 2 );
            break;
        case 4146:
            sd->Start( 80, 1500.0f, 1.0f, 8, 2 );
            break;
        case 4306:
        case 4725:
            sd->Start( 80, 1500.0f, 1.0f, 8, 2 );
            break;
        }
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 700:
                mes->SetMes( saveData->parodyFlag == 0 ? &strMsg1040[0]
                                                       : &strMsg1040p[0] );
                break;
            case 710:
                mes->SetMes( saveData->parodyFlag == 0 ? &strMsg1040[1]
                                                       : &strMsg1040p[1] );
                break;
            case 720:
                mes->SetMes( saveData->parodyFlag == 0 ? &strMsg1040[2]
                                                       : &strMsg1040p[2] );
                break;
            case 730:
                mes->SetMes( saveData->parodyFlag == 0 ? &strMsg1040[3]
                                                       : &strMsg1040p[3] );
                break;
            case 709:
            case 719:
            case 729:
            case 739:
                mes->FadeOut();
                break;
            case 809:
                fd->Fade( 20, 0, 0x80000000 );
                break;
            case 800:
                fd->Fade( 20, 0x80000000, 0 );
                break;
            case 819:
                fd->Fade( 20, 0, 0x40000000 );
                break;
            case 801:
                fd->Fade( 20, 0x40000000, 0 );
                break;
            case 829:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0, 0x80000000 );
                break;
            }
        }
        ectrl->Exec();
        mes->Ctrl();
        mes->Disp();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete mes;
    delete ectrl;
    ccDeleteThread( tscb );
}
/*
================
Func_str1041
================
*/
static void Func_str1041( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    fd->Fade( 1, 0x80000000, 0x80000000 );
    while ( !tscb->param[1] )
    {
        switch ( ccs->frameNow )
        {
        case 2:
            fd->Fade( 30, 0x80000000, 0 );
            break;
        }
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 800:
                break;
            case 899:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0, 0x80000000 );
                break;
            default:
                switch ( eventExNoteParam % 10 )
                {
                case 1:
                    rn->Start();
                    bs->Reflex( 1.02f, 0x40808080 );
                    break;
                case 2:
                    rn->Stop();
                    break;
                case 3:
                    br->Start();
                    break;
                case 4:
                    br->Stop();
                    break;
                case 5:
                    bs->Reflex( 1.015f, 0x48808080 );
                    break;
                case 6:
                    bs->Stop();
                    break;
                }
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str1050
================
*/
static void Func_str1050( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream *)tscb->GetParam( 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 7:
                ccTransferStrNote( eventExNote, 6, strEffLayer );
                break;
            case 9:
                ccTransferStrNote( eventExNote, 17, strEffLayer );
                break;
            case 899:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0, 0x80000000 );
                break;
            default:
                switch ( eventExNoteParam % 10 )
                {
                case 1:
                    rn->Start();
                    break;
                case 2:
                    rn->Stop();
                    break;
                case 3:
                    br->Start();
                    break;
                case 4:
                    br->Stop();
                    break;
                case 5:
                    bs->Reflex( 1.01f, 0x48808080 );
                    break;
                case 6:
                    bs->Stop();
                    break;
                }
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
ccObjPart1070::Ctrl
================
*/
int ccObjPart1070::Ctrl()
{
    float v0[4];

    ccRotate( rpos, rspd );
    v0[0] = sinf( rpos ) * rr;
    v0[1] = cosf( rpos ) * rr;
    v0[2] = v0[3] = 0.0f;
    sceVu0AddVector( pos, pos, spd );
    ccRotate( rot[1], rotspd[1] );
    ccRotate( rot[2], rotspd[2] );
    sceVu0AddVector( v0, v0, pos );
    obj.SetMatrix_PosRotXYZScale( v0, rot, scale );
    if ( pos[2] > 200.0f && !obj.CheckBoundingBox() )
    {
        return 1;
    }
    obj.Draw( 1.0f );
    return 0;
}

/*
================
ccObjPartCreate1070::Ctrl
================
*/
int ccObjPartCreate1070::Ctrl()
{
    class S
    {
    public:
        sceVu0FMATRIX m0;
        sceVu0FVECTOR v0;
        sceVu0FVECTOR v1;
        sceVu0FVECTOR v2;
    };

    int i;
    int num;
    S *s;
    ccObjPart1070 *op;
    float opa;
    int rnum;

    if ( param )
    {
        num = GetBirthNum();
        for ( i = 0; i < num; i++ )
        {
            s = (S *)ccSpadAlloc( sizeof( S ) );
            op = new ccObjPart1070;
            grp->root.Add( op );
            op->rr = param->rr0 + ccRandMax( param->rr1 );
            opa = param->roll0 + ccRandMax( param->roll1 ) - 180.0f;
            if ( opa > 180.0f )
            {
                opa -= 360.0f;
            }
            opa *= PI / 180.0f;
            op->rpos = opa;
            op->rspd = PI * ( param->rspd0 + ccRandMax( param->rspd1 ) ) / 180.0f;
            ccVu0ClearVector( s->v0 );
            s->v0[2] = param->zpos0 + ccRandMax( param->zpos1 );
            sceVu0CopyVector( op->pos, s->v0 );
            ccVu0ZeroVector( s->v0 );
            s->v0[2] = param->zspd0 + ccRandMax( param->zspd1 );
            sceVu0CopyVector( op->spd, s->v0 );
            ccVu0ZeroVector( s->v0 );
            ccVu0ZeroVector( s->v1 );
            s->v0[0] = PI * ( -180.0f + ccRandMax( 360.0f ) ) / 180.0f;
            s->v0[1] = PI * ( -180.0f + ccRandMax( 360.0f ) ) / 180.0f;
            s->v1[0] = PI * ( param->yrot + ccRandMax( param->yrot2 ) ) / 180.0f;
            s->v1[1] = PI * ( param->zrot + ccRandMax( param->zrot2 ) ) / 180.0f;
            sceVu0CopyVector( op->rot, s->v0 );
            sceVu0CopyVector( op->rotspd, s->v1 );
            rnum = ccRandInt( 10 );
            s->v0[0] = s->v0[1] = s->v0[2] = part1070Tbl[rnum].scale;
            sceVu0CopyVector( op->scale, s->v0 );
            op->obj.Init( chunk[part1070Tbl[rnum].num], 0, 0 );
            ccSys->spadAdrs = (unsigned int)s;
        }
    }
    time++;
    if ( time < timeEnd )
    {
        return 0;
    }
    return 1;
}

/*
================
Func_str1070
================
*/
static void Func_str1070( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccBufferShade_sc *sd;
    ccStream *ccse;
    ccObjChunk *objChunk[6];

    ccs = (ccStream *)tscb->GetParam( 0 );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    sd = ectrl->sd;
    ccse = ccGetStreamCcs( "str1070e" );
    char *objChunkName[6] = {
        "OBJ_xpart00", "OBJ_xpart01", "OBJ_xpart02",
        "OBJ_xpart03", "OBJ_xpart04", "OBJ_xpart05"
    };
    int i;
    for ( i = 0; i < 6; i++ )
    {
        objChunk[i] = (ccObjChunk *)ccse->GetChunkAdrsF( objChunkName[i], 0 );
    }
    ccStrPartGrp *part = new ccStrPartGrp;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        switch ( ccs->frameNow )
        {
        case 260:
            part->Clear();
            ccObjPartCreate1070::Create( part, objChunk, 0, &param1070_1s );
            ccObjPartCreate1070::Create( part, objChunk, 0, &param1070_1 );
            break;
        case 261:
            sd->Start( 64, 500.0f, 2.0f, 7, 2 );
            break;
        case 411:
            part->Clear();
            ccObjPartCreate1070::Create( part, objChunk, 0, &param1070_2s );
            ccObjPartCreate1070::Create( part, objChunk, 0, &param1070_2 );
            break;
        case 505:
            sd->Start( 80, 3100.0f, 1.0f, 7, 1 );
            part->Clear();
            ccObjPartCreate1070::Create( part, objChunk, 0, &param1070_4s );
            ccObjPartCreate1070::Create( part, objChunk, 0, &param1070_4 );
            break;
        case 636:
            sd->Start( 64, 2500.0f, 2.0f, 8, 2 );
            part->Clear();
            ccObjPartCreate1070::Create( part, objChunk, 0, &param1070_4s );
            ccObjPartCreate1070::Create( part, objChunk, 0, &param1070_4 );
            break;
        case 781:
            sd->Start( 80, 8500.0f, 1.3f, 8, 2 );
            part->Clear();
            ccObjPartCreate1070::Create( part, objChunk, 0, &param1070_5 );
            break;
        case 932:
            sd->Stop();
            break;
        }
        ccAnmNote *eventExNote;
        unsigned int eventExNoteParam;
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            unsigned int tim;
            switch ( eventExNoteParam )
            {
            case 1:
                rn->Start();
                break;
            case 2:
                rn->Stop();
                break;
            case 3:
                br->Start();
                break;
            case 4:
                br->Stop();
                break;
            case 5:
            case 15:
            case 25:
                bs->Reflex( 1.01f, 0x40808080 );
                bs->SetFadeOut( 10 );
                break;
            case 6:
            case 16:
            case 26:
                bs->StartFadeOut();
                break;
            case 899:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0, 0x80000000 );
                break;
            }
        }
        ccLayer::active = ccs->defaultLayer;
        part->Ctrl();
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete part;
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str1090
================
*/
static void Func_str1090( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;

    ccs = (ccStream *)tscb->GetParam( 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records rn and br; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 500:
                ccTransferStrNote( eventExNote, 0, strEffLayer );
                break;
            case 501:
                ccTransferStrNote( eventExNote, 15, strEffLayer );
                break;
            case 900:
            case 910:
            case 920:
            case 930:
            case 940:
            case 950:
                fd->Fade( 6, 0x80ffffff, 0xffffff );
                break;
            case 809:
            case 819:
            case 829:
            case 839:
            case 849:
            case 859:
                fd->Fade( 40, 0, 0x60000000 );
                break;
            case 869:
                fd->Fade( 1, 0, 0x80000000 );
                break;
            default:
                switch ( eventExNoteParam % 10 )
                {
                case 5:
                    bs->Reflex( 1.01f, 0x30808080 );
                    break;
                case 6:
                    bs->Stop();
                    break;
                }
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str9204
================
*/
static void Func_str9204( ccTscb *tscb )
{
    ccStream *ccs;
    ccView *view;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;

    ccs = (ccStream *)tscb->GetParam( 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    view = ccs->defaultLayer->view;
    view->SetFrame( 0.0f, 30.0f, 512.0f, 324.0f, 256.0f, 162.0f, 1.0f, 0.84375f );
    ccs->drawEnv->SetFog( 1500.0f, 12000.0f, 0.0f, 70.0f, 0x1e1e1e );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd; // the debug info records it; nothing reads it
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 1:
                rn->Start();
                break;
            case 2:
                rn->Stop();
                break;
            case 3:
                br->Start();
                break;
            case 4:
                br->Stop();
                break;
            case 5:
                bs->Reflex( 1.01f, 0x58808080 );
                bs->SetFadeOut( 60 );
                break;
            case 6:
                bs->StartFadeOut();
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str3000
================
*/
static void Func_str3000( ccTscb *tscb )
{
    static float hitRot3000[2][4] = {
        { 0.0f, 30.0f, 180.0f, 0.0f }, { 0.0f, 30.0f, 0.0f, 0.0f }
    };
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    int hitRotCnt;
    int bsf;
    float bslp;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;
    int c;

    ccs = (ccStream *)tscb->GetParam( 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records rn and br; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    hitRotCnt = 0;
    bsf = 0;
    bslp = 0.0f;
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 600:
            case 601:
                ccHitMarkStrNote( eventExNote, hitRot3000[hitRotCnt++], strEffLayer );
                break;
            case 809:
                tim = ccs->GetFrameEnd() - ccs->GetFrameNow();
                fd->Fade( tim, 0, 0x80000000 );
                break;
            case 5:
                bsf = 1;
                break;
            case 6:
                bsf = 0;
                bs->SetFadeOut( 60 );
                bs->StartFadeOut();
                break;
            }
        }
        if ( bsf )
        {
            ccRotate( bslp, PI * 4.0f / 180.0f );
            c = (int)( 16.0f * sinf( bslp ) ) + 96;
            bs->Reflex( 1.005f, ( c << 24 ) + 0x808080 );
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str9902
================
*/
static void Func_str9902( ccTscb *tscb )
{
    ccStream *ccs;
    ccView *view;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    int kyviaNum;

    ccs = (ccStream *)tscb->GetParam( 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    view = ccs->defaultLayer->view;
    view->SetFrame( 0.0f, 30.0f, 512.0f, 324.0f, 256.0f, 162.0f, 1.0f, 0.84375f );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records rn, fd and br; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    kyviaNum = ccs->ccsName[5] - '0';
    ectrl->bsn = new BossSkillName( kyviaNum + 1 );
    while ( !tscb->param[1] )
    {
        switch ( ccs->frameNow )
        {
        case 13:
            bs->Reflex( 1.001f, 0x60808080 );
            break;
        case 23:
            bs->SetFadeOut( 40 );
            bs->StartFadeOut();
            break;
        case 45:
            bs->Stop();
            break;
        case 194:
            bs->Reflex( 1.001f, 0x58808080 );
            bs->SetFadeOut( 40 );
            bs->StartFadeOut();
            break;
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    delete ectrl;
    ccDeleteThread( tscb );
}

/*
================
Func_str9903
================
*/
static void Func_str9903( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;

    ccs = (ccStream *)tscb->GetParam( 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records rn, fd and br; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] )
    {
        switch ( ccs->frameNow )
        {
        case 1:
            bs->Reflex( 1.001f, 0x60808080 );
            break;
        case 127:
        case 341:
        case 498:
            bs->Reflex( 1.002f, 0x58808080 );
            break;
        case 187:
        case 521:
            bs->Reflex( 1.001f, 0x58808080 );
            break;
        case 397:
        case 609:
            bs->Stop();
            break;
        case 670:
            bs->Reflex( 1.01f, 0x70808080 );
            bs->SetFadeOut( 40 );
            bs->StartFadeOut();
            break;
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}
#endif

/*
================
ccInitStreamDemoThread
================
*/
void ccInitStreamDemoThread()
{
    eventExTscb = 0;
}

/*
================
ccEndStreamDemoThread
================
*/
void ccEndStreamDemoThread()
{
    if ( eventExTscb )
    {
        eventExTscb->param[1] = 1;
        eventExTscb = 0;
    }
}

/*
================
ccSetStreamDemoThread
================
*/
void ccSetStreamDemoThread( ccStream *ccs )
{
    char ccsName[16];
    int sl;
    demoFuncTbl *funcTbl;

    ccs->defaultLayer->view->divZ = 1000.0f;
    strEffectStopFlag = 0;
    if ( eventExTscb )
    {
        eventExTscb->param[1] = 1;
        eventExTscb = 0;
    }
    if ( eventExTscb2 )
    {
        eventExTscb2->param[1] = 2;
        eventExTscb2 = 0;
    }
    eventExNum = 0;
    eventMsg = -2;
    vecWorkCnt = 0;
    strcpy( ccsName, ccs->ccsName );
    sl = strlen( ccsName ) - 1;
    if ( ccsName[sl] == 'p' )
    {
        ccsName[sl] = '\0';
    }
    if ( ccsName[3] == '7' && ccsName[4] >= '0' && ccsName[4] < '5' )
    {
        ccsName[5] = '1';
        ccsName[5] = '0';
        ccsName[6] = '0';
    }
    else if ( ccsName[3] == '8' )
    {
        if ( ccsName[4] == '8' )
        {
            ccsName[4] = '8';
            ccsName[5] = '0';
            ccsName[6] = '0';
        }
        else if ( ccsName[4] >= '1' && ccsName[4] < '4' )
        {
            ccsName[4] = '0';
            ccsName[5] = '0';
            ccsName[6] = '0';
        }
    }
    ccs->funcNoteProcess = ccSetStreamDemoNote;
    funcTbl = StreamDemoFuncTbl;
    while ( 1 )
    {
        if ( !funcTbl->ccsName[0] )
        {
            return;
        }
        if ( !strcmp( funcTbl->ccsName, ccsName ) )
        {
            break;
        }
        funcTbl++;
    }
    if ( funcTbl->func )
    {
        eventExTscb = ccStartThread( funcTbl->func, 96, 2048 );
        eventExTscb->SetName( funcTbl->ccsName );
        eventExTscb->SetParam( 0, (int)ccs );
        eventExTscb->SetParam( 1, 0 );
    }
}

