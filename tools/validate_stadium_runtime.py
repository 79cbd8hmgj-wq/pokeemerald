#!/usr/bin/env python3
"""Small host regressions for Stadium dispatch, party parity and field UI."""
from pathlib import Path
import json
import struct
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def read(path):
    return (ROOT / path).read_text()


def function(source, signature):
    start = source.index(signature + "\n{")
    end = source.index("\n}", start) + 2
    return source[start:end]


def compile_run(code):
    with tempfile.TemporaryDirectory() as folder:
        src = Path(folder) / "test.c"
        exe = Path(folder) / "test"
        src.write_text(code)
        subprocess.run(["gcc", "-std=gnu89", "-Wall", "-Werror", str(src), "-o", str(exe)], check=True)
        subprocess.run([str(exe)], check=True)


def test_party_restore():
    restore = function(read("src/battle_setup.c"), "void RestoreStadiumMatchParity(void)")
    compile_run(r'''
#include <assert.h>
#include <string.h>
typedef unsigned char u8;
#define PARTY_SIZE 6
#define MON_DATA_SPECIES_OR_EGG 1
#define SPECIES_NONE 0
#define B_OUTCOME_WON 1
#define FALSE 0
struct Pokemon { int species, hp; };
struct Pokemon gPlayerParty[6], sStadiumSavedPlayerParty[6];
u8 sStadiumSavedPartyCount, sStadiumPartyTrimmed, gPlayerPartyCount;
u8 gLeveledUpInBattle, gBattleOutcome, gTrainerBattleOpponent_A;
u8 sStadiumSavedSlotMap[6];
int heals;
int GetMonData(struct Pokemon *mon, int field) { return mon->species; }
int IsStadiumGymLeaderOrRivalTrainer(int trainer) { return trainer == 1; }
void HealPlayerParty(void) { int i; heals++; for (i=0;i<gPlayerPartyCount;i++) gPlayerParty[i].hp=100; }
''' + restore + r'''
int main(void) {
    int i;
    for (i=0;i<6;i++) { sStadiumSavedPlayerParty[i].species=i+1; sStadiumSavedPlayerParty[i].hp=20; sStadiumSavedSlotMap[i]=6; }
    sStadiumSavedPartyCount=6; sStadiumPartyTrimmed=1;
    sStadiumSavedSlotMap[0]=1; sStadiumSavedSlotMap[1]=4;
    gPlayerParty[0].species=12; gPlayerParty[1].species=15;
    gPlayerParty[0].hp=1; gPlayerParty[1].hp=2; gPlayerPartyCount=2;
    gLeveledUpInBattle=3; gBattleOutcome=B_OUTCOME_WON; gTrainerBattleOpponent_A=1;
    RestoreStadiumMatchParity();
    assert(gPlayerPartyCount==6 && !sStadiumPartyTrimmed);
    assert(gPlayerParty[0].species==1 && gPlayerParty[1].species==12 && gPlayerParty[4].species==15 && gPlayerParty[5].species==6);
    assert(gLeveledUpInBattle==((1<<1)|(1<<4)));
    for (i=0;i<6;i++) assert(gPlayerParty[i].hp==100);
    RestoreStadiumMatchParity(); assert(heals==1);
    sStadiumPartyTrimmed=1; gBattleOutcome=2; RestoreStadiumMatchParity(); assert(heals==1);
    return 0;
}
''')
    main = read("src/battle_main.c")
    cleanup = function(main, "static void FreeResetData_ReturnToOvOrDoEvolutions(void)")
    assert cleanup.index("RestoreStadiumMatchParity();") < cleanup.index("gBattleMainFunc = TryEvolvePokemon;")


def test_hit_dispatch():
    hit = function(read("src/battle_script_commands.c"), "static void Cmd_hitanimation(void)")
    compile_run(r'''
#include <assert.h>
typedef unsigned char u8;
typedef u8 bool8;
#define BS_TARGET 1
#define HITMARKER_NO_ANIMATIONS 1
#define HITMARKER_IGNORE_SUBSTITUTE 2
#define MOVE_RESULT_SUPER_EFFECTIVE 1
#define MOVE_RESULT_NO_EFFECT 2
#define STATUS2_SUBSTITUTE 1
#define BATTLE_TYPE_TRAINER 1
#define B_COMM_TO_CONTROLLER 0
#define FALSE 0
#define STADIUM_MOVE_FLAG_SE 1
#define STADIUM_MOVE_FLAG_CRIT 2
#define STADIUM_MOVE_FLAG_KO 4
#define STADIUM_MOVE_FLAG_BOSS 8
#define STADIUM_MOVE_FLAG_WILD 16
#define STADIUM_MOVE_FLAG_SIGNATURE 64
struct BattleStruct { int stadiumImpactFrames, stadiumImpactDarken, stadiumImpactStrength; } state, *gBattleStruct=&state;
struct {int power, type;} gBattleMoves[1];
struct {int hp,status2;} gBattleMons[1];
struct {int substituteHP;} gDisableStructs[1];
u8 script[4]={0,BS_TARGET}; u8 *gBattlescriptCurrInstr=script;
int gActiveBattler,gHitMarker,gCurrentMove,gBattlerAttacker,gCritMultiplier,gMoveResultFlags,gBattleMoveDamage,gBattleTypeFlags,gBattleControllerExecFlags;
int hitCount, choreoCount, testHold, flagsSeen;
int GetBattlerForBattleScript(int selector){return 0;}
int IsStadiumDirectHit(void){return 1;}
int IsStadiumSignatureMove(void){return 1;}
int IsStadiumBossBattle(void){return 0;}
void TriggerStadiumMoveChoreography(int attacker,int target,int move,int type,int power,int flags){choreoCount++; flagsSeen=flags; state.stadiumImpactFrames=testHold;}
void BtlController_EmitHitAnimation(int c){hitCount++;}
void MarkBattlerForControllerExec(int b){}
''' + hit + r'''
int main(void) {
    gBattleMoves[0].power=70; gBattleMons[0].hp=100; gBattleMoveDamage=20; gCritMultiplier=1;
    Cmd_hitanimation(); assert(hitCount==1 && choreoCount==1 && gBattlescriptCurrInstr==script+2);
    assert(flagsSeen & STADIUM_MOVE_FLAG_SIGNATURE);
    gBattlescriptCurrInstr=script; testHold=3;
    Cmd_hitanimation(); assert(state.stadiumImpactFrames==3 && gBattlescriptCurrInstr==script);
    Cmd_hitanimation(); Cmd_hitanimation(); Cmd_hitanimation();
    assert(choreoCount==2 && hitCount==2 && gBattlescriptCurrInstr==script+2);
    return 0;
}
''')
    choreography = function(read("src/battle_anim.c"), "void TriggerStadiumMoveChoreography(u8 attacker, u8 target, u16 move, u8 moveType, u8 power, u8 flags)")
    assert "if (power >= 80 || isSe || isSignature)" in choreography
    assert "AddStadiumHype" not in hit
    hp = function(read("src/battle_script_commands.c"), "static void Cmd_datahpupdate(void)")
    assert hp.index("gBattlescriptCurrInstr += 2;\n\n    // Award") < hp.index("AddStadiumHype")
    assert "if (GetStadiumCircuitStage() == 1)\n                hypeAdd += 5;" in hp
    printed = function(read("src/battle_script_commands.c"), "static void Cmd_printstring(void)")
    assert printed.index("if (!gBattleStruct->stadiumKoPrintPending)") < printed.index("AddStadiumHype(25")
    assert "gBattleStruct->stadiumKoPrintPending = FALSE;" in printed


def test_camera_ram():
    src = read("src/battle_anim.c")
    declarations = re.findall(r"^static (?:EWRAM_DATA )?(?:s16|u8|u16|bool8) (s(?:Zoom\w+|SavedWin\w+|SavedDispCnt|StadiumWhipPanX|LetterboxActive|Scanline\w+|ElementalFlashActive|StadiumHitstopFrames)) = .*?;$", src, re.M)
    assert declarations
    for name in declarations:
        assert re.search(r"^static EWRAM_DATA (?:s16|u8|u16|bool8) " + name + " = (?:0|FALSE);$", src, re.M), name
    assert "sZoomActive && sZoomSpriteId < MAX_SPRITES" in src


def test_battle_fanfare():
    scripts = read("data/battle_scripts_1.s")
    rank_script = scripts.split("BattleScript_StadiumRankUp::", 1)[1].split("return", 1)[0]
    assert not re.search(r"^\s*waitfanfare\s*$", rank_script, re.M)
    song = re.search(r"^\s*fanfare (MUS_\w+)", rank_script, re.M)[1]
    duration = int(re.search(r"\{\s*" + song + r",\s*(\d+)\s*\}", read("src/sound.c"))[1])
    assert int(re.search(r"^\s*waitmessage (\d+)", rank_script, re.M)[1]) >= duration


def test_windows():
    source = read("src/field_specials.c")
    for name in ("sWindowTemplate_StadiumBracket", "sWindowTemplate_StadiumDraft", "sCharterWin"):
        fields = dict(re.findall(r"\.(\w+) = (0x[\da-f]+|\d+),", source.split(name + " =", 1)[1].split("};", 1)[0]))
        f = lambda key: int(fields[key], 0)
        assert f("baseBlock") >= 1 and f("baseBlock") + f("width") * f("height") <= 0x194
        assert 1 <= f("tilemapLeft") and f("tilemapLeft") + f("width") < 30
        assert 1 <= f("tilemapTop") and f("tilemapTop") + f("height") < 20
    for path in ROOT.glob("data/maps/*_BattleTentLobby/scripts.inc"):
        s = path.read_text()
        if "special ShowStadiumBracketViewer" in s:
            assert "special ShowStadiumBracketViewer\n\tgoto_if_eq VAR_RESULT, FALSE," in s
    assert "static EWRAM_DATA bool8 sDraftPreviewActive = FALSE;" in source
    assert "!= MON_GIVEN_TO_PARTY" in source
    assert "IndexOfSpritePaletteTag(TAG_NONE) == 0xFF" in source
    assert "special ShowStadiumDraftBoard\n\tgoto_if_eq VAR_RESULT, 36," in read("data/maps/LittlerootTown_ProfessorBirchsLab/scripts.inc")


def test_charter():
    source = read("src/field_specials.c")
    hub = read("data/maps/SlateportCity_BattleTentLobby/scripts.inc")
    assert "special ShowStadiumDraftBoard\n\tgoto_if_eq VAR_RESULT, 36," in hub
    assert "special ShowStadiumCharterMenu\n\tgoto_if_eq VAR_RESULT, 255," in hub
    assert "SetLastHealLocationWarp(HEAL_LOCATION_SLATEPORT_CITY);" in read("src/new_game.c")
    labels = source.split("sCharterLabels[15][18] =", 1)[1].split("};", 1)[0]
    labels = re.findall(r'_\("([^"]+)"\)', labels)
    assert len(labels) == len(set(labels)) == 15
    assert max(map(len, labels)) < 18
    setup = function(source, "void ShowStadiumCharterMenu(void)")
    assert setup.index("gSpecialVar_Result = 255;") < setup.index("AddWindow(")
    assert setup.index("gSpecialVar_Result = 0;") > setup.index("if (taskId == TASK_NONE)")
    assert "LockPlayerFieldControls();" in setup
    # Parse the exact map layouts and raw GBA metatile collision bits rather
    # than trusting destination names. No spawn over an NPC or a map warp.
    layouts = {x["id"]: x for x in json.loads(read("data/layouts/layouts.json"))["layouts"]}
    maps = {}
    for path in ROOT.glob("data/maps/*/map.json"):
        data = json.loads(path.read_text())
        maps[data["id"]] = data
    cases = re.findall(r"^\tcase (\d+), Common_EventScript_Charter\w+$", hub, re.M)
    assert list(map(int, cases)) == list(range(15))
    destinations = re.findall(r"^\twarpsilent (MAP_\w+), (\d+), (\d+)$", hub, re.M)
    assert len(destinations) == 15
    quick = re.findall(r"^\twarp (MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY), (\d+), (\d+)$", hub.split("Common_EventScript_QuickReturnToDrome::", 1)[1].split("Common_EventScript_QuickReturnBlocked::", 1)[0], re.M)
    assert quick == [("MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY", "6", "6")]
    destinations += quick
    for name, x, y in destinations:
        x, y = int(x), int(y)
        m = maps[name]
        layout = layouts[m["layout"]]
        assert 0 <= x < layout["width"] and 0 <= y < layout["height"], name
        blockdata = (ROOT / layout["blockdata_filepath"]).read_bytes()
        tile = struct.unpack_from("<H", blockdata, 2 * (y * layout["width"] + x))[0]
        assert tile & 0xC00 == 0, (name, x, y, hex(tile))
        assert not any(o["x"] == x and o["y"] == y for o in m["object_events"] + m["warp_events"]), name



def test_quick_return():
    src = read("src/start_menu.c")
    hub = read("data/maps/SlateportCity_BattleTentLobby/scripts.inc")
    assert "LockPlayerFieldControls();" in function(src, "void ShowStartMenu(void)")
    assert "&& gMenuCallback != StartMenuDromeCallback" in function(src, "static bool8 HandleStartMenuInput(void)")
    assert "FlagGet(FLAG_STADIUM_HUB_OPENING_DONE) && FlagGet(FLAG_SYS_POKEMON_GET)" in function(src, "static void BuildNormalStartMenu(void)")
    warp = hub.split("Common_EventScript_QuickReturnToDrome::", 1)[1].split("Common_EventScript_QuickReturnBlocked::", 1)[0]
    assert "VAR_WEATHER_CHANGE_CYCLE" not in warp
    assert "ResetInitialPlayerAvatarState();" in function(read("src/scrcmd.c"), "bool8 ScrCmd_warp(struct ScriptContext *ctx)")
    assert "SetSavedWeatherFromCurrMapHeader();" in read("src/overworld.c")
    compile_run(r"""
#include <assert.h>
typedef unsigned char bool8;
#define TRUE 1
#define FALSE 0
#define FLAG_STADIUM_HUB_OPENING_DONE 0
#define FLAG_SYS_POKEMON_GET 1
#define FLAG_SYS_CRUISE_MODE 2
#define VAR_STADIUM_TOURNAMENT_BRACKET 0
#define MAP_TYPE_UNDERWATER 5
#define MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY 0x1234
#define MAP_GROUP(n) ((n) >> 8)
#define MAP_NUM(n) ((n) & 255)
#define SE_FAILURE 1
#define SE_WARP_OUT 2
static int flags[3], bracket, safari, link, unionRoom, hill, mapType, scriptActive, locked, sound, result;
static struct { struct { int mapGroup, mapNum; } location; } save, *gSaveBlock1Ptr = &save;
#define Common_EventScript_QuickReturnToDrome 1
#define Common_EventScript_QuickReturnBlocked 2
int FlagGet(int n) { return flags[n]; }
int VarGet(int n) { return bracket; }
int GetSafariZoneFlag(void) { return safari; }
int IsOverworldLinkActive(void) { return link; }
int InUnionRoom(void) { return unionRoom; }
int InTrainerHillChallenge(void) { return hill; }
int GetCurrentMapType(void) { return mapType; }
int ScriptContext_IsEnabled(void) { return scriptActive; }
void RemoveExtraStartMenuWindows(void) {}
void HideStartMenu(void) { locked = 0; }
void PlaySE(int n) { sound = n; }
void ScriptContext_SetupScript(int n) { result = n; locked = 1; }
""" + function(src, "static bool8 StartMenuDromeCallback(void)") + r"""
static void check(int blocked) {
    locked = 1; result = sound = 0;
    assert(StartMenuDromeCallback() == TRUE);
    assert(result == (blocked ? 2 : 1));
    assert(sound == (blocked ? SE_FAILURE : SE_WARP_OUT));
    assert(locked);
}
int main(void) {
    check(1); flags[0]=1; check(1);
    flags[1]=1; check(0);
    bracket=1; check(1); bracket=0;
    safari=1; check(1); safari=0;
    link=1; check(1); link=0;
    unionRoom=1; check(1); unionRoom=0;
    hill=1; check(1); hill=0;
    flags[2]=1; check(1); flags[2]=0;
    mapType=MAP_TYPE_UNDERWATER; check(1); mapType=0;
    scriptActive=1; check(1); scriptActive=0;
    save.location.mapGroup=MAP_GROUP(MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY);
    save.location.mapNum=MAP_NUM(MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY); check(1);
    save.location.mapNum=0; check(0);
    return 0;
}
""")


def test_bounty_claims():
    # Execute the actual script's grant/claim instructions against a small
    # shared-pocket capacity model (not a full field-script emulator).
    hub = read("data/maps/SlateportCity_BattleTentLobby/scripts.inc")
    labels = dict(re.findall(r"^(Common_EventScript_\w+)::\n(.*?)(?=\n\n|\Z)", hub, re.M | re.S))
    sound = read("src/sound.c")
    item = function(read("src/item.c"), "bool8 AddBagItem(u16 itemId, u16 count)")
    assert "if (newItems == NULL)\n            return FALSE;" in item

    def claim(name, capacity, bag, already=False, badges=True, sweep_count=8, fail_item=None):
        bag = dict(bag)
        flags = set(re.findall(r"FLAG_BADGE\d+_GET", hub)) if badges else set()
        label = "Common_EventScript_TryBounty" + name
        claim_flag = re.search(r"setflag (FLAG_PERIM_BOUNTY_\w+)", labels[label])[1]
        if already:
            flags.add(claim_flag)
        variables = {"VAR_TEMP_2": sweep_count, "VAR_TEMP_3": 0, "VAR_RESULT": 0, "FALSE": 0}
        money, notices = 0, []
        def value(x):
            return variables[x] if x in variables else int(x)
        for _ in range(10):
            jumped = False
            for line in labels[label].splitlines():
                cmd, _, arg = line.strip().partition(" ")
                args = arg.split(", ")
                if cmd == "return":
                    return bag, claim_flag in flags, money, notices
                if cmd == "goto" or (cmd == "goto_if_set" and args[0] in flags) or (cmd == "goto_if_unset" and args[0] not in flags) or (cmd == "goto_if_eq" and value(args[0]) == value(args[1])) or (cmd == "goto_if_lt" and value(args[0]) < value(args[1])):
                    label = args[-1]
                    jumped = True
                    break
                if cmd in ("checkitemspace", "additem"):
                    available = args[0] in bag or len(bag) < capacity
                    success = available and not (cmd == "additem" and args[0] == fail_item)
                    variables["VAR_RESULT"] = int(success)
                    if success and cmd == "additem":
                        bag[args[0]] = bag.get(args[0], 0) + int(args[1])
                elif cmd == "removeitem":
                    bag[args[0]] -= int(args[1])
                    if bag[args[0]] == 0:
                        del bag[args[0]]
                elif cmd == "setflag":
                    flags.add(arg)
                elif cmd == "setvar":
                    variables[args[0]] = value(args[1])
                elif cmd == "addvar":
                    variables[args[0]] += value(args[1])
                elif cmd == "addmoney":
                    money += int(args[0])
                elif cmd == "playfanfare":
                    assert re.search(r"\{\s*" + arg + r",", sound), arg
                elif cmd == "msgbox":
                    notices.append(args[0])
                else:
                    assert cmd.startswith("goto_if_") or cmd == "waitfanfare", cmd
            assert jumped, label
        raise AssertionError("bounty did not return")

    rewards = {
        "Roxanne": (3000, {"ITEM_HARD_STONE": 1}),
        "Brawly": (4000, {"ITEM_BLACK_BELT": 1}),
        "Wattson": (5000, {"ITEM_MAGNET": 1}),
        "Flannery": (6000, {"ITEM_CHARCOAL": 1}),
        "Norman": (7500, {"ITEM_SILK_SCARF": 1, "ITEM_RARE_CANDY": 1}),
        "Winona": (9000, {"ITEM_SHARP_BEAK": 1}),
        "TateLiza": (10000, {"ITEM_TWISTED_SPOON": 1, "ITEM_SCOPE_LENS": 1}),
        "Juan": (12000, {"ITEM_MYSTIC_WATER": 1, "ITEM_RARE_CANDY": 2}),
        "Sweep": (20000, {"ITEM_PP_MAX": 1}),
    }
    for name, (money, items) in rewards.items():
        assert claim(name, len(items), {})[:3] == (items, True, money), name
        assert claim(name, 0, {})[:3] == ({}, False, 0), name
        assert claim(name, 5, items, already=True)[:3] == (items, True, 0), name
        assert claim(name, 5, {}, fail_item=list(items)[-1])[:3] == ({}, False, 0), name
        if name != "Sweep":
            assert claim(name, 5, {}, badges=False)[:3] == ({}, False, 0), name
        if len(items) == 2:
            # Both prechecks pass with one empty slot, but the second add
            # fails; ensure the first item and payout are rolled back.
            assert claim(name, 1, {})[:3] == ({}, False, 0), name
            first = next(iter(items))
            original = {first: 7}
            assert claim(name, 2, original, fail_item=list(items)[-1])[:3] == (original, False, 0), name
    assert claim("Sweep", 5, {}, sweep_count=7)[:3] == ({}, False, 0)

if __name__ == "__main__":
    test_party_restore()
    test_hit_dispatch()
    test_windows()
    test_battle_fanfare()
    test_camera_ram()
    test_charter()
    test_quick_return()
    test_bounty_claims()
    print("Stadium host regressions passed: party restoration, hit dispatch, field UI bounds, wait-state guards, fanfare, camera RAM placement, 15 Charter destinations, Quick Return and bounty claims.")
