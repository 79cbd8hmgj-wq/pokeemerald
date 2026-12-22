@ On this map the player will automatically walk into the room, but the camera is supposed to remain still.
@ To do this GF sets the player (LOCALID_PLAYER) invisible and creates a fake player object (LOCALID_SLATEPORT_TENT_BATTLE_PLAYER).
@ The graphics of this fake player object are represented with VAR_OBJ_GFX_ID_1.
@ The graphics of the opponent are represented with VAR_OBJ_GFX_ID_0, which will ultimately be set by factory_setopponentgfx.

SlateportCity_BattleTentBattleRoom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SlateportCity_BattleTentBattleRoom_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SlateportCity_BattleTentBattleRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SlateportCity_BattleTentBattleRoom_OnFrame
	.byte 0

SlateportCity_BattleTentBattleRoom_OnTransition:
	call SlateportCity_BattleTentBattleRoom_EventScript_SetPlayerGfx
	end

SlateportCity_BattleTentBattleRoom_EventScript_SetPlayerGfx::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, SlateportCity_BattleTentBattleRoom_EventScript_SetPlayerGfxMale
	goto_if_eq VAR_RESULT, FEMALE, SlateportCity_BattleTentBattleRoom_EventScript_SetPlayerGfxFemale
	return

SlateportCity_BattleTentBattleRoom_EventScript_SetPlayerGfxMale::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL
	return

SlateportCity_BattleTentBattleRoom_EventScript_SetPlayerGfxFemale::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_RIVAL_MAY_NORMAL
	return

SlateportCity_BattleTentBattleRoom_OnWarp:
	map_script_2 VAR_TEMP_1, 0, SlateportCity_BattleTentBattleRoom_EventScript_SetUpObjects
	.2byte 0

SlateportCity_BattleTentBattleRoom_EventScript_SetUpObjects::
	setvar VAR_TEMP_1, 1
	hideobjectat LOCALID_PLAYER, MAP_FALLARBOR_TOWN_BATTLE_TENT_BATTLE_ROOM
	hideobjectat LOCALID_SLATEPORT_TENT_BATTLE_OPPONENT, MAP_SLATEPORT_CITY_BATTLE_TENT_BATTLE_ROOM
	end

SlateportCity_BattleTentBattleRoom_OnFrame:
	map_script_2 VAR_TEMP_0, 0, SlateportCity_BattleTentBattleRoom_EventScript_EnterRoom
	.2byte 0

SlateportCity_BattleTentBattleRoom_EventScript_EnterRoom::
	goto_if_ne VAR_STADIUM_TOURNAMENT_BRACKET, 0, SlateportCity_BattleTentBattleRoom_EventScript_StagedTournament
	applymovement LOCALID_SLATEPORT_TENT_BATTLE_PLAYER, SlateportCity_BattleTentBattleRoom_Movement_PlayerEnter
	waitmovement 0
	factory_setopponentgfx
	setobjectxyperm LOCALID_SLATEPORT_TENT_BATTLE_OPPONENT, 5, 1
	removeobject LOCALID_SLATEPORT_TENT_BATTLE_OPPONENT
	addobject LOCALID_SLATEPORT_TENT_BATTLE_OPPONENT
	applymovement LOCALID_SLATEPORT_TENT_BATTLE_OPPONENT, SlateportCity_BattleTentBattleRoom_Movement_OpponentEnter
	waitmovement 0
	battletent_getopponentintro
	lockall
	msgbox gStringVar4, MSGBOX_DEFAULT
	waitmessage
	closemessage
	special HealPlayerParty
	setvar VAR_0x8004, SPECIAL_BATTLE_FACTORY
	setvar VAR_0x8005, 0
	special DoSpecialTrainerBattle
	switch VAR_RESULT
	case 1, SlateportCity_BattleTentBattleRoom_EventScript_DefeatedOpponent
SlateportCity_BattleTent_EventScript_WarpToLobbyLost::
	frontier_set FRONTIER_DATA_CHALLENGE_STATUS, CHALLENGE_STATUS_LOST
	special LoadPlayerParty
	warp MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY, 6, 6
	waitstate
@ forced stop

SlateportCity_BattleTentBattleRoom_EventScript_DefeatedOpponent::
	frontier_get FRONTIER_DATA_BATTLE_NUM
	addvar VAR_RESULT, 1
	frontier_set FRONTIER_DATA_BATTLE_NUM, VAR_RESULT
	switch VAR_RESULT
	case 3, SlateportCity_BattleTentBattleRoom_EventScript_WarpToLobbyWon
	setvar VAR_0x8006, 1
	warp MAP_SLATEPORT_CITY_BATTLE_TENT_CORRIDOR, 2, 3
	waitstate
@ forced stop

SlateportCity_BattleTentBattleRoom_EventScript_WarpToLobbyWon::
	frontier_set FRONTIER_DATA_CHALLENGE_STATUS, CHALLENGE_STATUS_WON
	special LoadPlayerParty
	warp MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY, 6, 6
	waitstate
@ forced stop

SlateportCity_BattleTentBattleRoom_Movement_PlayerEnter:
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_right
	step_end

SlateportCity_BattleTentBattleRoom_Movement_OpponentEnter:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

SlateportCity_BattleTentBattleRoom_EventScript_StagedTournament::
	lockall
	setvar VAR_TEMP_0, 1
	applymovement LOCALID_SLATEPORT_TENT_BATTLE_PLAYER, SlateportCity_BattleTentBattleRoom_Movement_PlayerEnter
	waitmovement 0
	playse SE_APPLAUSE
	switch VAR_STADIUM_TOURNAMENT_BRACKET
	case 1, SlateportCity_BattleTentBattleRoom_EventScript_BracketRookie
	case 2, SlateportCity_BattleTentBattleRoom_EventScript_BracketMidtier
	case 3, SlateportCity_BattleTentBattleRoom_EventScript_BracketLineage
	case 4, SlateportCity_BattleTentBattleRoom_EventScript_BracketChampion
	case 5, SlateportCity_BattleTentBattleRoom_EventScript_ExhibitionBlitz
	case 6, SlateportCity_BattleTentBattleRoom_EventScript_ExhibitionDoubles
	goto SlateportCity_BattleTentBattleRoom_EventScript_StageExitLoss

SlateportCity_BattleTentBattleRoom_EventScript_BracketRookie::
	setvar VAR_0x8004, TRAINER_STADIUM_SPARRING
	setvar VAR_0x8005, 1
	special ShowStadiumMatchupCard
	waitstate
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitSwap
	special HealPlayerParty
	trainerbattle_no_intro TRAINER_STADIUM_SPARRING, SlateportCity_BattleTentBattleRoom_Text_RoundWin
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitLoss
	special HealPlayerParty
	setvar VAR_0x8004, TRAINER_STADIUM_ROOKIE_1
	setvar VAR_0x8005, 2
	special ShowStadiumMatchupCard
	waitstate
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitSwap
	trainerbattle_no_intro TRAINER_STADIUM_ROOKIE_1, SlateportCity_BattleTentBattleRoom_Text_RoundWin
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitLoss
	special HealPlayerParty
	setvar VAR_0x8004, TRAINER_STADIUM_ROOKIE_2
	setvar VAR_0x8005, 3
	special ShowStadiumMatchupCard
	waitstate
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitSwap
	trainerbattle_no_intro TRAINER_STADIUM_ROOKIE_2, SlateportCity_BattleTentBattleRoom_Text_RoundWin
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitLoss
	setflag FLAG_STADIUM_CUP_ROOKIE_CLEARED
	giveitem ITEM_HEART_SCALE, 1
	goto SlateportCity_BattleTentBattleRoom_EventScript_StageExitWin

SlateportCity_BattleTentBattleRoom_EventScript_BracketMidtier::
	setvar VAR_0x8004, TRAINER_STADIUM_ROOKIE_1
	setvar VAR_0x8005, 1
	special ShowStadiumMatchupCard
	waitstate
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitSwap
	special HealPlayerParty
	trainerbattle_no_intro TRAINER_STADIUM_ROOKIE_1, SlateportCity_BattleTentBattleRoom_Text_RoundWin
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitLoss
	special HealPlayerParty
	setvar VAR_0x8004, TRAINER_STADIUM_ROOKIE_2
	setvar VAR_0x8005, 2
	special ShowStadiumMatchupCard
	waitstate
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitSwap
	trainerbattle_no_intro TRAINER_STADIUM_ROOKIE_2, SlateportCity_BattleTentBattleRoom_Text_RoundWin
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitLoss
	special HealPlayerParty
	setvar VAR_0x8004, TRAINER_STADIUM_MIDTIER
	setvar VAR_0x8005, 3
	special ShowStadiumMatchupCard
	waitstate
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitSwap
	trainerbattle_no_intro TRAINER_STADIUM_MIDTIER, SlateportCity_BattleTentBattleRoom_Text_RoundWin
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitLoss
	giveitem ITEM_HYPER_POTION, 1
	goto SlateportCity_BattleTentBattleRoom_EventScript_StageExitWin

SlateportCity_BattleTentBattleRoom_EventScript_BracketLineage::
	setvar VAR_0x8004, TRAINER_STADIUM_MIDTIER
	setvar VAR_0x8005, 1
	special ShowStadiumMatchupCard
	waitstate
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitSwap
	special HealPlayerParty
	trainerbattle_no_intro TRAINER_STADIUM_MIDTIER, SlateportCity_BattleTentBattleRoom_Text_RoundWin
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitLoss
	special HealPlayerParty
	setvar VAR_0x8004, TRAINER_STADIUM_LINEAGE_1
	setvar VAR_0x8005, 2
	special ShowStadiumMatchupCard
	waitstate
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitSwap
	trainerbattle_no_intro TRAINER_STADIUM_LINEAGE_1, SlateportCity_BattleTentBattleRoom_Text_RoundWin
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitLoss
	special HealPlayerParty
	setvar VAR_0x8004, TRAINER_STADIUM_LINEAGE_2
	setvar VAR_0x8005, 3
	special ShowStadiumMatchupCard
	waitstate
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitSwap
	trainerbattle_no_intro TRAINER_STADIUM_LINEAGE_2, SlateportCity_BattleTentBattleRoom_Text_RoundWin
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitLoss
	setflag FLAG_STADIUM_CUP_LINEAGE_CLEARED
	giveitem ITEM_RARE_CANDY, 1
	goto SlateportCity_BattleTentBattleRoom_EventScript_StageExitWin

SlateportCity_BattleTentBattleRoom_EventScript_BracketChampion::
	setvar VAR_0x8004, TRAINER_STADIUM_FALLARBOR_2
	setvar VAR_0x8005, 1
	special ShowStadiumMatchupCard
	waitstate
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitSwap
	special HealPlayerParty
	trainerbattle_no_intro TRAINER_STADIUM_FALLARBOR_2, SlateportCity_BattleTentBattleRoom_Text_RoundWin
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitLoss
	special HealPlayerParty
	setvar VAR_0x8004, TRAINER_STADIUM_CHAMPION_1
	setvar VAR_0x8005, 2
	special ShowStadiumMatchupCard
	waitstate
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitSwap
	trainerbattle_no_intro TRAINER_STADIUM_CHAMPION_1, SlateportCity_BattleTentBattleRoom_Text_RoundWin
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitLoss
	special HealPlayerParty
	setvar VAR_0x8004, TRAINER_STADIUM_CHAMPION_2
	setvar VAR_0x8005, 3
	special ShowStadiumMatchupCard
	waitstate
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitSwap
	trainerbattle_no_intro TRAINER_STADIUM_CHAMPION_2, SlateportCity_BattleTentBattleRoom_Text_RoundWin
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitLoss
	setflag FLAG_STADIUM_CUP_CHAMPION_CLEARED
	giveitem ITEM_NUGGET, 1
	giveitem ITEM_LEFTOVERS, 1
	goto SlateportCity_BattleTentBattleRoom_EventScript_StageExitWin

SlateportCity_BattleTentBattleRoom_EventScript_StageExitWin::
	playfanfare MUS_CONTEST_WINNER
	playse SE_APPLAUSE
	special HealPlayerParty
	msgbox SlateportCity_BattleTentBattleRoom_Text_BracketClear, MSGBOX_DEFAULT
	setvar VAR_STADIUM_TOURNAMENT_BRACKET, 0
	warp MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY, 6, 6
	waitstate
	end

SlateportCity_BattleTentBattleRoom_EventScript_StageExitLoss::
	special HealPlayerParty
	msgbox SlateportCity_BattleTentBattleRoom_Text_BracketLoss, MSGBOX_DEFAULT
	setvar VAR_STADIUM_TOURNAMENT_BRACKET, 0
	warp MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY, 6, 6
	waitstate
	end

SlateportCity_BattleTentBattleRoom_EventScript_StageExitSwap::
	special HealPlayerParty
	msgbox SlateportCity_BattleTentBattleRoom_Text_SwapSquad, MSGBOX_DEFAULT
	setvar VAR_STADIUM_TOURNAMENT_BRACKET, 0
	warp MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY, 6, 6
	waitstate
	end

SlateportCity_BattleTentBattleRoom_Text_R1Intro:
	.string "ON AIR! EP.1 QUARTERFINAL!\n"
	.string "Cameras rolling! GO!$"

SlateportCity_BattleTentBattleRoom_Text_R2Intro:
	.string "Squad patched up! EP.2 SEMIFINAL!\n"
	.string "Turn the volume UP!$"

SlateportCity_BattleTentBattleRoom_Text_R3Intro:
	.string "MAIN EVENT! Full HP! Lights hot!\n"
	.string "Steal the show right now!$"

SlateportCity_BattleTentBattleRoom_Text_RoundWin:
	.string "BOOM! Total showstopper!$"

SlateportCity_BattleTentBattleRoom_Text_BracketClear:
	.string "EPISODE CLEARED! Huge ratings!\n"
	.string "Back to the Drome Lobby!$"

SlateportCity_BattleTentBattleRoom_Text_BracketLoss:
	.string "Cut to break! Squad healed up.\n"
	.string "Run it back from the Lobby!$"

SlateportCity_BattleTentBattleRoom_Text_SwapSquad:
	.string "Backstage swap! Healing squad.\n"
	.string "See you at the Lobby!$"

SlateportCity_BattleTentBattleRoom_Text_RuleRookie:
	.string "HYPE SURGE! No Bag items.\n"
	.string "Crowd meter climbs way faster!$"

SlateportCity_BattleTentBattleRoom_Text_RuleMidtier:
	.string "DOUBLES 2v2! No Bag items.\n"
	.string "Double trouble, huge payouts!$"

SlateportCity_BattleTentBattleRoom_Text_RuleLineage:
	.string "CLIMATE STAGE! No Bag items.\n"
	.string "Stage weather flips mid-match!$"

SlateportCity_BattleTentBattleRoom_Text_RuleChampion:
	.string "OVERDRIVE! No Bag items.\n"
	.string "Wild weather, 2x Fever bonus!$"

SlateportCity_BattleTentBattleRoom_EventScript_ExhibitionBlitz::
	setvar VAR_0x8004, TRAINER_STADIUM_SPARRING
	setvar VAR_0x8005, 4
	special ShowStadiumMatchupCard
	waitstate
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitSwap
	special HealPlayerParty
	trainerbattle_no_intro TRAINER_STADIUM_SPARRING, SlateportCity_BattleTentBattleRoom_Text_RoundWin
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitLoss
	giveitem ITEM_HEART_SCALE, 1
	goto SlateportCity_BattleTentBattleRoom_EventScript_StageExitWin

SlateportCity_BattleTentBattleRoom_EventScript_ExhibitionDoubles::
	setvar VAR_0x8004, TRAINER_STADIUM_SPARRING
	setvar VAR_0x8005, 4
	special ShowStadiumMatchupCard
	waitstate
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitSwap
	special HealPlayerParty
	trainerbattle_no_intro TRAINER_STADIUM_SPARRING, SlateportCity_BattleTentBattleRoom_Text_RoundWin
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentBattleRoom_EventScript_StageExitLoss
	giveitem ITEM_HEART_SCALE, 1
	goto SlateportCity_BattleTentBattleRoom_EventScript_StageExitWin

SlateportCity_BattleTentBattleRoom_Text_ExhibitionBlitz:
	.string "EXHIBITION: 1v1 BLITZ SPAR!\n"
	.string "Scaled foe, Bag items OK!$"

SlateportCity_BattleTentBattleRoom_Text_ExhibitionDoubles:
	.string "EXHIBITION: 2v2 DOUBLES SPAR!\n"
	.string "Scaled foe, Bag items OK!$"
