SlateportCity_BattleTentLobby_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SlateportCity_BattleTentLobby_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SlateportCity_BattleTentLobby_OnWarp
	.byte 0

SlateportCity_BattleTentLobby_OnWarp:
	map_script_2 VAR_TEMP_1, 0, SlateportCity_BattleTentLobby_EventScript_TurnPlayerNorth
	.2byte 0

SlateportCity_BattleTentLobby_EventScript_TurnPlayerNorth::
	setvar VAR_TEMP_1, 1
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

SlateportCity_BattleTentLobby_OnFrame:
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, 0, SlateportCity_BattleTentLobby_EventScript_GetChallengeStatus
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_SAVING, SlateportCity_BattleTentLobby_EventScript_QuitWithoutSaving
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_PAUSED, SlateportCity_BattleTentLobby_EventScript_ResumeChallenge
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_WON, SlateportCity_BattleTentLobby_EventScript_WonChallenge
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_LOST, SlateportCity_BattleTentLobby_EventScript_LostChallenge
	.2byte 0

SlateportCity_BattleTentLobby_EventScript_GetChallengeStatus::
	frontier_getstatus
	end

SlateportCity_BattleTentLobby_EventScript_QuitWithoutSaving::
	lockall
	msgbox SlateportCity_BattleTentLobby_Text_DidntSaveBeforeQuitting, MSGBOX_DEFAULT
	closemessage
	frontier_set FRONTIER_DATA_CHALLENGE_STATUS, 0
	setvar VAR_TEMP_CHALLENGE_STATUS, 255
	frontier_set FRONTIER_DATA_LVL_MODE, FRONTIER_LVL_50
	releaseall
	end

SlateportCity_BattleTentLobby_EventScript_WonChallenge::
	lockall
	message SlateportCity_BattleTentLobby_Text_WonThreeMatchesReturnMons
	waitmessage
	slateporttent_setrandomprize
	frontier_set FRONTIER_DATA_LVL_MODE, FRONTIER_LVL_50
	slateporttent_save 0
	playse SE_SAVE
	waitse
SlateportCity_BattleTentLobby_EventScript_GivePrize::
	msgbox SlateportCity_BattleTentLobby_Text_AwardYouThisPrize, MSGBOX_DEFAULT
	slateporttent_giveprize
	switch VAR_RESULT
	case FALSE, SlateportCity_BattleTentLobby_EventScript_NoRoomForPrize
	frontier_set FRONTIER_DATA_CHALLENGE_STATUS, 0
	message BattleFrontier_BattleTowerLobby_Text_ReceivedPrize  @ Odd that it uses Tower's instead of Factory's or its own
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	goto SlateportCity_BattleTentLobby_EventScript_EndGivePrize

SlateportCity_BattleTentLobby_EventScript_NoRoomForPrize::
	msgbox SlateportCity_BattleTentLobby_Text_NoRoomInBagMakeRoom, MSGBOX_DEFAULT
	goto SlateportCity_BattleTentLobby_EventScript_EndGivePrize

SlateportCity_BattleTentLobby_EventScript_LostChallenge::
	lockall
	message SlateportCity_BattleTentLobby_Text_ReturnRentalMonsSaveResults
	waitmessage
	frontier_set FRONTIER_DATA_LVL_MODE, FRONTIER_LVL_50
	slateporttent_save 0
	playse SE_SAVE
	waitse

SlateportCity_BattleTentLobby_EventScript_EndGivePrize::
	msgbox SlateportCity_BattleTentLobby_Text_LookForwardToNextVisit, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_CHALLENGE_STATUS, 255
	releaseall
	end

SlateportCity_BattleTentLobby_EventScript_ResumeChallenge::
	lockall
	message SlateportCity_BattleTentLobby_Text_BeenWaitingForYou
	waitmessage
	slateporttent_save CHALLENGE_STATUS_SAVING
	playse SE_SAVE
	waitse
	frontier_set FRONTIER_DATA_PAUSED, FALSE
	setvar VAR_TEMP_CHALLENGE_STATUS, 255
	setvar VAR_0x8006, 2
	goto SlateportCity_BattleTentLobby_EventScript_EnterChallenge

SlateportCity_BattleTentLobby_EventScript_Attendant::
	lock
	faceplayer
	slateporttent_getprize
	goto_if_ne VAR_RESULT, ITEM_NONE, SlateportCity_BattleTentLobby_EventScript_GivePrize
	special SavePlayerParty
	msgbox SlateportCity_BattleTentLobby_Text_WelcomeToBattleTent, MSGBOX_DEFAULT
SlateportCity_BattleTentLobby_EventScript_AskEnterChallenge::
	message SlateportCity_BattleTentLobby_Text_TakeChallenge
	waitmessage
	multichoice 17, 6, MULTI_CHALLENGEINFO, FALSE
	switch VAR_RESULT
	case 0, SlateportCity_BattleTentLobby_EventScript_TryEnterChallenge
	case 1, SlateportCity_BattleTentLobby_EventScript_ExplainChallenge
	case 2, SlateportCity_BattleTentLobby_EventScript_CancelChallenge
	case MULTI_B_PRESSED, SlateportCity_BattleTentLobby_EventScript_CancelChallenge

SlateportCity_BattleTentLobby_EventScript_TryEnterChallenge::
	setvar VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_FACTORY
	setvar VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES
	frontier_set FRONTIER_DATA_LVL_MODE, FRONTIER_LVL_TENT
	msgbox SlateportCity_BattleTentLobby_Text_SaveBeforeChallenge, MSGBOX_YESNO
	switch VAR_RESULT
	case NO, SlateportCity_BattleTentLobby_EventScript_LoadPartyCancelChallenge
	case YES, SlateportCity_BattleTentLobby_EventScript_SaveBeforeChallenge
	case MULTI_B_PRESSED, SlateportCity_BattleTentLobby_EventScript_LoadPartyCancelChallenge

SlateportCity_BattleTentLobby_EventScript_SaveBeforeChallenge::
	setvar VAR_TEMP_CHALLENGE_STATUS, 0
	frontier_set FRONTIER_DATA_SELECTED_MON_ORDER
	slateporttent_init
	frontier_set FRONTIER_DATA_CHALLENGE_STATUS, CHALLENGE_STATUS_SAVING
	frontier_set FRONTIER_DATA_PAUSED, FALSE
	closemessage
	delay 2
	call Common_EventScript_SaveGame
	setvar VAR_TEMP_CHALLENGE_STATUS, 255
	goto_if_eq VAR_RESULT, 0, SlateportCity_BattleTentLobby_EventScript_CancelChallengeSaveFailed
	setvar VAR_0x8006, 0
SlateportCity_BattleTentLobby_EventScript_EnterChallenge::
	msgbox SlateportCity_BattleTentLobby_Text_StepThisWay, MSGBOX_DEFAULT
	closemessage
	call SlateportCity_BattleTentLobby_EventScript_WalkToDoor
	warp MAP_SLATEPORT_CITY_BATTLE_TENT_CORRIDOR, 2, 7
	setvar VAR_TEMP_CHALLENGE_STATUS, 0
	waitstate
	end

SlateportCity_BattleTentLobby_EventScript_WalkToDoor::
	applymovement LOCALID_SLATEPORT_TENT_ATTENDANT, SlateportCity_BattleTentLobby_Movement_AttendantWalkToDoor
	applymovement LOCALID_PLAYER, SlateportCity_BattleTentLobby_Movement_PlayerWalkToDoor
	waitmovement 0
	opendoor 6, 1
	waitdooranim
	applymovement LOCALID_SLATEPORT_TENT_ATTENDANT, SlateportCity_BattleTentLobby_Movement_AttendantEnterDoor
	applymovement LOCALID_PLAYER, SlateportCity_BattleTentLobby_Movement_PlayerEnterDoor
	waitmovement 0
	closedoor 6, 1
	waitdooranim
	return

SlateportCity_BattleTentLobby_Movement_AttendantWalkToDoor:
	walk_up
	walk_up
	walk_up
	step_end

SlateportCity_BattleTentLobby_Movement_AttendantEnterDoor:
	walk_up
	set_invisible
	step_end

SlateportCity_BattleTentLobby_Movement_PlayerWalkToDoor:
	walk_up
	walk_up
	walk_up
	step_end

SlateportCity_BattleTentLobby_Movement_PlayerEnterDoor:
	walk_up
	walk_up
	set_invisible
	step_end

SlateportCity_BattleTentLobby_EventScript_ExplainChallenge::
	msgbox SlateportCity_BattleTentLobby_Text_ExplainSlateportTent, MSGBOX_DEFAULT
	goto SlateportCity_BattleTentLobby_EventScript_AskEnterChallenge

SlateportCity_BattleTentLobby_EventScript_CancelChallengeSaveFailed::
	frontier_set FRONTIER_DATA_CHALLENGE_STATUS, 0
	goto SlateportCity_BattleTentLobby_EventScript_CancelChallenge

SlateportCity_BattleTentLobby_EventScript_LoadPartyCancelChallenge::
	special LoadPlayerParty
SlateportCity_BattleTentLobby_EventScript_CancelChallenge::
	msgbox SlateportCity_BattleTentLobby_Text_LookForwardToNextVisit, MSGBOX_DEFAULT
	release
	end

@ Unused
SlateportCity_BattleTentLobby_Movement_UnusedEnterDoor::
	walk_up
	walk_up
	walk_up
	set_invisible
	step_end

SlateportCity_BattleTentLobby_EventScript_TormentGiver::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_TORMENT, SlateportCity_BattleTentLobby_EventScript_ReceivedTorment
	msgbox SlateportCity_BattleTentLobby_Text_CouldntFindMonForMe, MSGBOX_DEFAULT
	giveitem ITEM_TM_TORMENT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_TORMENT
	msgbox SlateportCity_BattleTentLobby_Text_ExplainTorment, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_ReceivedTorment::
	msgbox SlateportCity_BattleTentLobby_Text_ExplainTorment, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_Man::
	lock
	faceplayer
	msgbox SlateportCity_BattleTentLobby_Text_CupWelcome, MSGBOX_DEFAULT
	msgbox SlateportCity_BattleTentLobby_Text_AskRookieCup, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SlateportCity_BattleTentLobby_EventScript_RookieCup
	msgbox SlateportCity_BattleTentLobby_Text_AskLineageCup, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SlateportCity_BattleTentLobby_EventScript_LineageCup
	msgbox SlateportCity_BattleTentLobby_Text_AskChampionCup, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SlateportCity_BattleTentLobby_EventScript_ChampionCup
	msgbox SlateportCity_BattleTentLobby_Text_AskSparring, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SlateportCity_BattleTentLobby_EventScript_Sparring
	msgbox SlateportCity_BattleTentLobby_Text_CupDecline, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_Sparring::
	specialvar VAR_RESULT, CheckStadiumCircuitGate
	goto_if_lt VAR_RESULT, 2, SlateportCity_BattleTentLobby_EventScript_StageLocked
	special HealPlayerParty
	trainerbattle_no_intro TRAINER_STADIUM_SPARRING, SlateportCity_BattleTentLobby_Text_CupRoundWin
	special HealPlayerParty
	msgbox SlateportCity_BattleTentLobby_Text_CupChampion, MSGBOX_DEFAULT
	giveitem ITEM_HEART_SCALE, 1
	release
	end

SlateportCity_BattleTentLobby_EventScript_RookieCup::
	specialvar VAR_RESULT, CheckStadiumCircuitGate
	goto_if_lt VAR_RESULT, 2, SlateportCity_BattleTentLobby_EventScript_StageLocked
	special HealPlayerParty
	msgbox SlateportCity_BattleTentLobby_Text_CupRound1, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_STADIUM_ROOKIE_1, SlateportCity_BattleTentLobby_Text_CupRoundWin
	special HealPlayerParty
	msgbox SlateportCity_BattleTentLobby_Text_CupFinal, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_STADIUM_ROOKIE_2, SlateportCity_BattleTentLobby_Text_CupRoundWin
	special HealPlayerParty
	setflag FLAG_STADIUM_CUP_ROOKIE_CLEARED
	msgbox SlateportCity_BattleTentLobby_Text_RookieCleared, MSGBOX_DEFAULT
	giveitem ITEM_HEART_SCALE, 1
	release
	end

SlateportCity_BattleTentLobby_EventScript_LineageCup::
	specialvar VAR_RESULT, CheckStadiumCircuitGate
	goto_if_lt VAR_RESULT, 3, SlateportCity_BattleTentLobby_EventScript_StageLocked
	special HealPlayerParty
	msgbox SlateportCity_BattleTentLobby_Text_CupRound1, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_STADIUM_LINEAGE_1, SlateportCity_BattleTentLobby_Text_CupRoundWin
	special HealPlayerParty
	msgbox SlateportCity_BattleTentLobby_Text_CupFinal, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_STADIUM_LINEAGE_2, SlateportCity_BattleTentLobby_Text_CupRoundWin
	special HealPlayerParty
	setflag FLAG_STADIUM_CUP_LINEAGE_CLEARED
	msgbox SlateportCity_BattleTentLobby_Text_LineageCleared, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY, 1
	release
	end

SlateportCity_BattleTentLobby_EventScript_ChampionCup::
	specialvar VAR_RESULT, CheckStadiumCircuitGate
	goto_if_lt VAR_RESULT, 4, SlateportCity_BattleTentLobby_EventScript_StageLocked
	special HealPlayerParty
	msgbox SlateportCity_BattleTentLobby_Text_CupRound1, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_STADIUM_CHAMPION_1, SlateportCity_BattleTentLobby_Text_CupRoundWin
	special HealPlayerParty
	msgbox SlateportCity_BattleTentLobby_Text_CupFinal, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_STADIUM_CHAMPION_2, SlateportCity_BattleTentLobby_Text_CupRoundWin
	special HealPlayerParty
	setflag FLAG_STADIUM_CUP_CHAMPION_CLEARED
	msgbox SlateportCity_BattleTentLobby_Text_ChampionCleared, MSGBOX_DEFAULT
	giveitem ITEM_NUGGET, 1
	giveitem ITEM_LEFTOVERS, 1
	release
	end

SlateportCity_BattleTentLobby_EventScript_StageLocked::
	msgbox SlateportCity_BattleTentLobby_Text_StageLocked, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_Text_StageLocked:
	.string "This bracket is locked!\n"
	.string "Need: {STR_VAR_1}.$"

SlateportCity_BattleTentLobby_Text_CupWelcome:
	.string "Welcome to the HOENN STADIUM CUP!\n"
	.string "Pick a bracket for official\l"
	.string "no-item tournament bouts!$"

SlateportCity_BattleTentLobby_Text_AskRookieCup:
	.string "Enter ROOKIE CUP?\n"
	.string "(3v3 · Lv. 24 cap · HEART SCALE)$"

SlateportCity_BattleTentLobby_Text_AskLineageCup:
	.string "Enter LINEAGE CUP?\n"
	.string "(4v4 · Lv. 42 cap · RARE CANDY)$"

SlateportCity_BattleTentLobby_Text_AskChampionCup:
	.string "Enter CHAMPION'S BRACKET?\n"
	.string "(6v6 · Lv. 58 cap · NUGGET/LEFTOVERS)$"

SlateportCity_BattleTentLobby_Text_AskSparring:
	.string "Quick Ranked Sparring?\n"
	.string "(3v3 · Lv. 24-28 · HEART SCALE)$"

SlateportCity_BattleTentLobby_Text_CupDecline:
	.string "Come back anytime to test your\n"
	.string "squad in the Stadium Cup!$"

SlateportCity_BattleTentLobby_Text_CupRound1:
	.string "Semifinal match-ready!\n"
	.string "Step onto the Stadium stage!$"

SlateportCity_BattleTentLobby_Text_CupFinal:
	.string "Your party is healed!\n"
	.string "Now for the Championship Final!$"

SlateportCity_BattleTentLobby_Text_CupRoundWin:
	.string "What a commanding Stadium bout!$"

SlateportCity_BattleTentLobby_Text_CupChampion:
	.string "Bracket cleared! Here is your\n"
	.string "Stadium Cup prize!$"

SlateportCity_BattleTentLobby_Text_RookieCleared:
	.string "BROADCAST: ROOKIE CUP CLEARED!\n"
	.string "Hatch 1 Egg & catch 20 POKéMON\l"
	.string "to unlock ARC 3: GAUNTLET!$"

SlateportCity_BattleTentLobby_Text_LineageCleared:
	.string "BROADCAST: LINEAGE CUP CLEARED!\n"
	.string "Clear FALLARBOR ARENA & catch 35\l"
	.string "to unlock ARC 4: FINALE!$"

SlateportCity_BattleTentLobby_Text_ChampionCleared:
	.string "BROADCAST: CHAMPION CUP CLEARED!\n"
	.string "Dethrone WALLACE at EVER GRANDE\l"
	.string "to seal undisputed Rank No.1!$"

SlateportCity_BattleTentLobby_EventScript_Girl::
	msgbox SlateportCity_BattleTentLobby_Text_Arc2Briefing, MSGBOX_NPC
	end

SlateportCity_BattleTentLobby_Text_Arc2Briefing:
	.string "SCOTT'S MEMO · ARC 2 (LINEAGE):\n"
	.string "SLATEPORT hosts all 3 Stadium Cups!\p"
	.string "Clear ROOKIE CUP, then LINEAGE CUP,\n"
	.string "and aim for CHAMPION'S BRACKET!\l"
	.string "Check the Leaderboard anytime!$"

SlateportCity_BattleTentLobby_EventScript_Woman::
	lock
	faceplayer
	special BufferStadiumLeaderboard
	msgbox SlateportCity_BattleTentLobby_Text_LeaderboardStatus, MSGBOX_DEFAULT
	msgbox SlateportCity_BattleTentLobby_Text_LeaderboardTop10, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_Text_LeaderboardStatus:
	.string "HOENN STADIUM RANKINGS\n"
	.string "Your Rank: No.{STR_VAR_1} ({STR_VAR_2})\l"
	.string "Next Target: {STR_VAR_3}$"

SlateportCity_BattleTentLobby_Text_LeaderboardTop10:
	.string "TOP RANKED TRAINERS:\n"
	.string "No.1 WALLACE  No.2 CHAMP CUP\l"
	.string "No.3 DRAKE    No.5 GLACIA\l"
	.string "No.6 PHOEBE   No.8 SIDNEY\l"
	.string "No.9 WALLY    No.12 LINEAGE CUP\l"
	.string "YOUR RANK: No.{STR_VAR_1} ({STR_VAR_2})$"

SlateportCity_BattleTentLobby_EventScript_RulesBoard::
	lockall
	special ShowStadiumBracketViewer
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_BattleTentLobby_EventScript_CloseStadiumBracket
	waitstate
	call Common_EventScript_StadiumLobbyHubMenu
SlateportCity_BattleTentLobby_EventScript_CloseStadiumBracket:
	releaseall
	end

Common_EventScript_StadiumLobbyHubMenu::
	msgbox StadiumLobby_Text_ViewTickerPrompt, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Common_EventScript_StadiumCircuitTicker
	msgbox StadiumLobby_Text_OpenPrizeShopPrompt, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Common_EventScript_StadiumPrizeShop
	return

Common_EventScript_StadiumCircuitTicker::
	special BufferStadiumCircuitTicker
	msgbox StadiumLobby_Text_CircuitTicker, MSGBOX_DEFAULT
	return

Common_EventScript_StadiumPrizeShop::
	specialvar VAR_RESULT, GetStadiumCircuitStageSpecial
	goto_if_ge VAR_RESULT, 3, Common_EventScript_StadiumPrizeShopStage3
	goto_if_eq VAR_RESULT, 2, Common_EventScript_StadiumPrizeShopStage2
	pokemart StadiumPrizeShop_Stage1
	return

Common_EventScript_StadiumPrizeShopStage2::
	pokemart StadiumPrizeShop_Stage2
	return

Common_EventScript_StadiumPrizeShopStage3::
	pokemart StadiumPrizeShop_Stage3
	return

	.align 2
StadiumPrizeShop_Stage1:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_REPEL
	.2byte ITEM_NONE
	release
	end

	.align 2
StadiumPrizeShop_Stage2:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_ETHER
	.2byte ITEM_EVERSTONE
	.2byte ITEM_MACHO_BRACE
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_REPEL
	.2byte ITEM_NONE
	release
	end

	.align 2
StadiumPrizeShop_Stage3:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_ETHER
	.2byte ITEM_EVERSTONE
	.2byte ITEM_MACHO_BRACE
	.2byte ITEM_PROTEIN
	.2byte ITEM_IRON
	.2byte ITEM_CARBOS
	.2byte ITEM_CALCIUM
	.2byte ITEM_ZINC
	.2byte ITEM_HP_UP
	.2byte ITEM_RARE_CANDY
	.2byte ITEM_NONE
	release
	end

StadiumLobby_Text_ViewTickerPrompt:
	.string "Check live Circuit Ticker?$"

StadiumLobby_Text_OpenPrizeShopPrompt:
	.string "Open Circuit Prize Counter?$"

StadiumLobby_Text_CircuitTicker:
	.string "LIVE CIRCUIT TICKER\n"
	.string "RIVAL: {STR_VAR_1}\l"
	.string "WALLY: {STR_VAR_2}\l"
	.string "WALLACE: {STR_VAR_3}$"

SlateportCity_BattleTentLobby_EventScript_ReadRulesBoard::
	message BattleFrontier_BattleFactoryLobby_Text_ReadWhichHeading
	waitmessage
	multichoice 17, 0, MULTI_SLATEPORT_TENT_RULES, FALSE
	switch VAR_RESULT
	case 0, SlateportCity_BattleTentLobby_EventScript_RulesBasics
	case 1, SlateportCity_BattleTentLobby_EventScript_RulesSwapPartner
	case 2, SlateportCity_BattleTentLobby_EventScript_RulesSwapNumber
	case 3, SlateportCity_BattleTentLobby_EventScript_RulesSwapNotes
	case 4, SlateportCity_BattleTentLobby_EventScript_RulesMons
	case 5, SlateportCity_BattleTentLobby_EventScript_ExitRules
	case MULTI_B_PRESSED, SlateportCity_BattleTentLobby_EventScript_ExitRules
	end

SlateportCity_BattleTentLobby_EventScript_RulesBasics::
	msgbox SlateportCity_BattleTentLobby_Text_ExplainBasicRules, MSGBOX_DEFAULT
	goto SlateportCity_BattleTentLobby_EventScript_ReadRulesBoard
	end

SlateportCity_BattleTentLobby_EventScript_RulesSwapPartner::
	msgbox SlateportCity_BattleTentLobby_Text_ExplainSwapPartnerRules, MSGBOX_DEFAULT
	goto SlateportCity_BattleTentLobby_EventScript_ReadRulesBoard
	end

SlateportCity_BattleTentLobby_EventScript_RulesSwapNumber::
	msgbox SlateportCity_BattleTentLobby_Text_ExplainSwapNumberRules, MSGBOX_DEFAULT
	goto SlateportCity_BattleTentLobby_EventScript_ReadRulesBoard
	end

SlateportCity_BattleTentLobby_EventScript_RulesSwapNotes::
	msgbox SlateportCity_BattleTentLobby_Text_ExplainSwapNotes, MSGBOX_DEFAULT
	goto SlateportCity_BattleTentLobby_EventScript_ReadRulesBoard
	end

SlateportCity_BattleTentLobby_EventScript_RulesMons::
	msgbox SlateportCity_BattleTentLobby_Text_ExplainMonRules, MSGBOX_DEFAULT
	goto SlateportCity_BattleTentLobby_EventScript_ReadRulesBoard
	end

SlateportCity_BattleTentLobby_EventScript_ExitRules::
	releaseall
	end

SlateportCity_BattleTentLobby_Text_CouldntFindMonForMe:
	.string "So, like, I couldn't find myself any\n"
	.string "POKéMON that were, like, for me.\p"
	.string "So, I figured, like, hey, I should file\n"
	.string "a complaint to the guy there?\p"
	.string "And he wouldn't hear me out, like, hey!\n"
	.string "So, like, total bummer, man!\p"
	.string "Hey, like, you! Zip it, you know?\n"
	.string "Just, you know, take this!$"

SlateportCity_BattleTentLobby_Text_ExplainTorment:
	.string "That's, like, TM41, you know?\n"
	.string "Hey, it's TORMENT, you hearing me?\p"
	.string "Like, it won't let the other guy\n"
	.string "use the same move twice in a row, see?\p"
	.string "Hey, now, you listen here, like,\n"
	.string "I'm not laying a torment on you!$"

SlateportCity_BattleTentLobby_Text_IllTryUsingBugMons:
	.string "I don't really like BUG POKéMON,\n"
	.string "but maybe I'll try using some for\l"
	.string "a change of pace.\p"
	.string "Who knows, I might even get to like\n"
	.string "them!$"

SlateportCity_BattleTentLobby_Text_BattleEvenWithoutToughMons:
	.string "You can battle all you want here even\n"
	.string "if you don't have any tough POKéMON.$"

SlateportCity_BattleTentLobby_Text_NiceIfMoreSelection:
	.string "Wouldn't it be nice if they had more of\n"
	.string "a selection?$"

