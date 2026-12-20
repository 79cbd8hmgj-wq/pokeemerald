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
	goto_if_unset FLAG_STADIUM_HUB_OPENING_DONE, SlateportCity_BattleTentLobby_EventScript_HubOpeningCutscene
	frontier_getstatus
	end

SlateportCity_BattleTentLobby_EventScript_HubOpeningCutscene::
	lockall
	turnobject LOCALID_PLAYER, DIR_NORTH
	setflag FLAG_STADIUM_HUB_OPENING_DONE
	msgbox SlateportCity_BattleTentLobby_Text_WildCardWelcome, MSGBOX_DEFAULT
	goto_if_unset FLAG_SYS_POKEMON_GET, SlateportCity_BattleTentLobby_EventScript_HubDraftFlow
	releaseall
	end

SlateportCity_BattleTentLobby_EventScript_HubDraftFlow::
	closemessage
	special ShowStadiumDraftBoard
	goto_if_eq VAR_RESULT, 36, SlateportCity_BattleTentLobby_EventScript_HubDraftCancelled
	waitstate
	goto_if_eq VAR_RESULT, 36, SlateportCity_BattleTentLobby_EventScript_HubDraftCancelled
	playfanfare MUS_OBTAIN_ITEM
	message SlateportCity_BattleTentLobby_Text_HubDraftRegistered
	waitmessage
	waitfanfare
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	giveitem ITEM_POKE_BALL, 5
	call_if_unset FLAG_RECEIVED_BIKE, SlateportCity_BattleTentLobby_EventScript_GrantEarlyBike
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	setflag FLAG_HIDE_ROUTE_101_ZIGZAGOON
	clearflag FLAG_HIDE_ROUTE_101_BOY
	setflag FLAG_ADVENTURE_STARTED
	setvar VAR_ROUTE101_STATE, 3
	setvar VAR_BIRCH_LAB_STATE, 5
	setvar VAR_LITTLEROOT_TOWN_STATE, 3
	setvar VAR_OLDALE_TOWN_STATE, 1
	setvar VAR_LITTLEROOT_RIVAL_STATE, 4
	msgbox SlateportCity_BattleTentLobby_Text_HubScrimmagePrompt, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, SlateportCity_BattleTentLobby_EventScript_HubScrimmage
	msgbox SlateportCity_BattleTentLobby_Text_HubCharterUnlocked, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_BattleTentLobby_EventScript_GrantEarlyBike::
	msgbox SlateportCity_BattleTentLobby_Text_EarlyMachBike, MSGBOX_DEFAULT
	giveitem ITEM_MACH_BIKE
	setflag FLAG_RECEIVED_BIKE
	return

SlateportCity_BattleTentLobby_EventScript_GrantEarlyBikeQuiet::
	additem ITEM_MACH_BIKE
	setflag FLAG_RECEIVED_BIKE
	return

SlateportCity_BattleTentLobby_Text_EarlyMachBike:
	.string "Take this MACH BIKE to roll fast!$"

SlateportCity_BattleTentLobby_EventScript_HubDraftCancelled::
	msgbox SlateportCity_BattleTentLobby_Text_HubDraftLater, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_BattleTentLobby_EventScript_HubScrimmage::
	setflag FLAG_STADIUM_LAB_SCRIMMAGE_DONE
	trainerbattle_no_intro TRAINER_STADIUM_LAB_AIDE, SlateportCity_BattleTentLobby_Text_HubScrimmageDefeat
	special HealPlayerParty
	goto_if_eq VAR_RESULT, 1, SlateportCity_BattleTentLobby_EventScript_HubScrimmageWin
	msgbox SlateportCity_BattleTentLobby_Text_HubScrimmageLoss, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 3
	return

SlateportCity_BattleTentLobby_EventScript_HubScrimmageWin::
	msgbox SlateportCity_BattleTentLobby_Text_HubScrimmageWin, MSGBOX_DEFAULT
	giveitem ITEM_POTION, 1
	giveitem ITEM_POKE_BALL, 5
	return

SlateportCity_BattleTentLobby_Text_WildCardWelcome:
	.string "HOST: Welcome to the Drome, No.100!\n"
	.string "Port to HOENN to scout partners.\p"
	.string "Draft your Lv.5 ace right now!$"

SlateportCity_BattleTentLobby_Text_HubDraftRegistered:
	.string "DRAFTED! {STR_VAR_1} locked in\n"
	.string "for Rank No.100!$"

SlateportCity_BattleTentLobby_Text_HubDraftLater:
	.string "HOST: Check the Rules Board anytime\n"
	.string "to open the 36-Pick Draft Desk!$"

SlateportCity_BattleTentLobby_Text_HubScrimmagePrompt:
	.string "Run an optional 1v1 exhibition\n"
	.string "scrimmage right now?$"

SlateportCity_BattleTentLobby_Text_HubScrimmageDefeat:
	.string "WHOA! What a Wild-Card debut!$"

SlateportCity_BattleTentLobby_Text_HubScrimmageWin:
	.string "HOST: Winning debut! Team healed.\n"
	.string "Bonus gear incoming!$"

SlateportCity_BattleTentLobby_Text_HubScrimmageLoss:
	.string "HOST: Great hustle! Team healed.\n"
	.string "Take 3 POKE BALLS to scout!$"

SlateportCity_BattleTentLobby_Text_HubCharterUnlocked:
	.string "PORT CONSOLE UNLOCKED!\n"
	.string "Check the Rules Board to Port to\l"
	.string "HOENN or Arenas anytime!$"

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
	msgbox SlateportCity_BattleTentLobby_Text_AskRookieCup, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SlateportCity_BattleTentLobby_EventScript_RookieCup
	msgbox SlateportCity_BattleTentLobby_Text_AskMidtierCup, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SlateportCity_BattleTentLobby_EventScript_MidtierCup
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
	msgbox SlateportCity_BattleTentLobby_Text_AskExhibitionBlitz, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SlateportCity_BattleTentLobby_EventScript_StartBlitzSpar
	msgbox SlateportCity_BattleTentLobby_Text_AskExhibitionDoubles, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SlateportCity_BattleTentLobby_EventScript_StartDoublesSpar
	release
	end

SlateportCity_BattleTentLobby_EventScript_StartBlitzSpar::
	setvar VAR_STADIUM_TOURNAMENT_BRACKET, 5
	warp MAP_SLATEPORT_CITY_BATTLE_TENT_BATTLE_ROOM, 4, 8
	waitstate
	release
	end

SlateportCity_BattleTentLobby_EventScript_StartDoublesSpar::
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, SlateportCity_BattleTentLobby_EventScript_NeedTwoMons
	setvar VAR_STADIUM_TOURNAMENT_BRACKET, 6
	warp MAP_SLATEPORT_CITY_BATTLE_TENT_BATTLE_ROOM, 4, 8
	waitstate
	release
	end

SlateportCity_BattleTentLobby_Text_AskExhibitionBlitz:
	.string "Exhibition: 1v1 Blitz Spar?\n"
	.string "(Scaled · Bag OK · HEART SCALE)$"

SlateportCity_BattleTentLobby_Text_AskExhibitionDoubles:
	.string "Exhibition: 2v2 Doubles Spar?\n"
	.string "(Scaled · Bag OK · HEART SCALE)$"

SlateportCity_BattleTentLobby_EventScript_MidtierCup::
	specialvar VAR_RESULT, CheckStadiumCircuitGate
	goto_if_lt VAR_RESULT, 2, SlateportCity_BattleTentLobby_EventScript_StageLocked
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, SlateportCity_BattleTentLobby_EventScript_NeedTwoMons
	setvar VAR_STADIUM_TOURNAMENT_BRACKET, 2
	warp MAP_SLATEPORT_CITY_BATTLE_TENT_BATTLE_ROOM, 4, 8
	waitstate
	release
	end

SlateportCity_BattleTentLobby_EventScript_NeedTwoMons::
	msgbox SlateportCity_BattleTentLobby_Text_NeedTwoMons, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_Text_NeedTwoMons:
	.string "DOUBLES BRACKET: Bring 2+ partners!$"

SlateportCity_BattleTentLobby_EventScript_RookieCup::
	specialvar VAR_RESULT, CheckStadiumCircuitGate
	goto_if_lt VAR_RESULT, 2, SlateportCity_BattleTentLobby_EventScript_StageLocked
	setvar VAR_STADIUM_TOURNAMENT_BRACKET, 1
	warp MAP_SLATEPORT_CITY_BATTLE_TENT_BATTLE_ROOM, 4, 8
	waitstate
	release
	end

SlateportCity_BattleTentLobby_EventScript_LineageCup::
	specialvar VAR_RESULT, CheckStadiumCircuitGate
	goto_if_lt VAR_RESULT, 3, SlateportCity_BattleTentLobby_EventScript_StageLocked
	setvar VAR_STADIUM_TOURNAMENT_BRACKET, 3
	warp MAP_SLATEPORT_CITY_BATTLE_TENT_BATTLE_ROOM, 4, 8
	waitstate
	release
	end

SlateportCity_BattleTentLobby_EventScript_ChampionCup::
	specialvar VAR_RESULT, CheckStadiumCircuitGate
	goto_if_lt VAR_RESULT, 4, SlateportCity_BattleTentLobby_EventScript_StageLocked
	setvar VAR_STADIUM_TOURNAMENT_BRACKET, 4
	warp MAP_SLATEPORT_CITY_BATTLE_TENT_BATTLE_ROOM, 4, 8
	waitstate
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
	.string "(3v3 Rec: Lv.22+ · HEART SCALE)$"

SlateportCity_BattleTentLobby_Text_AskLineageCup:
	.string "Enter LINEAGE CUP?\n"
	.string "(4v4 Rec: Lv.40+ · RARE CANDY)$"

SlateportCity_BattleTentLobby_Text_AskChampionCup:
	.string "Enter CHAMPION'S BRACKET?\n"
	.string "(6v6 Rec: Lv.55+ · LEFTOVERS)$"

SlateportCity_BattleTentLobby_Text_AskSparring:
	.string "Quick Ranked Sparring?\n"
	.string "(3v3 Rec: Lv.10+ · HEART SCALE)$"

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
	.string "ARC 3: GAUNTLET is now open!\l"
	.string "Port to HOENN for bonus bounties!$"

SlateportCity_BattleTentLobby_Text_LineageCleared:
	.string "BROADCAST: LINEAGE CUP CLEARED!\n"
	.string "Clear FALLARBOR ARENA to unlock\l"
	.string "ARC 4: FINALE!$"

SlateportCity_BattleTentLobby_Text_ChampionCleared:
	.string "BROADCAST: CHAMPION CUP CLEARED!\n"
	.string "Dethrone WALLACE at EVER GRANDE\l"
	.string "to seal undisputed Rank No.1!$"

SlateportCity_BattleTentLobby_Text_AskMidtierCup:
	.string "Enter MID-TIER BRACKET?\n"
	.string "(3v3 Rec: Lv.30+ · HYPER POTION)$"

SlateportCity_BattleTentLobby_Text_MidtierDefeat:
	.string "MAY: Nice read! You're Drome-ready!$"

SlateportCity_BattleTentLobby_Text_MidtierWin:
	.string "MAY: Big win! Take this recovery\n"
	.string "gear for your climb to No.1!$"

SlateportCity_BattleTentLobby_EventScript_Girl::
	lock
	faceplayer
	goto_if_set FLAG_SYS_GAME_CLEAR, SlateportCity_BattleTentLobby_EventScript_DropInChamp
	goto_if_set FLAG_BADGE06_GET, SlateportCity_BattleTentLobby_EventScript_DropInWally
	goto_if_set FLAG_BADGE03_GET, SlateportCity_BattleTentLobby_EventScript_DropInRivalMid
	msgbox SlateportCity_BattleTentLobby_Text_Arc2Briefing, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_DropInRivalMid::
	msgbox SlateportCity_BattleTentLobby_Text_RivalDropIn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SlateportCity_BattleTentLobby_EventScript_MidtierCup
	release
	end

SlateportCity_BattleTentLobby_EventScript_DropInWally::
	msgbox SlateportCity_BattleTentLobby_Text_WallyDropIn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SlateportCity_BattleTentLobby_EventScript_MidtierCup
	release
	end

SlateportCity_BattleTentLobby_EventScript_DropInChamp::
	msgbox SlateportCity_BattleTentLobby_Text_ChampDropIn, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_Text_RivalDropIn:
	.string "RIVAL DROP-IN (MAY): Hey, Wild-Card!\n"
	.string "The crowd wants a Lv.30+ exhibition!\l"
	.string "Want a 3v3 showcase right now?$"

SlateportCity_BattleTentLobby_Text_WallyDropIn:
	.string "WALLY DROP-IN: I'm climbing to No.9\n"
	.string "for the Finale! Want a quick\l"
	.string "Lv.30+ Drome warmup bout?$"

SlateportCity_BattleTentLobby_Text_ChampDropIn:
	.string "RIVAL & WALLY: You're the headline\n"
	.string "of the Drome! Claim the No.1 Charter!$"

SlateportCity_BattleTentLobby_Text_Arc2Briefing:
	.string "SCOTT'S MEMO - DROME HUB:\n"
	.string "Start with Lv.10+ Sparring, then\l"
	.string "climb Rookie, Mid-Tier & Lineage!\p"
	.string "Port to HOENN anytime to scout new\n"
	.string "partners for the stage!$"

SlateportCity_BattleTentLobby_EventScript_Woman::
	lock
	faceplayer
	special BufferStadiumLeaderboard
	msgbox SlateportCity_BattleTentLobby_Text_LeaderboardStatus, MSGBOX_DEFAULT
	msgbox SlateportCity_BattleTentLobby_Text_LeaderboardTop10, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_HealNurse::
	lock
	faceplayer
	call_if_unset FLAG_RECEIVED_BIKE, SlateportCity_BattleTentLobby_EventScript_GrantEarlyBikeQuiet
	playse SE_USE_ITEM
	special HealPlayerParty
	msgbox SlateportCity_BattleTentLobby_Text_HealPrepDone, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_PCTerminal::
	goto EventScript_PC
	end

SlateportCity_BattleTentLobby_EventScript_Cameraman::
	lock
	faceplayer
	specialvar VAR_RESULT, CheckStadiumCircuitGate
	goto_if_ge VAR_RESULT, 4, SlateportCity_BattleTentLobby_EventScript_CamStage4
	goto_if_eq VAR_RESULT, 3, SlateportCity_BattleTentLobby_EventScript_CamStage3
	goto_if_eq VAR_RESULT, 2, SlateportCity_BattleTentLobby_EventScript_CamStage2
	msgbox SlateportCity_BattleTentLobby_Text_CamStage1, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_CamStage2::
	msgbox SlateportCity_BattleTentLobby_Text_CamStage2, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_CamStage3::
	msgbox SlateportCity_BattleTentLobby_Text_CamStage3, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_CamStage4::
	msgbox SlateportCity_BattleTentLobby_Text_CamStage4, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_HotSectorReporter::
	lock
	faceplayer
	special BufferStadiumLeaderboard
	msgbox SlateportCity_BattleTentLobby_Text_ReporterTicker, MSGBOX_DEFAULT
	specialvar VAR_RESULT, CheckStadiumCircuitGate
	goto_if_ge VAR_RESULT, 4, SlateportCity_BattleTentLobby_EventScript_HotStage4
	goto_if_eq VAR_RESULT, 3, SlateportCity_BattleTentLobby_EventScript_HotStage3
	goto_if_eq VAR_RESULT, 2, SlateportCity_BattleTentLobby_EventScript_HotStage2
	msgbox SlateportCity_BattleTentLobby_Text_HotStage1, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_HotStage2::
	msgbox SlateportCity_BattleTentLobby_Text_HotStage2, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_HotStage3::
	msgbox SlateportCity_BattleTentLobby_Text_HotStage3, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_HotStage4::
	msgbox SlateportCity_BattleTentLobby_Text_HotStage4, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_PerimScout::
	lock
	faceplayer
	specialvar VAR_RESULT, CheckStadiumCircuitGate
	goto_if_ge VAR_RESULT, 3, SlateportCity_BattleTentLobby_EventScript_ScoutLate
	goto_if_eq VAR_RESULT, 2, SlateportCity_BattleTentLobby_EventScript_ScoutMid
	msgbox SlateportCity_BattleTentLobby_Text_ScoutEarly, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_ScoutMid::
	msgbox SlateportCity_BattleTentLobby_Text_ScoutMid, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_ScoutLate::
	msgbox SlateportCity_BattleTentLobby_Text_ScoutLate, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_Contender::
	lock
	faceplayer
	specialvar VAR_RESULT, CheckStadiumCircuitGate
	goto_if_ge VAR_RESULT, 4, SlateportCity_BattleTentLobby_EventScript_ContenderStage4
	goto_if_eq VAR_RESULT, 3, SlateportCity_BattleTentLobby_EventScript_ContenderStage3
	goto_if_eq VAR_RESULT, 2, SlateportCity_BattleTentLobby_EventScript_ContenderStage2
	msgbox SlateportCity_BattleTentLobby_Text_ContenderStage1, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_ContenderStage2::
	msgbox SlateportCity_BattleTentLobby_Text_ContenderStage2, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_ContenderStage3::
	msgbox SlateportCity_BattleTentLobby_Text_ContenderStage3, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_EventScript_ContenderStage4::
	msgbox SlateportCity_BattleTentLobby_Text_ContenderStage4, MSGBOX_DEFAULT
	release
	end

SlateportCity_BattleTentLobby_Text_HealPrepAsk:
	.string "PREP STATION: Heal your party now?$"

SlateportCity_BattleTentLobby_Text_HealPrepDone:
	.string "All healed and stage-ready!\n"
	.string "Go light up the Drome!$"

SlateportCity_BattleTentLobby_Text_HealNursePCAsk:
	.string "Open PC Storage to swap partners?$"

SlateportCity_BattleTentLobby_Text_CamStage1:
	.string "CAMERAMAN: Rolling on the No.100\n"
	.string "Wild-Card! Give us a good shot!$"

SlateportCity_BattleTentLobby_Text_CamStage2:
	.string "CAMERAMAN: Your Rookie Cup win\n"
	.string "spiked our broadcast ratings!$"

SlateportCity_BattleTentLobby_Text_CamStage3:
	.string "CAMERAMAN: Everyone's tuned in for\n"
	.string "your climb to the No.1 Charter!$"

SlateportCity_BattleTentLobby_Text_CamStage4:
	.string "CAMERAMAN: Drome headliner coming\n"
	.string "through! Cameras locked on you!$"

SlateportCity_BattleTentLobby_Text_ReporterTicker:
	.string "HOT SECTOR MONITOR LIVE\n"
	.string "Rank: No.{STR_VAR_1} ({STR_VAR_2})\l"
	.string "Next: {STR_VAR_3}$"

SlateportCity_BattleTentLobby_Text_HotStage1:
	.string "TIP: ROUTE 101-103 hold early\n"
	.string "EEVEE, RALTS, MAREEP & POLIWAG!$"

SlateportCity_BattleTentLobby_Text_HotStage2:
	.string "TIP: ROUTE 110 shines with Electric\n"
	.string "scouts; ROUTE 111 holds CUBONE!$"

SlateportCity_BattleTentLobby_Text_HotStage3:
	.string "TIP: Surf ROUTE 122/123 for rare\n"
	.string "LAPRAS & DRATINI (Lv.28-33)!$"

SlateportCity_BattleTentLobby_Text_HotStage4:
	.string "TIP: SEAFLOOR CAVERN & DESERT\n"
	.string "UNDERPASS hide rare 5% cameos!$"

SlateportCity_BattleTentLobby_Text_ScoutEarly:
	.string "SCOUT: Port to ROUTE 101 or RUSTURF\n"
	.string "for fresh early-game partners!$"

SlateportCity_BattleTentLobby_Text_ScoutMid:
	.string "SCOUT: Try ROUTE 113 for SKARMORY\n"
	.string "or ROUTE 122/123 Surf scouts!$"

SlateportCity_BattleTentLobby_Text_ScoutLate:
	.string "SCOUT: Deep Perim caves hold rare\n"
	.string "MINDGAR, FROSTPERT & IRONLEM!$"

SlateportCity_BattleTentLobby_Text_ContenderStage1:
	.string "CONTENDER: An unseeded Wild-Card?\n"
	.string "Prove it on the Sparring stage!$"

SlateportCity_BattleTentLobby_Text_ContenderStage2:
	.string "CONTENDER: Buzz is huge after your\n"
	.string "Rookie Cup & Mid-Tier run!$"

SlateportCity_BattleTentLobby_Text_ContenderStage3:
	.string "CONTENDER: You're actually shaking\n"
	.string "up WALLACE's No.1 Charter!$"

SlateportCity_BattleTentLobby_Text_ContenderStage4:
	.string "CONTENDER: The whole Drome chants\n"
	.string "your name! Undisputed legend!$"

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
	goto_if_unset FLAG_SYS_POKEMON_GET, SlateportCity_BattleTentLobby_EventScript_HubDraftFlow
	msgbox StadiumLobby_Text_OpenCharterPrompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Common_EventScript_StadiumCharterDesk
	msgbox StadiumLobby_Text_OpenPrizeShopPrompt, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Common_EventScript_StadiumPrizeShop
	msgbox StadiumLobby_Text_OpenBountiesPrompt, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Common_EventScript_PerimBounties
	msgbox StadiumLobby_Text_ViewTickerPrompt, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Common_EventScript_StadiumCircuitTicker
	return

Common_EventScript_StadiumCharterDesk::
	closemessage
	special ShowStadiumCharterMenu
	goto_if_eq VAR_RESULT, 255, Common_EventScript_StadiumCharterCancelled
	waitstate
	switch VAR_RESULT
	case 0, Common_EventScript_CharterRoute101
	case 1, Common_EventScript_CharterRoute117
	case 2, Common_EventScript_CharterBirchLab
	case 3, Common_EventScript_CharterRustboro
	case 4, Common_EventScript_CharterVerdanturf
	case 5, Common_EventScript_CharterSlateport
	case 6, Common_EventScript_CharterDewford
	case 7, Common_EventScript_CharterMauville
	case 8, Common_EventScript_CharterFallarbor
	case 9, Common_EventScript_CharterLavaridge
	case 10, Common_EventScript_CharterPetalburg
	case 11, Common_EventScript_CharterFortree
	case 12, Common_EventScript_CharterMossdeep
	case 13, Common_EventScript_CharterSootopolis
	case 14, Common_EventScript_CharterEverGrande
Common_EventScript_StadiumCharterCancelled::
	return

Common_EventScript_CharterRoute101::
	warpsilent MAP_ROUTE101, 10, 18
	waitstate
	return

Common_EventScript_CharterRoute117::
	warpsilent MAP_ROUTE117, 51, 6
	waitstate
	return

Common_EventScript_CharterBirchLab::
	warpsilent MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 11
	waitstate
	return

Common_EventScript_CharterRustboro::
	warpsilent MAP_RUSTBORO_CITY, 27, 20
	waitstate
	return

Common_EventScript_CharterVerdanturf::
	warpsilent MAP_VERDANTURF_TOWN_BATTLE_TENT_LOBBY, 6, 8
	waitstate
	return

Common_EventScript_CharterSlateport::
	warpsilent MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY, 6, 8
	waitstate
	return

Common_EventScript_CharterDewford::
	warpsilent MAP_DEWFORD_TOWN, 3, 4
	waitstate
	return

Common_EventScript_CharterMauville::
	warpsilent MAP_MAUVILLE_CITY, 8, 8
	waitstate
	return

Common_EventScript_CharterFallarbor::
	warpsilent MAP_FALLARBOR_TOWN_BATTLE_TENT_LOBBY, 6, 8
	waitstate
	return

Common_EventScript_CharterLavaridge::
	warpsilent MAP_LAVARIDGE_TOWN, 12, 16
	waitstate
	return

Common_EventScript_CharterPetalburg::
	warpsilent MAP_PETALBURG_CITY, 10, 20
	waitstate
	return

Common_EventScript_CharterFortree::
	warpsilent MAP_FORTREE_CITY, 5, 7
	waitstate
	return

Common_EventScript_CharterMossdeep::
	warpsilent MAP_MOSSDEEP_CITY, 28, 10
	waitstate
	return

Common_EventScript_CharterSootopolis::
	warpsilent MAP_SOOTOPOLIS_CITY, 43, 32
	waitstate
	return

Common_EventScript_CharterEverGrande::
	warpsilent MAP_EVER_GRANDE_CITY, 18, 6
	waitstate
	return

StadiumLobby_Text_OpenCharterPrompt:
	.string "Open Port Console (Drome/HOENN)?$"

Common_EventScript_StadiumCircuitTicker::
	special BufferStadiumCircuitTicker
	msgbox StadiumLobby_Text_CircuitTicker, MSGBOX_DEFAULT
	return

Common_EventScript_StadiumPrizeShop::
	msgbox StadiumLobby_Text_BuildRelearnerPrompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Common_EventScript_DromeMoveRelearner
	msgbox StadiumLobby_Text_BuildDeleterPrompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Common_EventScript_DromeMoveDeleter
	msgbox StadiumLobby_Text_BuildFastPrepPrompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Common_EventScript_DromeFastPrep
	msgbox StadiumLobby_Text_BuildMartPrompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Common_EventScript_DromeGearMart
	return

Common_EventScript_DromeMoveRelearner::
	checkitem ITEM_HEART_SCALE, 1
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_DromeRelearnerUseScale
	checkmoney 1000
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeNotEnoughFunds
	setvar VAR_TEMP_2, 2
	goto Common_EventScript_DromeRelearnerChooseMon

Common_EventScript_DromeRelearnerUseScale::
	setvar VAR_TEMP_2, 1
	goto Common_EventScript_DromeRelearnerChooseMon

Common_EventScript_DromeRelearnerChooseMon::
	msgbox StadiumLobby_Text_PickMonToTutor, MSGBOX_DEFAULT
	special ChooseMonForMoveRelearner
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, Common_EventScript_DromeCancel
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_DromeRelearnerEgg
	goto_if_eq VAR_0x8005, 0, Common_EventScript_DromeRelearnerNoMoves
	special TeachMoveRelearnerMove
	goto_if_eq VAR_0x8004, 0, Common_EventScript_DromeRelearnerChooseMon
	goto_if_eq VAR_TEMP_2, 1, Common_EventScript_DromeRelearnerPayScale
	removemoney 1000
	msgbox StadiumLobby_Text_PaidRelearnerCash, MSGBOX_DEFAULT
	return

Common_EventScript_DromeRelearnerPayScale::
	removeitem ITEM_HEART_SCALE, 1
	msgbox StadiumLobby_Text_PaidRelearnerScale, MSGBOX_DEFAULT
	return

Common_EventScript_DromeRelearnerEgg::
	msgbox StadiumLobby_Text_CantEditEgg, MSGBOX_DEFAULT
	goto Common_EventScript_DromeRelearnerChooseMon

Common_EventScript_DromeRelearnerNoMoves::
	msgbox StadiumLobby_Text_NoMovesToLearn, MSGBOX_DEFAULT
	goto Common_EventScript_DromeRelearnerChooseMon

Common_EventScript_DromeMoveDeleter::
	msgbox StadiumLobby_Text_PickMonToForget, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, Common_EventScript_DromeCancel
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_DromeDeleterEgg
	special GetNumMovesSelectedMonHas
	goto_if_eq VAR_RESULT, 1, Common_EventScript_DromeDeleterOneMove
	fadescreen FADE_TO_BLACK
	special MoveDeleterChooseMoveToForget
	fadescreen FADE_FROM_BLACK
	goto_if_eq VAR_0x8005, MAX_MON_MOVES, Common_EventScript_DromeMoveDeleter
	special BufferMoveDeleterNicknameAndMove
	msgbox StadiumLobby_Text_ConfirmForget, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Common_EventScript_DromeCancel
	special IsLastMonThatKnowsSurf
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_DromeCantForgetSurf
	special MoveDeleterForgetMove
	playfanfare MUS_MOVE_DELETED
	waitfanfare
	msgbox StadiumLobby_Text_MoveDeletedDone, MSGBOX_DEFAULT
	return

Common_EventScript_DromeDeleterEgg::
	msgbox StadiumLobby_Text_CantEditEgg, MSGBOX_DEFAULT
	return

Common_EventScript_DromeDeleterOneMove::
	msgbox StadiumLobby_Text_OnlyOneMove, MSGBOX_DEFAULT
	return

Common_EventScript_DromeCantForgetSurf::
	msgbox StadiumLobby_Text_CantForgetSurf, MSGBOX_DEFAULT
	return

Common_EventScript_DromeFastPrep::
	checkitem ITEM_EXP_SHARE, 1
	call_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeOfferExpShare
	msgbox StadiumLobby_Text_BuyCandy1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Common_EventScript_DromeBuyCandy1
	msgbox StadiumLobby_Text_BuyCandy5, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Common_EventScript_DromeBuyCandy5
	msgbox StadiumLobby_Text_BuyMoonStone, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Common_EventScript_DromeBuyMoonStone
	return

Common_EventScript_DromeOfferExpShare::
	msgbox StadiumLobby_Text_BuyExpShare, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Common_EventScript_DromeCancel
	checkmoney 5000
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeNotEnoughFunds
	checkitemspace ITEM_EXP_SHARE, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	removemoney 5000
	giveitem ITEM_EXP_SHARE, 1
	return

Common_EventScript_DromeBuyCandy1::
	checkmoney 2000
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeNotEnoughFunds
	checkitemspace ITEM_RARE_CANDY, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	removemoney 2000
	giveitem ITEM_RARE_CANDY, 1
	return

Common_EventScript_DromeBuyCandy5::
	checkmoney 9000
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeNotEnoughFunds
	checkitemspace ITEM_RARE_CANDY, 5
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	removemoney 9000
	giveitem ITEM_RARE_CANDY, 5
	return

Common_EventScript_DromeBuyMoonStone::
	checkmoney 2500
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeNotEnoughFunds
	checkitemspace ITEM_MOON_STONE, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	removemoney 2500
	giveitem ITEM_MOON_STONE, 1
	return

Common_EventScript_DromeNotEnoughFunds::
	msgbox StadiumLobby_Text_NotEnoughFunds, MSGBOX_DEFAULT
	return

Common_EventScript_DromeBagFull::
	msgbox StadiumLobby_Text_BagFull, MSGBOX_DEFAULT
	return

Common_EventScript_DromeCancel::
	return

Common_EventScript_DromeGearMart::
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
	.2byte ITEM_SITRUS_BERRY
	.2byte ITEM_LUM_BERRY
	.2byte ITEM_CHESTO_BERRY
	.2byte ITEM_QUICK_CLAW
	.2byte ITEM_BRIGHT_POWDER
	.2byte ITEM_FIRE_STONE
	.2byte ITEM_WATER_STONE
	.2byte ITEM_THUNDER_STONE
	.2byte ITEM_LEAF_STONE
	.2byte ITEM_SUN_STONE
	.2byte ITEM_TM43
	.2byte ITEM_TM31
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
	.2byte ITEM_SITRUS_BERRY
	.2byte ITEM_LUM_BERRY
	.2byte ITEM_SHELL_BELL
	.2byte ITEM_SCOPE_LENS
	.2byte ITEM_FOCUS_BAND
	.2byte ITEM_WHITE_HERB
	.2byte ITEM_MENTAL_HERB
	.2byte ITEM_HP_UP
	.2byte ITEM_PROTEIN
	.2byte ITEM_IRON
	.2byte ITEM_CALCIUM
	.2byte ITEM_ZINC
	.2byte ITEM_CARBOS
	.2byte ITEM_TM43
	.2byte ITEM_TM31
	.2byte ITEM_TM40
	.2byte ITEM_TM44
	.2byte ITEM_TM36
	.2byte ITEM_NONE
	release
	end

	.align 2
StadiumPrizeShop_Stage3:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_ETHER
	.2byte ITEM_EVERSTONE
	.2byte ITEM_MACHO_BRACE
	.2byte ITEM_HP_UP
	.2byte ITEM_PROTEIN
	.2byte ITEM_IRON
	.2byte ITEM_CALCIUM
	.2byte ITEM_ZINC
	.2byte ITEM_CARBOS
	.2byte ITEM_LEFTOVERS
	.2byte ITEM_CHOICE_BAND
	.2byte ITEM_KINGS_ROCK
	.2byte ITEM_SHELL_BELL
	.2byte ITEM_SCOPE_LENS
	.2byte ITEM_FOCUS_BAND
	.2byte ITEM_WHITE_HERB
	.2byte ITEM_MENTAL_HERB
	.2byte ITEM_TM06
	.2byte ITEM_TM13
	.2byte ITEM_TM24
	.2byte ITEM_TM26
	.2byte ITEM_TM29
	.2byte ITEM_TM30
	.2byte ITEM_TM31
	.2byte ITEM_TM35
	.2byte ITEM_TM36
	.2byte ITEM_TM40
	.2byte ITEM_TM43
	.2byte ITEM_TM44
	.2byte ITEM_NONE
	release
	end

StadiumLobby_Text_ViewTickerPrompt:
	.string "Check live Circuit Ticker?$"

StadiumLobby_Text_OpenPrizeShopPrompt:
	.string "Open Drome Build Counter?$"

StadiumLobby_Text_BuildRelearnerPrompt:
	.string "Move Relearner (1 Scale or 1000)?$"

StadiumLobby_Text_BuildDeleterPrompt:
	.string "Move Deleter (Free)?$"

StadiumLobby_Text_BuildFastPrepPrompt:
	.string "Fast Prep (ExpShare/Candy/Stone)?$"

StadiumLobby_Text_BuildMartPrompt:
	.string "Open Gear & TM Mart?$"

StadiumLobby_Text_PickMonToTutor:
	.string "Pick a partner to tutor.$"

StadiumLobby_Text_PaidRelearnerScale:
	.string "Used 1 HEART SCALE. Move taught!$"

StadiumLobby_Text_PaidRelearnerCash:
	.string "Paid 1000. Move taught!$"

StadiumLobby_Text_NoMovesToLearn:
	.string "No past moves to relearn.$"

StadiumLobby_Text_PickMonToForget:
	.string "Pick a partner to forget a move.$"

StadiumLobby_Text_ConfirmForget:
	.string "Forget {STR_VAR_1}'s {STR_VAR_2}?$"

StadiumLobby_Text_MoveDeletedDone:
	.string "{STR_VAR_1} forgot {STR_VAR_2}!$"

StadiumLobby_Text_OnlyOneMove:
	.string "Cannot forget the last move!$"

StadiumLobby_Text_CantForgetSurf:
	.string "Cannot forget your last SURF!$"

StadiumLobby_Text_CantEditEgg:
	.string "You cannot edit an EGG.$"

StadiumLobby_Text_BuyExpShare:
	.string "Buy EXP. SHARE for 5000?$"

StadiumLobby_Text_BuyCandy1:
	.string "Buy 1 RARE CANDY for 2000?$"

StadiumLobby_Text_BuyCandy5:
	.string "Buy 5 RARE CANDIES for 9000?$"

StadiumLobby_Text_BuyMoonStone:
	.string "Buy 1 MOON STONE for 2500?$"

StadiumLobby_Text_NotEnoughFunds:
	.string "Not enough prize money!$"

StadiumLobby_Text_BagFull:
	.string "Your BAG has no room for that!$"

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

Common_EventScript_QuickReturnToDrome::
	lockall
	msgbox StadiumLobby_Text_PortingToDrome, MSGBOX_DEFAULT
	closemessage
	@ The destination map header sets weather; keep the route weather cycle intact.
	clearflag FLAG_SYS_CYCLING_ROAD
	clearflag FLAG_SYS_USE_STRENGTH
	clearflag FLAG_SYS_USE_FLASH
	warp MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY, 6, 6
	waitstate
	releaseall
	end

Common_EventScript_QuickReturnBlocked::
	lockall
	msgbox StadiumLobby_Text_QuickReturnBlocked, MSGBOX_DEFAULT
	releaseall
	end

Common_EventScript_PerimBounties::
	setvar VAR_TEMP_2, 0
	call_if_set FLAG_PERIM_BOUNTY_ROXANNE, Common_EventScript_IncBountyCount
	call_if_set FLAG_PERIM_BOUNTY_BRAWLY, Common_EventScript_IncBountyCount
	call_if_set FLAG_PERIM_BOUNTY_WATTSON, Common_EventScript_IncBountyCount
	call_if_set FLAG_PERIM_BOUNTY_FLANNERY, Common_EventScript_IncBountyCount
	call_if_set FLAG_PERIM_BOUNTY_NORMAN, Common_EventScript_IncBountyCount
	call_if_set FLAG_PERIM_BOUNTY_WINONA, Common_EventScript_IncBountyCount
	call_if_set FLAG_PERIM_BOUNTY_TATE_LIZA, Common_EventScript_IncBountyCount
	call_if_set FLAG_PERIM_BOUNTY_JUAN, Common_EventScript_IncBountyCount
	buffernumberstring STR_VAR_1, VAR_TEMP_2
	msgbox StadiumLobby_Text_PerimBountyHeader, MSGBOX_DEFAULT
	setvar VAR_TEMP_3, 0
	call Common_EventScript_TryBountyRoxanne
	call Common_EventScript_TryBountyBrawly
	call Common_EventScript_TryBountyWattson
	call Common_EventScript_TryBountyFlannery
	call Common_EventScript_TryBountyNorman
	call Common_EventScript_TryBountyWinona
	call Common_EventScript_TryBountyTateLiza
	call Common_EventScript_TryBountyJuan
	call Common_EventScript_TryBountySweep
	goto_if_eq VAR_TEMP_3, 0, Common_EventScript_NoNewBounties
	return

Common_EventScript_IncBountyCount::
	addvar VAR_TEMP_2, 1
	return

Common_EventScript_NoNewBounties::
	msgbox StadiumLobby_Text_NoNewBounties, MSGBOX_DEFAULT
	return

Common_EventScript_TryBountyRoxanne::
	goto_if_unset FLAG_BADGE01_GET, Common_EventScript_DromeCancel
	goto_if_set FLAG_PERIM_BOUNTY_ROXANNE, Common_EventScript_DromeCancel
	setvar VAR_TEMP_3, 1
	checkitemspace ITEM_HARD_STONE, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	additem ITEM_HARD_STONE, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	setflag FLAG_PERIM_BOUNTY_ROXANNE
	addvar VAR_TEMP_2, 1
	addmoney 3000
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	msgbox StadiumLobby_Text_BountyRoxanne, MSGBOX_DEFAULT
	return

Common_EventScript_TryBountyBrawly::
	goto_if_unset FLAG_BADGE02_GET, Common_EventScript_DromeCancel
	goto_if_set FLAG_PERIM_BOUNTY_BRAWLY, Common_EventScript_DromeCancel
	setvar VAR_TEMP_3, 1
	checkitemspace ITEM_BLACK_BELT, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	additem ITEM_BLACK_BELT, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	setflag FLAG_PERIM_BOUNTY_BRAWLY
	addvar VAR_TEMP_2, 1
	addmoney 4000
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	msgbox StadiumLobby_Text_BountyBrawly, MSGBOX_DEFAULT
	return

Common_EventScript_TryBountyWattson::
	goto_if_unset FLAG_BADGE03_GET, Common_EventScript_DromeCancel
	goto_if_set FLAG_PERIM_BOUNTY_WATTSON, Common_EventScript_DromeCancel
	setvar VAR_TEMP_3, 1
	checkitemspace ITEM_MAGNET, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	additem ITEM_MAGNET, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	setflag FLAG_PERIM_BOUNTY_WATTSON
	addvar VAR_TEMP_2, 1
	addmoney 5000
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	msgbox StadiumLobby_Text_BountyWattson, MSGBOX_DEFAULT
	return

Common_EventScript_TryBountyFlannery::
	goto_if_unset FLAG_BADGE04_GET, Common_EventScript_DromeCancel
	goto_if_set FLAG_PERIM_BOUNTY_FLANNERY, Common_EventScript_DromeCancel
	setvar VAR_TEMP_3, 1
	checkitemspace ITEM_CHARCOAL, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	additem ITEM_CHARCOAL, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	setflag FLAG_PERIM_BOUNTY_FLANNERY
	addvar VAR_TEMP_2, 1
	addmoney 6000
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	msgbox StadiumLobby_Text_BountyFlannery, MSGBOX_DEFAULT
	return

Common_EventScript_TryBountyNorman::
	goto_if_unset FLAG_BADGE05_GET, Common_EventScript_DromeCancel
	goto_if_set FLAG_PERIM_BOUNTY_NORMAN, Common_EventScript_DromeCancel
	setvar VAR_TEMP_3, 1
	checkitemspace ITEM_SILK_SCARF, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	checkitemspace ITEM_RARE_CANDY, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	additem ITEM_SILK_SCARF, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	additem ITEM_RARE_CANDY, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_RollbackBountyNorman
	setflag FLAG_PERIM_BOUNTY_NORMAN
	addvar VAR_TEMP_2, 1
	addmoney 7500
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	msgbox StadiumLobby_Text_BountyNorman, MSGBOX_DEFAULT
	return

Common_EventScript_RollbackBountyNorman::
	removeitem ITEM_SILK_SCARF, 1
	goto Common_EventScript_DromeBagFull

Common_EventScript_TryBountyWinona::
	goto_if_unset FLAG_BADGE06_GET, Common_EventScript_DromeCancel
	goto_if_set FLAG_PERIM_BOUNTY_WINONA, Common_EventScript_DromeCancel
	setvar VAR_TEMP_3, 1
	checkitemspace ITEM_SHARP_BEAK, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	additem ITEM_SHARP_BEAK, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	setflag FLAG_PERIM_BOUNTY_WINONA
	addvar VAR_TEMP_2, 1
	addmoney 9000
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	msgbox StadiumLobby_Text_BountyWinona, MSGBOX_DEFAULT
	return

Common_EventScript_TryBountyTateLiza::
	goto_if_unset FLAG_BADGE07_GET, Common_EventScript_DromeCancel
	goto_if_set FLAG_PERIM_BOUNTY_TATE_LIZA, Common_EventScript_DromeCancel
	setvar VAR_TEMP_3, 1
	checkitemspace ITEM_TWISTED_SPOON, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	checkitemspace ITEM_SCOPE_LENS, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	additem ITEM_TWISTED_SPOON, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	additem ITEM_SCOPE_LENS, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_RollbackBountyTateLiza
	setflag FLAG_PERIM_BOUNTY_TATE_LIZA
	addvar VAR_TEMP_2, 1
	addmoney 10000
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	msgbox StadiumLobby_Text_BountyTateLiza, MSGBOX_DEFAULT
	return

Common_EventScript_RollbackBountyTateLiza::
	removeitem ITEM_TWISTED_SPOON, 1
	goto Common_EventScript_DromeBagFull

Common_EventScript_TryBountyJuan::
	goto_if_unset FLAG_BADGE08_GET, Common_EventScript_DromeCancel
	goto_if_set FLAG_PERIM_BOUNTY_JUAN, Common_EventScript_DromeCancel
	setvar VAR_TEMP_3, 1
	checkitemspace ITEM_MYSTIC_WATER, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	checkitemspace ITEM_RARE_CANDY, 2
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	additem ITEM_MYSTIC_WATER, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	additem ITEM_RARE_CANDY, 2
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_RollbackBountyJuan
	setflag FLAG_PERIM_BOUNTY_JUAN
	addvar VAR_TEMP_2, 1
	addmoney 12000
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	msgbox StadiumLobby_Text_BountyJuan, MSGBOX_DEFAULT
	return

Common_EventScript_RollbackBountyJuan::
	removeitem ITEM_MYSTIC_WATER, 1
	goto Common_EventScript_DromeBagFull

Common_EventScript_TryBountySweep::
	goto_if_lt VAR_TEMP_2, 8, Common_EventScript_DromeCancel
	goto_if_set FLAG_PERIM_BOUNTY_SWEEP, Common_EventScript_DromeCancel
	setvar VAR_TEMP_3, 1
	checkitemspace ITEM_PP_MAX, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	additem ITEM_PP_MAX, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_DromeBagFull
	setflag FLAG_PERIM_BOUNTY_SWEEP
	addmoney 20000
	playfanfare MUS_LEVEL_UP
	waitfanfare
	msgbox StadiumLobby_Text_BountySweep, MSGBOX_DEFAULT
	return

StadiumLobby_Text_PortingToDrome:
	.string "Porting to SLATEPORT DROME...$"

StadiumLobby_Text_QuickReturnBlocked:
	.string "Cannot port to the Drome right now.$"

StadiumLobby_Text_OpenBountiesPrompt:
	.string "Check optional PERIM BOUNTIES?$"

StadiumLobby_Text_PerimBountyHeader:
	.string "PERIM BOUNTIES: {STR_VAR_1}/8 CLAIMED.\n"
	.string "Optional Hoenn Gym bonus payouts!$"

StadiumLobby_Text_NoNewBounties:
	.string "No new bounties ready yet.$"

StadiumLobby_Text_BountyRoxanne:
	.string "ROXANNE Bounty: 3000 + HARD STONE!$"

StadiumLobby_Text_BountyBrawly:
	.string "BRAWLY Bounty: 4000 + BLACK BELT!$"

StadiumLobby_Text_BountyWattson:
	.string "WATTSON Bounty: 5000 + MAGNET!$"

StadiumLobby_Text_BountyFlannery:
	.string "FLANNERY Bounty: 6000 + CHARCOAL!$"

StadiumLobby_Text_BountyNorman:
	.string "NORMAN: 7500 + SILK SCARF\n"
	.string "+ RARE CANDY!$"

StadiumLobby_Text_BountyWinona:
	.string "WINONA Bounty: 9000 + SHARP BEAK!$"

StadiumLobby_Text_BountyTateLiza:
	.string "TATE & LIZA: 10000\n"
	.string "TWISTED SPOON + SCOPE LENS!$"

StadiumLobby_Text_BountyJuan:
	.string "JUAN: 12000 + MYSTIC WATER\n"
	.string "+ 2 RARE CANDIES!$"

StadiumLobby_Text_BountySweep:
	.string "ALL 8 SWEEP! 20000 + PP MAX!$"
