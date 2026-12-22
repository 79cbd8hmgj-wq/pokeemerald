# Full overhaul integration — test branch

Base: master after PR #12 (merge 2dde850ea233b7b59232be88c65aae23df92de2a). Master differs from PR #6 by exactly the seven invalid Magmar lines. Only this correction was merged into master; integration remains a draft until actual emulator verification. Do not merge the integration branch or close the original drafts yet.

## Integration inputs / merge sequence

- Breeding PR #8: 57342c4.
- Save-safe lineage PR #9: 2942824, descendant of #8.
- Tier 1 PR #10: 20d3197, descendant of #9.
- Tier 2 PR #11: 9d0be44, descendant of #10. Merged its tip once with both parents retained (updated master and #11).
- Stadium PR #7: 1057730daf8c505337d06a6a11bb1be035307572, merged into the result as a second merge commit with both parents retained.

No merge conflicts. Git automatically merged the learnset header (fixed legacy prefix + variant entries) and battle_main.c (Stadium intro/shake/palette hooks + variant-aware Unown ID and sprite bounds). All other PR #7 files are exact matches to its tip. Integration verification checks this exact composition rather than discarding approved Stadium changes as legacy-file mismatches. Original PR #7–#11 branches were not modified.

## Reproducible host verification

From the repository root with full Git history and host GCC:

    PYTHONDONTWRITEBYTECODE=1 python3 tools/validate_tier2.py
    python3 tools/validate_rebalance.py
    git diff --check

The cross-phase suite directly includes real integrated src/pokemon.c and corrected TM/HM header for variant and Phase 2 crypto/hatching tests. No Magmar exclusion, copy or rewrite of the learnset is compiled. The host-only Day Care and hatch mocks remain; target runtime not represented. Older isolated Phase 1/2 scripts and original PR notes describe historical revisions rather than this integration run.

Results: 26 valid Magmar assignments, all 58 actual compatibility checks, unchanged separate tutor data including Thunder Punch; 43 new species IDs 440–482, 86 distinct RGB555 palettes converted/compressed and round-tripped through repository C routines; 8 evolution slots; all 43 variant paths, parent-slot orders, reverse roots, aliases, Everstone/default/item alternate methods; legacy Day Care timer, inheritance and 24 encryption permutations, real hatch transfer with mock creation. Host syntax of actual Pokémon, Day Care, all changed battle units (main/anim/anim_mons/message/script commands/util), graphics/data and related modules passed (existing host-only text/asset placeholder warnings). Host script charmap preprocessing and battle script dependency scanning succeeded: Stadium reaction string ID 383, 12-frame hold. Rebalance validator passed. No claims of actual battle behavior, linker or ROM success.

Host layout vs PR #6:

| Structure | Before | Integrated |
|---|---:|---:|
| SaveBlock1 | 15952 | 15952 |
| SaveBlock2 | 3848 | 3848 |
| BoxPokemon | 80 | 80 |
| PokemonSubstruct0 | 12 | 12 |
| DayCare | 288 | 288 |
| Dex flag bytes | 52 | 52 |

Offsets: DayCare 12520, linkBattleRecords 12808 (unchanged). Host ABI measurements only; verify GBA target saves in emulator.

## Build on Debian (reference Chromebook)

No ARM compiler/assembler/linker, installed agbcc, libpng development package or emulator was found here. No ROM was built. Use the repository's Linux instructions in INSTALL.md on your machine. A fresh normal clone with history is recommended:

    sudo apt update
    sudo apt install build-essential binutils-arm-none-eabi git libpng-dev pkg-config
    git clone --branch test/full-overhaul https://github.com/79cbd8hmgj-wq/pokeemerald.git pokeemerald
    git clone https://github.com/pret/agbcc.git agbcc
    cd agbcc
    ./build.sh
    ./install.sh ../pokeemerald
    cd ../pokeemerald
    make -j2
    ls -lh pokeemerald.gba
    sha256sum pokeemerald.gba

If devkitARM with arm-none-eabi-gcc, binutils and target libraries is already installed, an alternative is make modern -j2 (output pokeemerald_modern.gba). The normal modded ROM is not expected to match retail SHA1; don't use make compare as the success criterion. Use a lower job count if the Chromebook runs out of memory.

Open the resulting ROM in an emulator such as mGBA, with a **copy** of a prior save, not your only save. Run the combined checklist in [Tier 2 documentation](tier2_variants.md) including PR #7 on the now integrated branch. Current branch includes PR #7; its earlier note describing an independent integration gate is historical. Test clean new game and previous save, save/reload, trainer reactions and impact effects, all breeding and evolution paths, Dex, Hall of Fame, moves and economy. Keep master on its correction-only state until this passes. No .gba is delivered or claimed playable yet.

### Additional checks for Stadium Battle Rules, Curated Trainers & Momentum Polish

1. **No Bag Items in Boss Fights:** Attempt to open the Bag against a Gym Leader, Rival (May/Brendan/Wally), Elite Four, Champion, or Archie/Maxie; verify `"Items are prohibited in official matches!"` appears and returns to the action menu. Verify Poké Balls still work in wild battles and Bag items still work against ordinary route trainers.
2. **Soft Level Caps:** Level a Pokémon to the current badge cap (e.g. Lv. 15 before Roxanne, Lv. 19 after Badge 1) and KO a foe; verify EXP gain clamps to 0 while EVs still accumulate and Rare Candy / Day Care / evolutions still work.
3. **Curated Trainers & Lineage Variants:** Battle Youngster Calvin (Rt 102), Psychic Edward (Rt 110), Ruin Maniac Dusty (Rt 111), Pokémaniac Wyatt (Rt 113, `Ironwood`), Bug Maniac Brent (Rt 119, `Scizorn`), Parasol Lady Angelica (Rt 120, `Voltbro`), and Cooltrainer Jazmyn (Rt 123, `Duskfly`).
4. **Pre-Battle Lineup Tease:** Verify the 1-line boss intro (`"<CLASS> <NAME> challenges you! (<N> POKéMON · <THEME>)"`) on Gym Leaders, Rivals, E4, Champion, and Aqua/Magma bosses.
5. **Fast HP Drain & Post-Battle Heal:** Verify heavy/OHKO HP bars drain rapidly and still wait for completion before fainting, and verify defeating a Gym Leader or Rival restores the party with `"Your POKéMON were restored to full health!"` without breaking badges, flags, fanfares, or post-battle scripts.

### Additional checks for Anime Reveals, Pinch Audio & Boss Personality (PR #17)

1. **Lineage Variant Reveals:** Send out one of the 43 lineage variants (IDs 440–482) as a lead or mid-battle switch-in against a boss; verify `SE_SHINY` plays and the one-time boss reveal callout appears. Evolve a Pokémon into a lineage variant and verify `SE_SHINY` + `"Your <MON>'s lineage spark awakened as <VARIANT>!"` (and confirm Everstone cancellation still works).
2. **Pinch Audio & Signature Stingers:** Knock a boss down to their last Pokémon; verify the BGM shifts once (`MUS_VS_FRONTIER_BRAIN` for Gym Leaders/Rivals, `MUS_VS_CHAMPION` for E4/Archie/Maxie, `MUS_VS_RAYQUAZA` for Wallace). Use `U-turn`, `Toxic Spikes`, and signature finishers (`Leaf Blade`, `X-Scissor`, `Dragon Pulse`, etc.) and verify crisp SFX stingers without animation stalls.
3. **Mid-Battle Boss Personality & Turn Guard:** Trigger Act 2 (`<=2` mons on a 4+ team or ace `<=50%` HP), an immunity / 4× resist wall, and a `U-turn`/`Toxic Spikes`/1–10% survival momentum beat; verify each fires at most once per battle and never twice on the same turn.

### Additional checks for Team Heart, Trainer Cut-Ins, MVP Spotlight & Arena Mood (PR #18)

1. **Player-Pokémon Bond / Grit Beats:** Survive a direct boss hit at 1–10% HP, snap out of confusion/wake from sleep, or land a final boss KO; verify one bond beat fires per battle without colliding with a boss callout on the same turn and without altering damage/Sturdy math.
2. **Trainer Sprite Cut-Ins (Single & Double Battles):** Trigger `LAST_MON` or faint-triggered `MID_BATTLE` in Single Battles and in Double Battles (especially Tate & Liza); verify the trainer sprite slides cleanly in and out with zero stray sprites, stuck positions, or palette corruption.
3. **Post-Boss MVP Spotlight + Auto-Heal Ordering:** Defeat a Gym Leader, Rival, Elite Four member, Champion, and Archie/Maxie; verify the MVP spotlight (`"{B_BUFF1} stole the spotlight!"` / `"clutched the final KO!"` / `"rare lineage sealed the victory!"`) displays cleanly before PR #14's auto-heal confirmation (for Gym Leaders/Rivals) and never breaks Pickup, flags, fanfares, or post-battle scripts.
4. **Arena Atmosphere Tint Reset:** Start an iconic boss battle; verify the subtle opening tint clears cleanly before turn 1 and never leaks across switches, faints, or battle end.

### Additional checks for Cinematic Wild Encounters & Dramatic Captures (PR #19)

1. **Tiered Wild Intros:** Encounter a standard wild mon (vanilla fast entry), a ~20% sparked wild mon (`SE_SHINY` + `"A wild spark crackles around ...!"`), and a 5% rare variant cameo (`SE_EXP_MAX`, `MUS_VS_FRONTIER_BRAIN`, `"A rare lineage appeared!"`, opening flash/mood).
2. **Dramatic Captures:** Test Master Ball (guaranteed), normal captures, critical 1-shake captures (`SE_PIN` + 1-shake lock), final-shake tension audio (`SE_RG_CARD_FLIP`), and heroic catch callouts on sparked/variant/≤25% HP catches.
3. **Wild Defiance & Biome Mood:** Drop a sparked, variant, or rare wild mon to ≤25% HP and verify the one-time defiance line; test `Mt. Pyre`, `Fiery Path`, `Shoal Cave`, and `Meteor Falls` wild battles and verify the biome tint resets cleanly before turn 1 and on switch/faint/battle end.
4. **Wild Combat Juice & Flee Pacing:** Verify super-effective crits, OHKOs, and signature move stingers fire in wild battles, while fleeing (`Got away safely!`) and wild KOs stay snappy at 24 frames.

### Additional checks for Boss Rosters, Signposting, Hub Reactions & QOL (PR #20)

| Boss | Soft Cap | Upgraded Team (Lineage Variants Highlighted) |
|---|---:|---|
| Roxanne | 15 | Geodude (12), Aron (13), Nosepass (15, Oran Berry) |
| Brawly | 19 | Machop (16), Meditite (17), Makuhita (19, Sitrus Berry) |
| Wattson | 24 | Voltorb (20), Electrike (21), Magneton (22), Manectric (24, Sitrus Berry) |
| Flannery | 29 | Numel (25), Growlithe (26), Camerupt (27), Torkoal (29, White Herb) |
| Norman | 31 | Spinda (27), Vigoroth (28), Linoone (29), **Brawlax** (30), Slaking (31, Sitrus Berry) |
| Winona | 33 | Swellow (30), Tropius (30), Pelipper (31), Skarmory (32), Altaria (33, Sitrus Berry) |
| Tate & Liza | 42 | Claydol (40), Xatu (40), **Gardusk** (41), Lunatone (42, Sitrus), Solrock (42, Sitrus) |
| Juan | 46 | Poliwrath (42), Whiscash (43), Crawdaunt (43), **Voltbro** (44), Kingdra (46, Chesto) |
| Sidney | 58 | Mightyena (46), Shiftry (48), Cacturne (47), **Scizusk** (48), Absol (49, Scope Lens) |
| Phoebe | 58 | Dusclops (48), Banette (49), Sableye (50), **Mindgar** (50), Dusclops (51, Leftovers) |
| Glacia | 58 | Sealeo (50), Glalie (51), **Frostlax** (52), **Jynxdusk** (52), Walrein (53, Sitrus) |
| Drake | 58 | Shelgon (52), Altaria (54), Kingdra (53), **Duskfly** (54), Salamence (55, Leftovers) |
| Wallace | 58 | Wailord (56), Tentacruel (55), Ludicolo (56), **Toxipert** (57), Gyarados (57), Milotic (58, Leftovers) |
| Wally (Mauville / VR) | 24 / 58 | Roselia (17), Voltorb (17), Kirlia (19) / Altaria (44), Delcatty (43), Roselia (44), Magneton (44), **Gardflare** (46) |
| Archie / Maxie | 29–46 | Chimney (24–26), Hideout (37–40), Mossdeep (**Emberwak** 43, Camerupt 45), Archie (41–44) |

1. **Gym Guide & Day Care Signposting:** Talk to all 8 Gym Guides (verify type theme, no-bag-items rule, and exact soft level cap) and inspect the Route 117 Day Care sign (4 Archetypes, 20% sparks, 5% cameos, Tier 1/2 variants).
2. **Hub Reactions:** Heal at a Pokémon Center with a standard lead (no extra box), a sparked lead (`"Next Gym Cap: Lv. X! Your lead's <TYPE> spark is shining!"`), and a lineage-variant lead (`"Your <VARIANT> looks tournament-ready!"`).
3. **Mart & Move Relearner QOL:** Verify Repel in Oldale Mart, Super Repel + Heart Scale in Mauville Mart, and Heart Scale in Fallarbor Mart next to the Move Relearner.

## PR #21 — UI Clarity, Expanded Signature Stingers & Overworld Atmosphere

- **Trainer Card Soft Cap & Next Boss (`src/trainer_card.c`):** Added `GetStadiumNextBossName()` and rendered `"CAP: Lv.{STR_VAR_1} · {STR_VAR_2}"` (or `"CAP: MAX · CLEAR"` once `FLAG_SYS_GAME_CLEAR` is set) via `PrintProfilePhraseOnCard` (`FONT_SMALL`, `x=8`, `y=yOffsetsLine1[sData->isHoenn]`, non-link cards only) so it sits cleanly above the profile phrase without overlapping vanilla badges, money, Pokédex, or play time.
- **Summary Screen & Battle HUD Clarity (`src/pokemon_summary_screen.c`, `src/battle_interface.c`):**
  - Updated `sText_LineageSpark` to `"[S] Spark: "` and added `sText_LineageVariantBadge` (`"[V] VARIANT"`) rendered with `sTextColors[2]` highlight color in `PrintMonAbilityName()` whenever `IsLineageVariantSpecies(species)` is true.
  - Audited `UpdateNickInHealthbox()` in `src/battle_interface.c`: vanilla healthbox nickname width is `56px` (7 tiles), and Tier 2 10-character names (e.g. `PHANTGROSS♂`) already consume 50–56px. Kept `src/battle_interface.c` untouched to prevent clipping 10-character names or status icons, relying on the Summary Screen `[S]`/`[V]` badges and PR #17/`#19` send-out callouts instead.
- **Expanded Signature Move Stingers (`src/battle_script_commands.c`):** Expanded `PlayStadiumSignatureStinger()` from 11 to 36 signature/finisher moves:
  - `SE_RG_CARD_FLIP`: `MOVE_U_TURN`, `MOVE_TOXIC_SPIKES`, `MOVE_DRAGON_DANCE`, `MOVE_DESTINY_BOND`
  - `SE_M_FLAME_WHEEL`: `MOVE_OVERHEAT`, `MOVE_FIRE_BLAST`, `MOVE_FLAMETHROWER`
  - `SE_M_BUBBLE_BEAM`: `MOVE_WATER_SPOUT`, `MOVE_HYDRO_PUMP`
  - `SE_M_THUNDERBOLT`: `MOVE_SHOCK_WAVE`, `MOVE_THUNDERBOLT`
  - `SE_M_BRICK_BREAK`: `MOVE_SKY_UPPERCUT`, `MOVE_BRICK_BREAK`, `MOVE_HI_JUMP_KICK`, `MOVE_ARM_THRUST`
  - `SE_M_EARTHQUAKE`: `MOVE_EARTHQUAKE`, `MOVE_ROCK_TOMB`, `MOVE_ROCK_SLIDE`
  - `SE_SUCCESS`: `MOVE_LEAF_BLADE`, `MOVE_BLAZE_KICK`, `MOVE_MUDDY_WATER`, `MOVE_METEOR_MASH`, `MOVE_PSYCHO_BOOST`, `MOVE_X_SCISSOR`, `MOVE_DRAGON_PULSE`, `MOVE_SHADOW_CLAW`, `MOVE_ICICLE_CRASH`, `MOVE_DRAGON_CLAW`, `MOVE_OUTRAGE`, `MOVE_PSYCHIC`, `MOVE_SHADOW_BALL`, `MOVE_FACADE`, `MOVE_ICE_BEAM`, `MOVE_SHEER_COLD`, `MOVE_CRUNCH`, `MOVE_SLUDGE_BOMB`
- **Overworld Atmosphere (`data/maps/*/map.json`):** Added visual-only vanilla weather ambiance without altering story weather (`Sootopolis`, `Route 119`) or Flash rooms (`VictoryRoad_B1F`/`B2F`):
  - `JaggedPass`: `WEATHER_VOLCANIC_ASH`
  - `FieryPath`, `MeteorFalls_1F_1R`, `MeteorFalls_B1F_2R`, `MtPyre_Exterior`, `VictoryRoad_1F`: `WEATHER_SHADE`
  - `MtPyre_4F`, `MtPyre_5F`, `MtPyre_6F`: `WEATHER_FOG_HORIZONTAL`
  - `ShoalCave_LowTideIceRoom`: `WEATHER_SNOW`

### PR #21 Emulator Checks
1. **Trainer Card Layout:** Open the Trainer Card before Badge 1 (`CAP: Lv.15 · ROXANNE`), mid-game (e.g. `CAP: Lv.24 · WATTSON`), and post-E4 (`CAP: MAX · CLEAR`); confirm zero overlap with badges, money, Pokédex, or play time.
2. **Summary Screen & Battle HUD:** Inspect a sparked mon (`[S] Spark: <TYPE>`) and a Tier 1/Tier 2 variant (`[V] VARIANT` in highlighted color) on the Summary Screen; enter battle with a 10-character variant name and confirm the healthbox nickname does not clip.
3. **Expanded Stingers:** Trigger boss finishers (`Overheat`, `Water Spout`, `Thunderbolt`, `Sky Uppercut`, `Earthquake`, `Dragon Claw`, `Psychic`, `Shadow Ball`, `Ice Beam`) and confirm crisp native SFX with no animation stalls.
4. **Overworld Atmosphere Transitions:** Enter and exit `JaggedPass` (volcanic ash), `FieryPath` / `MeteorFalls_1F_1R` / `VictoryRoad_1F` (shade), `MtPyre_4F`–`6F` (fog), and `ShoalCave_LowTideIceRoom` (snow), confirming weather clears cleanly on warp-out and `VictoryRoad_B1F`/`B2F` Flash darkness remains intact.

## PR #22 — Stadium Format, Live Announcer, Arena Field Effects, League Rebrand & Partner Identity

- **True Stadium Format & Live Announcer (`src/battle_main.c`, `src/battle_message.c`, `src/battle_script_commands.c`, `data/battle_scripts_1.s`):**
  - Pre-match squad banner (`STRINGID_STADIUM_SQUAD_BANNER`): `"OFFICIAL MATCH: {P} vs. {F}! Items are prohibited!"` for boss fights, and `"MATCH: {F} POKéMON!"` for 2+ mon regular trainers.
  - Narrator-voiced live announcer (`TryQueueStadiumAnnouncer`) with per-turn cooldown (`stadiumAnnouncerTurn` + `stadiumReactionTurn` guard) firing in **regular trainer and boss battles** (plus weather shifts in wild battles) for First KO, 2+ KO Momentum Streak, Comeback/Last-Mon Stand, and Weather/Field Shift.
- **Arena Field Effects & Stadium HUD (`src/battle_main.c`, `src/battle_message.c`, `src/battle_controller_player.c`):**
  - Opening field effects (`STRINGID_STADIUM_FIELD_EFFECT`, 5-turn temporary weather where applicable): Flannery (Harsh Sun), Winona (Wind cue), Juan (Rain), Tate & Liza (Mystic aura cue), Wattson (Charged arena cue), `FieryPath`/`JaggedPass` (Ember Sun), `ShoalCave_LowTideIceRoom` (Hail), and `MtPyre_4F`–`6F` (Mist cue).
  - Updated `gText_WhatWillPkmnDo` to `"Your move, {B_ACTIVE_NAME_WITH_PREFIX}!"` and added compact Single-Battle type-effectiveness prefixes (`2x/`, `WK/`, `0x/`) in `MoveSelectionDisplayMoveType()` without clipping move names or PP.
- **League Rebrand & Exhibition Rematches (`src/title_screen.c`, `data/text/birch_speech.inc`, `data/event_scripts.s`, `data/maps/*_Gym*/scripts.inc`):**
  - Warm Stadium gold title fade-in (`RGB(31, 28, 16)`) and Birch intro speech introducing Hoenn's Stadium League, no-item rules, soft level caps, and biome sparks.
  - Post-badge exhibition rematch prompt (`Common_Text_GymExhibitionPrompt`) across all 8 Gym Leaders using their `_2` rematch teams (with `HasEnoughMonsForDoubleBattle` check for Tate & Liza).
- **Partner Ace & Combat Choreography (`src/pokemon_summary_screen.c`, `src/battle_main.c`, `src/battle_script_commands.c`):**
  - Added dynamic `[ACE] PARTNER` badge on the Summary Screen for high-friendship (`>= 220`) Pokémon, plus a once-per-battle send-out bond accent (`STRINGID_STADIUM_LEAD_BOND`) in regular trainer and boss battles.
  - Added `SE_PIN` choreography cues on `+2`/`-2` stat stage changes (`Cmd_statbuffchange`) and low-HP (`<= 25%`) switch-ins (`STRINGID_SWITCHINMON`).

### PR #22 Emulator Checks
1. **Regular Trainer & Boss Announcer:** Fight a 2+ Pokémon route trainer and a Gym Leader; verify squad banners, First KO, 2+ KO Momentum Streak, and Comeback lines fire cleanly without colliding with boss reactions.
2. **Gym & Biome Field Effects:** Enter Flannery (5-turn Sun), Juan (5-turn Rain), Winona/Wattson/Tate & Liza cues, `FieryPath`/`JaggedPass` (Ember Sun), and `ShoalCave_LowTideIceRoom` (Hail).
3. **Move-Select Type Hint:** In Single Battles, cycle damaging moves against a foe and confirm `2x/`, `WK/`, `0x/`, and `TYPE/` never clip long type names (`ELECTRIC`, `FIGHTING`) or PP counters.
4. **Title, Birch Intro & Gym Exhibitions:** Boot to title screen (gold fade), start a New Game (Stadium/Lineage Birch intro), and talk to a defeated Gym Leader to accept/decline an exhibition rematch.
5. **Partner Ace & Choreography:** Check a `>= 220` friendship mon on the Summary Screen (`[ACE] PARTNER`), send it out in battle, and trigger a `+2`/`-2` stat move or `<= 25%` HP switch-in.

## PR #23 — Stadium AI, Match-Size Parity, Arena Palette Staging & Stadium Cup Hub

- **Stadium-Style Battle AI (`src/battle_ai_switch_items.c`, `src/battle_ai_script_commands.c`):**
  - Added a `<= 10%` HP switch guard in `ShouldSwitch()` so the AI does not pointlessly swap into a guaranteed KO, plus smarter Single-Battle counter switching when `AI_SCRIPT_CHECK_VIABILITY` is enabled (preserving conservative Double-Battle switching for Tate & Liza).
  - Added `ApplyStadiumTacticalAIScoring()` in `ChooseMoveOrAction_Singles()` and `ChooseMoveOrAction_Doubles()` (against opposing targets only) to prioritize guaranteed KOs, penalize immunities/4× resists, boost Sun/Rain weather synergy (`SolarBeam`, Fire, Water, `Thunder`), encourage turn-1 healthy setup (`Dragon Dance`, `Bulk Up`, `Calm Mind`, `Swords Dance`), and discourage setup below `40%` HP.
- **Real Match-Size Parity (`src/battle_setup.c`):**
  - Added EWRAM-backed `TryApplyStadiumMatchParity()` in `DoTrainerBattle()` and `RestoreStadiumMatchParity()` in `CB2_EndTrainerBattle()` / `CB2_EndRematchBattle()`.
  - Official boss/Cup fights trim `gPlayerParty` to the boss's `partySize` (`3`, `4`, `5`, or `6`, with `>= 2` enforced for Double Battles) and restore the full party order plus all EXP/EV/HP/PP updates on battle exit (including whiteout).
- **Arena Palette Staging & Variant Choreography (`src/battle_bg.c`, `src/battle_main.c`, `src/battle_script_commands.c`):**
  - Added `ApplyStadiumArenaPaletteTint()` in `LoadBattleTextboxAndBackground()` blending `BG_PLTT_ID(2)`..`BG_PLTT_ID(4)` (terrain only, never UI or sprites) per Gym Leader, Elite Four/Champion, `FieryPath`/`JaggedPass`, `MtPyre`, and `ShoalCave`.
  - Added brief non-blocking `BeginNormalPaletteFade(PALETTES_BG, ...)` accent flashes on lineage variant reveals and apex signature finishers.
- **Hoenn Stadium Cup Hub (`include/constants/opponents.h`, `src/data/trainers.h`, `src/data/trainer_parties.h`, `src/battle_util.c`, `data/maps/SlateportCity_BattleTentLobby/scripts.inc`):**
  - Repurposed the Slateport Battle Tent lobby host (`SlateportCity_BattleTentLobby_EventScript_Man`) into a 3-bracket replayable Stadium Cup Hub using 6 new boss-flagged Cup trainers (`855..860`, within `MAX_TRAINERS_COUNT = 864`):
    1. **Rookie Cup** (3v3, Lv. 22–24, awards `ITEM_HEART_SCALE`)
    2. **Lineage Cup** (4v4, Lv. 40–42, features custom lineage variants, awards `ITEM_RARE_CANDY`)
    3. **Champion's Bracket** (6v6, Lv. 55–58, held items & smart AI, awards `ITEM_NUGGET` + `ITEM_LEFTOVERS`)

### PR #23 Emulator Checks
1. **AI Switching & Scoring:** Face a Gym Leader or Cup trainer with a 4× weakness or immunity; verify they switch out when healthy (`> 50%` HP), avoid swapping at `<= 10%` HP, use Sun/Rain synergy, and avoid setup moves below `40%` HP.
2. **Match-Size Parity Safety:** Enter a 3v3 or 4v4 Gym/Cup fight with a 6-Pokémon party; verify only the first `N` healthy Pokémon appear in battle and all 6 Pokémon (plus earned EXP/EVs) restore intact afterward—including on whiteout.
3. **Arena Palette Tints & Restores:** Enter Roxanne, Flannery, Juan, Tate & Liza, E4/Champion, `FieryPath`, `MtPyre`, and `ShoalCave` battles; confirm terrain palettes tint cleanly without affecting UI/sprites and overworld palettes restore on exit.
4. **Variant Choreography:** Send out a custom lineage variant (`IDs 440–482`) and use `Sludge Bomb` / signature finishers to confirm the brief BG accent flash.
5. **Stadium Cup Hub:** Speak to the Cup Host in `SlateportCity_BattleTentLobby`, clear each of the 3 brackets, and confirm healing between rounds and repeatable item rewards.

## PR #24 — Road to #1: Hoenn Ranking Tracker, Tier Ladder & Leaderboard Overhaul

- **Core Ranking Engine (`include/battle_util.h`, `src/battle_util.c`):**
  - Dynamic, save-safe `100` → `1` ranking derived from: 8 Badges (`5 pts` each = `40`), Rivals (`2+2+2+3 = 9`), Evil Team Bosses (`2+2+2 = 6`), E4 + Wallace (`3+3+3+4+6 = 19`), Slateport Stadium Cups (`6+6+6 = 18`), and general trainer battles (`min(wins / 5, 7) = 7`), max `99 pts`.
  - Undisputed **Rank `#1`** requires both `FLAG_SYS_GAME_CLEAR` (Wallace) and `FLAG_STADIUM_CUP_CHAMPION_CLEARED` (Champion's Bracket); completing only one clamps rank to `>= 2`.
  - **Cup Clear Flags (`include/constants/flags.h`):** Reused verified unused flags `0x27` (`FLAG_STADIUM_CUP_ROOKIE_CLEARED`), `0x28` (`FLAG_STADIUM_CUP_LINEAGE_CLEARED`), and `0x29` (`FLAG_STADIUM_CUP_CHAMPION_CLEARED`).

| Tier | Ranks | Canonical Ranked Bosses & Milestones |
| :--- | :--- | :--- |
| `CHALLENGER` | `#100–#65` | Start (`#100`), Roxanne (`#78`), Route 103/Rustboro Rival (`#72`), Brawly (`#68`) |
| `NORMAL` | `#64–#40` | Rookie Cup (`#62`/`#50`), Wattson (`#58`), Wally Mauville (`#56`), Route 110 Rival (`#54`), Flannery (`#48`), Maxie Chimney (`#45`) |
| `GREAT` | `#39–#20` | Norman (`#38`), Route 119 Rival (`#34`), Winona (`#30`), Tate & Liza (`#22`), Lilycove Rival (`#20`) |
| `ULTRA` | `#19–#10` | Lineage Cup (`#19`/`#12`), Maxie Hideout (`#18`), Maxie Mossdeep (`#16`), Juan (`#15`), Archie (`#14`) |
| `MASTER` | `#9–#2` | Wally VR (`#9`), Sidney (`#8`), Phoebe (`#6`), Glacia (`#5`), Champion's Bracket (`#4`/`#2`), Drake (`#3`) |
| `CHAMPION` | `#1` | Wallace (`#1`) + Champion's Bracket Cleared = Undisputed `#1` |

- **Trainer Card Layout Coordinates (`src/trainer_card.c`):**
  - Front Line 1 (`x=8, y=yOffsetsLine1[isHoenn]` = `104` on Hoenn): `CAP: Lv.XX · BOSS` (or `CAP: MAX · CLEAR`) in `FONT_SMALL`.
  - Front Line 2 (`x=8, y=yOffsetsLine2[isHoenn]` = `120` on Hoenn): `RANK #XX · TIER` (`CHAMP` at `#1`) in `FONT_SMALL` — zero overlap with Money (`y=57`), Pokédex (`y=73`), Time (`y=89`), or Badges.
  - Card Back (`top=1`, `y=49` when `!hasLinkResults`): `NEXT TARGET` / `BOSS (#XX)` (or `#1 UNDISPUTED`).
- **Pre-Match Rank Framing & `RANK UP!` Broadcast (`include/battle.h`, `src/battle_main.c`, `src/battle_message.c`, `src/battle_script_commands.c`, `data/battle_scripts_1.s`):**
  - Snapshots `stadiumPreBattleRank` / `stadiumPreBattleTier` at battle start; ranked bosses display `"RANK #{FOE} {NAME} vs. #{PLAYER}! OFFICIAL MATCH ({N} vs. {N})!"`.
  - On win, `GetStadiumPostWinRank()` detects rank climbs and triggers `BattleScript_StadiumRankUp` (`SE_EXP_MAX` + `RANK UP!` / `TIER UP!` / `WORLD CHAMPION!`) cleanly alongside MVP spotlight and auto-heal.
- **Overworld Rebrand & Leaderboard (`data/text/birch_speech.inc`, `src/field_specials.c`, `data/specials.inc`, `data/scripts/pkmn_center_nurse.inc`, `data/maps/*_Gym*/scripts.inc`, `data/maps/SlateportCity_BattleTentLobby/scripts.inc`):**
  - Updated Birch intro (`#100` → `#1`), Pokémon Center hub status (`Rank #X · Cap Lv. Y!`), all 8 Gym Guide briefings with canonical ranks, and Slateport Battle Tent's Leaderboard Host (`BufferStadiumLeaderboard`).

### PR #24 Emulator Checks
1. **Rank Progression:** Check Trainer Card at start (`#100 · CHALLENGER`), after Roxanne/Brawly/Wattson/Flannery/Norman/Winona/Juan, after Wallace (`#2 · MASTER`), and after clearing Champion's Bracket (`#1 · CHAMP`).
2. **Trainer Card Coordinates:** Verify front (`y=104` CAP, `y=120` RANK) and back (`top=1` `NEXT TARGET`) have zero overlap with vanilla text or badges.
3. **Ranked Matchup & `RANK UP!`:** Fight a ranked Gym Leader, Rival, or Cup Final; verify pre-match `"RANK #XX ... vs. #YY!"` banner and post-battle `RANK UP!` / `TIER UP!` / `WORLD CHAMPION!` broadcast.
4. **Overworld Hubs & Leaderboard:** Start a New Game (Birch `#100 → #1` intro), heal at a Pokémon Center with a sparked/variant lead, talk to Gym Guides for rank briefings, and check the Slateport Leaderboard Host before and after clearing a Cup bracket.

## PR #25 — Living World Rankings, Expanded Cup Circuit & Ranked Arena Gauntlet

- **3-Hub Cup & Arena Circuit (`include/constants/opponents.h`, `include/constants/flags.h`, `src/data/trainers.h`, `src/data/trainer_parties.h`):**

| Hub | Format & Cap | Trainers (IDs) | Clear Flag | Rewards |
| :--- | :--- | :--- | :--- | :--- |
| **Slateport Cup Hub** | Rookie (3v3, Lv.24), Lineage (4v4, Lv.42), Champion (6v6, Lv.58), Sparring (3v3, Lv.32) | `855..860`, `851` (reused `RED`) | `0x27`, `0x28`, `0x29` | Heart Scale, Rare Candy, Nugget + Leftovers |
| **Verdanturf Arena** | Challenger & Style Arena (3v3, Lv.24–33) | `861..862` | `0x2A` (`FLAG_STADIUM_ARENA_VERDANTURF_CLEARED`) | Heart Scale, Sitrus Berry, 2× Great Ball |
| **Fallarbor Arena** | Lineage Trial (4v4, Lv.42) & Master Trial (6v6, Lv.58) | `863`, `852` (reused `LEAF`) | `0x2B` (`FLAG_STADIUM_ARENA_FALLARBOR_CLEARED`) | Rare Candy, Nugget + Sitrus Berry |

- **Updated Ranking Formula (`src/battle_util.c`):**
  - 8 Badges (`4 × 8 = 32`), Rivals (`9`), Evil Team (`6`), E4 + Wallace (`19`), Slateport Cups (`5+5+6 = 16`), Verdanturf Arena (`5`), Fallarbor Arena (`5`), Route Trainer Wins (`max 7`) = **`99` max pts**.
  - Undisputed `No. 1` (`CHAMPION`) still requires both `FLAG_SYS_GAME_CLEAR` and `FLAG_STADIUM_CUP_CHAMPION_CLEARED`.
- **Living World Reactivity (`src/field_specials.c`, `data/specials.inc`, `data/event_scripts.s`):**
  - Added `BufferStadiumRankChatter` + `Common_EventScript_StadiumRankChatter` and wired tier-aware NPC reactions across 12 hubs (`OldaleTown`, `PetalburgCity`, `RustboroCity`, `SlateportCity`, `MauvilleCity`, `FallarborTown`, `VerdanturfTown`, `FortreeCity`, `LilycoveCity`, `MossdeepCity`, `SootopolisCity`, `EverGrandeCity_PokemonLeague_1F`).
  - Added `YOUR RANK: No.{STR_VAR_1} ({STR_VAR_2})` highlight below the Top 10 on the Slateport Leaderboard.
- **Upgraded Route Trainers & Ranked Bouts (`src/data/trainer_parties.h`, `src/data/trainers.h`, `src/battle_message.c`):**
  - Upgraded 10 underwhelming route trainers (`Takao`, `Nob1`, `Alberto`, `Jennifer`, `Cristin1`, `Kathleen`, `Shannon`, `Dianne`, `Quincy`, `Halle`) to 3–4 Pokémon squads with 4-move sets, smart AI, and Tier 1/2 variants within regional caps.
  - Added `RANKED BOUT!` broadcast banner for 3+ Pokémon or `Cooltrainer`/`Expert`/`BlackBelt`/`DragonTamer` regular trainers.

### PR #25 Emulator Checks
1. **3-Hub Circuit:** Clear Verdanturf Arena (`0x2A`), Fallarbor Lineage/Master Trials (`0x2B`), and Slateport Quick Sparring; verify healing, prizes, and rank climbs.
2. **Living World Chatter:** Talk to the rank-aware NPCs in Oldale, Petalburg, Rustboro, Slateport, Mauville, Verdanturf, Fallarbor, Fortree, Lilycove, Mossdeep, Sootopolis, and the Pokemon League lobby across different Tiers.
3. **Upgraded Route Trainers & Ranked Bouts:** Battle `Takao`, `Jennifer`, `Dianne`, `Quincy`, `Halle` and verify `RANKED BOUT!` intro, 3–4 mon squads, smart AI, and lineage variants.

## PR #26 — Walkable 4-Stage Circuit Progression & Stadium Trial Gyms

- **4-Stage Circuit Gate API (`include/battle_util.h`, `src/battle_util.c`, `src/field_specials.c`, `data/specials.inc`):**
  - `GetStadiumCircuitStage()` returns `1..4` using `GetNationalPokedexCount(FLAG_GET_CAUGHT)` (so cameos/variants count cleanly), `GetGameStat(GAME_STAT_EGGS_HATCHED)`, and flags `0x2A`, `0x27`, `0x28`, `0x2B`.

| Stage | Unlock Requirements | Unlocks |
| :--- | :--- | :--- |
| **Stage 1** | Default | **Verdanturf Challenger Arena** (`0x2A`), Route 117 Day Care, Gyms 1–3 |
| **Stage 2** | Verdanturf Arena (`0x2A`) + `>= 10` caught | **Slateport Rookie Cup** (`0x27`) & **Quick Sparring** |
| **Stage 3** | Rookie Cup (`0x27`) + `>= 1` Egg hatched + `>= 20` caught | **Slateport Lineage Cup** (`0x28`), **Fallarbor Arena** (`0x2B`), Winona Trial |
| **Stage 4** | Lineage Cup (`0x28`) + Fallarbor Arena (`0x2B`) + `>= 35` caught | **Slateport Champion's Bracket** (`0x29`) |

- **Walkable Early-Game Access (`data/maps/RusturfTunnel/map.json`, `data/maps/RusturfTunnel/scripts.inc`):**
  - Hid `FLAG_HIDE_RUSTURF_TUNNEL_ROCK_2` in `RusturfTunnel_OnTransition` and moved `LOCALID_RUSTURF_TUNNEL_WANDA` to `(25, 5)` (`movement_range = 0`) so players walk straight from **Route 116 → Rusturf Tunnel (`y=4`) → Verdanturf Arena → Route 117 Day Care** on foot (no shuttle warps). Rock 1 at `(24, 5)` remains intact so `HM04 Strength` and Wanda's reunion scene still trigger without softlocks.
- **Stadium Trial Gyms (`data/maps/*_Gym*/scripts.inc`, `data/event_scripts.s`):**
  - Rebranded all 8 Gym Guides as Match Registrars and enforced `CheckStadiumGymReadiness` on each Leader's pre-battle script (bypassed once the badge is earned):
    - Gyms 1–3 (Roxanne/Brawly/Wattson): `5 / 10 / 15` caught
    - Gyms 4–5 (Flannery/Norman): Verdanturf Arena (`0x2A`) + `>= 1` Egg hatched
    - Gym 6 (Winona): Stage 3 (`Rookie Cup` + `1 Egg` + `20` caught)
    - Gyms 7–8 (Tate & Liza/Juan): Lineage Cup (`0x28`) or Fallarbor Arena (`0x2B`) + `25 / 35` caught
- **Signposting (`data/text/birch_speech.inc`, `src/trainer_card.c`):**
  - Updated Birch's intro to outline the full walkable loop and folded `STG X/4` into the Trainer Card back's `NEXT TARGET` line.

### PR #26 Emulator Checks
1. **Rusturf Tunnel Walk-Through:** Walk from Route 116 through Rusturf Tunnel (`y=4`) to Verdanturf Town and Route 117 Day Care before obtaining Rock Smash; later smash Rock 1 `(24, 5)` to confirm `HM04 Strength` still triggers cleanly.
2. **4-Stage Hub Gates:** Verify Verdanturf Arena is open at Stage 1, Slateport Rookie Cup/Sparring require Stage 2, Slateport Lineage Cup and Fallarbor Arena require Stage 3, and Champion's Bracket requires Stage 4 (while Leaderboard stays always accessible).
3. **Gym Trial Readiness:** Test talking to Roxanne (`<5` caught), Flannery (`0` eggs), Winona (`<Stage 3`), and Juan (`<35` caught) to confirm `TRIAL ENTRY LOCKED` prints the exact missing requirement and never blocks post-badge rematches.
4. **Trainer Card & Birch Intro:** Start a New Game (check updated Birch speech) and inspect Trainer Card back (`STG X/4 · TARGET (No.XX)`).

## PR #27 — Early-Game Balance Tune-Up (Route 117 Scaling & Verdanturf Stage 1 Cap)

- **Early-Game Wild Encounters (`src/data/wild_encounters.json`, `src/data/wild_encounters.h`):**
  - `MAP_ROUTE117` land grass rescaled from `Lv. 16–20` → **`Lv. 7–11`** (preserving all 12 slots/species).
  - `MAP_RUSTURF_TUNNEL` (`Lv. 6–9`) and `MAP_ROUTE116` (`Lv. 6–9`) aligned cleanly into the `Lv. 5–9` band.
  - **45 unique land species** available across `Route 101–104`, `Petalburg Woods`, `Route 116`, `Rusturf Tunnel`, and `Route 117` (easily supporting 5 / 10 / 15 caught milestones on foot).
- **Route 117 Trainers (`src/data/trainer_parties.h`):**
  - Rescaled `Dylan1`, `Maria1`, `Melina`, `Brandi` (`Lv. 17` → `Lv. 13`), `Derek` (`Lv. 16` → `Lv. 12`), `AnnaAndMeg1` (`Lv. 15/17` → `Lv. 12/14`), and `Aisha` (`Lv. 17` → `Lv. 14`), keeping `Isaac1` & `Lydia1` at `Lv. 11` (all `<= Lv. 14`).
- **Verdanturf Stage 1 & Slateport Stage 2 Alignment (`src/data/trainer_parties.h`, `data/maps/*BattleTentLobby/scripts.inc`):**
  - `sParty_StadiumVerdanturf1`: `Lv. 12–15` (`Taillow 12`, `Ralts 13`, `Slakoth 15`)
  - `sParty_StadiumVerdanturf2`: `Lv. 16–19` (`Wingull 16`, `Slowpoke 17`, `Grovyle 19`)
  - `sParty_StadiumSparring` (Slateport Stage 2): `Lv. 24–28` (`Electrike 24`, `Breloom 26`, `Numel 28`)

### PR #27 Emulator Checks
1. **Route 116 → Rusturf → Route 117 Wild Curve:** Walk from Route 116 (`Lv. 6–9`) through Rusturf Tunnel (`Lv. 6–9`) into Route 117 (`Lv. 7–11`) and confirm smooth level progression with zero Lv. 16–20 spikes.
2. **Route 117 Trainers & Verdanturf Arena:** Battle Route 117 trainers (`Lv. 11–14`) and clear Verdanturf Arena (`Lv. 12–19`) at Stage 1 before leaving for Brawly/Slateport.
3. **Slateport Quick Sparring:** Unlock Stage 2 and battle `TRAINER_STADIUM_SPARRING` (`Lv. 24–28`).

## PR #28 — The Lineage Boom: 4-Arc Narrative, Rival Progression & Broadcast Dialogue Overhaul (`codex/lineage-boom-narrative`)
- **4-Arc Premise & Season Broadcast Echo (`data/text/birch_speech.inc`, `src/field_specials.c`, `data/specials.inc`, `data/event_scripts.s`):**
  - Prof. Birch's opening speech introduces the **Lineage Boom** (`43` Lineage Variants emerging across wild habitats and Day Care hatcheries) and Hoenn's **First Open Stadium Circuit** (`No. 100 -> No. 1` across `4 Broadcast Arcs`).
  - Added `BufferStadiumArcBroadcast` and `CheckStadiumChampionStatus` specials, wiring `Common_EventScript_StadiumRankChatter` and League lobby chatter to broadcast the active Arc (`Arc 1: Open Qualifier`, `Arc 2: Lineage Awakening`, `Arc 3: Contender's Gauntlet`, `Arc 4: Undisputed No. 1`) and post-crown celebrations.
- **Named 4-Arc Signposting (`include/battle_util.h`, `src/battle_util.c`, `src/trainer_card.c`, `data/maps/*`):**
  - Added `GetStadiumArcName(u8 stage)` returning `"ARC 1: OPEN QUALIFIER"`, `"ARC 2: LINEAGE AWAKENING"`, `"ARC 3: CONTENDER'S GAUNTLET"`, and `"ARC 4: UNDISPUTED No. 1"`.
  - Updated Trainer Card back (`ARC X · TARGET (XX)`), `RusturfTunnel` (`QUALIFIER SHORTCUT`), and clear broadcasts at `Verdanturf`, `Slateport`, and `Fallarbor`.
- **Recurring Cast Arcs (`Scott`, `Brendan`/`May`, `Wally`):**
  - **Scott (Commissioner):** Guides each Arc transition at `Verdanturf`, `Slateport`, `Fallarbor`, and `EverGrandeCity_PokemonLeague_1F`.
  - **Brendan / May:** Tracks the ladder climb across `Route 103` (`No. 72`), `Route 110` (`No. 54`), `Route 119` (`No. 34`), and `LilycoveCity` (`No. 20`).
  - **Wally:** Evolves from eager challenger in `MauvilleCity` to `Rank No. 9 MASTER CLASS` gatekeeper in `VictoryRoad_1F`.
- **Bosses & After-the-Buzzer Beats (All 8 Gym Trials, Elite Four & Champion Wallace):**
  - Updated pre-battle, defeat, and post-battle lines for all 8 Gym Leaders (`Roxanne`, `Brawly`, `Wattson`, `Flannery`, `Norman`, `Winona`, `Tate & Liza`, `Juan`), all 4 Elite Four (`Sidney`, `Phoebe`, `Glacias`, `Drake`), and `Wallace` (branching on `CheckStadiumChampionStatus` when the `Champion's Bracket` still remains vs. when crowned Undisputed World Champion `No. 1`).

### PR #28 Emulator Checks
1. **New Game Premise & Rusturf Signpost:** Confirm Prof. Birch's intro mentions the Lineage Boom / No. 100 start cleanly with no textbox overflow, and check the `QUALIFIER SHORTCUT` sign in Rusturf Tunnel.
2. **Scott & Rival/Wally Ladder Dialogue:** Talk to Scott across Verdanturf/Slateport/Fallarbor/League 1F and fight May/Brendan (`Route 103`, `110`, `119`, `Lilycove`) and Wally (`Mauville`, `Victory Road`) to confirm clean wrapping and accurate rank references.
3. **Trainer Card & Broadcast Chatter:** Check the Trainer Card back (`ARC X · TARGET (XX)`) and talk to town Rank Chatter NPCs across Arc transitions.
4. **Gym / E4 / Wallace Post-Match Beats:** Defeat a Gym Leader, Elite Four member, and Wallace (both before and after clearing the Champion's Bracket) to verify branching post-match dialogue.

## PR #29 — Stadium Cinema Pass: Battle Camera Juice, Broadcast Audio, UI Polish & Ace Staging (`codex/stadium-cinema-pass`)
- **Broadcast Audio & Cup/Arena BGM Escalation (`src/pokemon.c`, `src/battle_script_commands.c`, `data/battle_scripts_1.s`):**
  - Assigned distinct high-energy vanilla battle BGM in `GetBattleBGM()`:
    - `Verdanturf Challenger` (`TRAINER_STADIUM_VERDANTURF_1/2`): `MUS_VS_GYM_LEADER`
    - `Slateport Sparring & Rookie Cup` (`TRAINER_STADIUM_SPARRING`, `ROOKIE_1/2`): `MUS_VS_RIVAL`
    - `Slateport Lineage Cup & Fallarbor Master Trials` (`LINEAGE_1/2`, `FALLARBOR_1/2`): `MUS_VS_FRONTIER_BRAIN`
    - `Champion's Bracket` (`CHAMPION_1/2`): `MUS_VS_CHAMPION`
  - Added non-blocking SFX cues: `SE_SHINY` on Lineage Variant send-outs, `SE_PIN` tension sting on opponent/player last-Pokémon send-outs in boss bouts, `SE_EFFECTIVE` accent on non-SE critical hits, `SE_APPLAUSE` on boss match finishes, and `MUS_LEVEL_UP` fanfare inside `BattleScript_StadiumRankUp`.
- **Battle Camera Shake & Dynamic Lighting (`src/battle_anim.c`, `include/battle_anim.h`, `src/battle_main.c`, `src/battle_script_commands.c`):**
  - Added self-destroying `Task_StadiumCameraShake` / `StartStadiumCameraShake(frames, strength)` using decaying `gBattle_BG3_X` / `gBattle_BG3_Y` terrain offsets (keeping BG0/BG1 textboxes and healthboxes rock-solid) plus vertical jitter (`shake >> 1`) in `VBlankCB_Battle`.
  - Added brief `BeginNormalPaletteFade(PALETTES_BG, ...)` stage lighting accents for Final Ace Spotlight (`RGB(4, 4, 8)`), Lineage Variant Reveals (`RGB(28, 31, 22)`), and Match Finish KOs (`RGB(31, 30, 20)`).
  - Guaranteed cleanup of `gBattle_BG3_X`, `gBattle_BG3_Y`, `REG_OFFSET_BG3HOFS/VOFS`, and stadium impact/mood flags in both `CB2_QuitRecordedBattle` and `ReturnFromBattleToOverworld`.
- **Broadcast Callouts & Frontend Polish (`src/battle_message.c`, `src/trainer_card.c`, `src/title_screen.c`):**
  - Punchier broadcast lines (all `<= 38` chars): `"FIRST BLOOD ON THE BOARD!"`, `"MAJOR MOMENTUM SWING!"`, `"DOWN TO THE FINAL POKéMON!"`, `"THE BATTLEFIELD JUST SHIFTED!"`, `"HANGING ON BY A THREAD!"`, `"DOWN GOES THE ACE!"`.
  - Compacted Trainer Card back target format (`"NEXT"` + `"A{STR_VAR_1} · {STR_VAR_2} ({STR_VAR_3})"`) so worst-case `TATE & LIZA` / `CHAMPION CUP` lines never clip.
  - Updated `SpriteCB_PressStartCopyrightBanner` in `src/title_screen.c` to a sharper 20-on / 12-off blink cadence.

### PR #29 Emulator Checks
1. **Cup/Arena BGM & RankUp Fanfare:** Enter Verdanturf Arena (`MUS_VS_GYM_LEADER`), Slateport Rookie (`MUS_VS_RIVAL`), Lineage/Fallarbor (`MUS_VS_FRONTIER_BRAIN`), and Champion's Bracket (`MUS_VS_CHAMPION`), then confirm `MUS_LEVEL_UP` fanfare fires on `RANK UP!`.
2. **Camera Shake, Ace Spotlight & Cleanup:** Trigger a critical/heavy hit, send out a Lineage Variant, drop a boss to their final Ace, and win the match—confirm BG3 shakes without moving healthboxes, flashes reset smoothly, and overworld scrolling has zero residual offset after battle exit / whiteout.
3. **Announcer Callouts & Trainer Card Back:** Verify punchy announcer lines fit cleanly on one line and Trainer Card back `NEXT` target line (`TATE & LIZA`, `CHAMPION CUP`) has zero right-edge clipping.
4. **Title Screen Blink:** Confirm Press Start blinks crisply (20 frames on / 12 off) with zero sprite artifacts.

## PR #30 — Grand Stadium Showcase: Internal Battle Dome, Frontier & Contest Asset Overhaul (`codex/grand-stadium-showcase`)
- **Battle Frontier Transitions & Per-Hub Arena Staging (`src/battle_setup.c`, `src/battle_bg.c`):**
  - Repurposed vanilla Frontier battle transitions in `GetTrainerBattleTransition()`:
    - `Verdanturf Challenger`: `B_TRANSITION_FRONTIER_CIRCLES_MEET`
    - `Slateport Sparring / Rookie Cup`: `B_TRANSITION_FRONTIER_LOGO_WIGGLE`
    - `Slateport Lineage Cup`: `B_TRANSITION_FRONTIER_SQUARES_SPIRAL`
    - `Fallarbor Master Trials`: `B_TRANSITION_FRONTIER_CIRCLES_SYMMETRIC_SPIRAL`
    - `Champion's Bracket`: `B_TRANSITION_FRONTIER_LOGO_WAVE`
  - Added distinct per-hub arena palette contrast tints in `ApplyStadiumArenaPaletteTint()` (`Verdanturf` emerald-teal, `Slateport Rookie/Sparring` coastal cyan, `Slateport Lineage` royal indigo-gold, `Fallarbor` ember-gold, `Champion's Bracket` championship spotlight).
- **Visual Stadium Circuit Bracket Viewer (`src/field_specials.c`, `data/specials.inc`, `data/maps/*BattleTentLobby/scripts.inc`):**
  - Added standalone read-only `ShowStadiumBracketViewer` (`AddWindow` / `DrawStdWindowFrame` / `PutWindowTilemap` / `CopyWindowToVram`, closed cleanly via `A`/`B` with full `ClearStdWindowAndFrameToTransparent` + `RemoveWindow` + `DestroyTask` + `ScriptContext_Enable()`).
  - Displays current `ARC`, `Rank No.XX`, `Tier`, all 5 Cups/Arenas with live `OK` / `OPEN` / `LOCK` tags, and next ranked target.
  - Wired onto the existing `RulesBoard` `bg_event` at `(4, 5)` in `Verdanturf`, `Slateport`, and `Fallarbor` Battle Tent Lobbies (zero warp/collision changes).
- **Contest Hall / Hall of Fame Celebration FX & Fanfare (`src/battle_anim.c`, `include/battle_anim.h`, `src/battle_script_commands.c`, `data/battle_scripts_1.s`):**
  - Repurposed internal `gConfetti_Gfx` / `gConfetti_Pal` (`graphics/misc/confetti.png`) in self-cleaning `Task_StadiumConfettiBurst` / `StartStadiumConfettiBurst(count)` (destroys all sprites, frees tiles/palette under `TAG_STADIUM_CONFETTI = 0xD240`, and destroys task cleanly after 64 frames).
  - Triggered 6-piece confetti sparkles on Lineage Variant debuts and 10-piece celebration bursts on boss/Cup match finishes.
  - Upgraded `BattleScript_StadiumRankUp` fanfare to `MUS_CONTEST_WINNER`.
- **Hub Lobby Atmosphere (`data/maps/*BattleTentLobby/map.json`):**
  - `VerdanturfTown_BattleTentLobby`: `MUS_B_ARENA`
  - `SlateportCity_BattleTentLobby`: `MUS_B_DOME_LOBBY`
  - `FallarborTown_BattleTentLobby`: `MUS_B_DOME`

### PR #30 Emulator Checks
1. **Lobby BGM & Bracket Viewer:** Enter Verdanturf (`MUS_B_ARENA`), Slateport (`MUS_B_DOME_LOBBY`), and Fallarbor (`MUS_B_DOME`) Battle Tent Lobbies; interact with the Rules Board at `(4, 5)` to verify the live Bracket Viewer opens cleanly, shows accurate `OK/OPEN/LOCK` statuses, and closes on A/B with zero VRAM/tile leaks.
2. **Frontier Transitions & Arena Tints:** Start each Cup/Arena tier and verify its unique Frontier intro transition and per-hub arena tint.
3. **Confetti FX & `MUS_CONTEST_WINNER`:** Send out a Lineage Variant (6-piece burst) and win a boss/Cup match (10-piece burst + `SE_APPLAUSE` + `MUS_CONTEST_WINNER` on `RANK UP!`), confirming all confetti sprites disappear cleanly before returning to the overworld.

## PR #31 — Open Circuit Draft Desk: 9-Choice Starter Board & Lab Registration (`codex/draft-desk-starter-board`)
- **9-Choice Expanded Draft Board (`include/starter_choose.h`, `src/starter_choose.c`, `src/field_specials.c`, `data/specials.inc`):**
  - Added `STADIUM_DRAFT_COUNT = 9` and `GetStadiumDraftSpecies(u8 index)` keeping `sStarterMon[3]` / `GetStarterPokemon(0..2)` untouched for `credits.c` and `IsStarterInParty()`.
  - Built standalone 3x3 window UI `ShowStadiumDraftBoard` (`AddWindow` / `DrawStdWindowFrame` / `CopyWindowToVram`, DPAD selection, `A` draft, `B` cancel returning `9`, full cleanup on exit):
    - **Hoenn Icons:** `SPECIES_TREECKO` (0), `SPECIES_TORCHIC` (1), `SPECIES_MUDKIP` (2)
    - **Kanto Icons:** `SPECIES_BULBASAUR` (3), `SPECIES_CHARMANDER` (4), `SPECIES_SQUIRTLE` (5)
    - **Lineage Prospects:** `SPECIES_EEVEE` (6), `SPECIES_LARVITAR` (7), `SPECIES_BELDUM` (8 — already has `TAKE DOWN`, `FLASH CANNON`, `BULLET PUNCH`, `AUTOTOMIZE` at Lv. 1)
  - Grants selected prospect at **Lv. 5** via `ScriptGiveMon(species, 5, ITEM_NONE, 0, 0, 0)` (handles party placement + Pokédex Seen/Caught), sets `FLAG_SYS_POKEMON_GET`, maps `VAR_STARTER_MON = cursor % 3` (strictly `0..2` for Brendan/May Route 103/110/119/Lilycove teams), buffers species name in `gStringVar1`, and plays `SE_SHINY`.
- **Route 101 Chase Bypass & Birch's Lab Registration Desk (`data/scripts/new_game.inc`, `data/maps/Route101/scripts.inc`, `data/maps/LittlerootTown/scripts.inc`, `data/maps/LittlerootTown_ProfessorBirchsLab/scripts.inc`, `data/maps/Route103/scripts.inc`):**
  - Keeps Birch visible in the Lab from the start and hides Route 101's Zigzagoon/Birch/bag rescue scene (`FLAG_RESCUED_BIRCH`, `FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE`, `FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG`, `FLAG_HIDE_ROUTE_101_ZIGZAGOON`, `VAR_ROUTE101_STATE = 3`).
  - Littleroot Town's north exit nudges starterless players gently into the Lab Draft Desk without teleporting the Twin sprite.
  - Drafting in Birch's Lab immediately plays `MUS_OBTAIN_ITEM` (*"DRAFTED! {STR_VAR_1} registered to Rank No.100!"*), offers nickname, grants **Pokédex** + **5x Poké Balls**, sets `FLAG_ADVENTURE_STARTED`, `VAR_BIRCH_LAB_STATE = 5`, `VAR_LITTLEROOT_TOWN_STATE = 3`, `VAR_OLDALE_TOWN_STATE = 1`, `VAR_LITTLEROOT_RIVAL_STATE = 4`, and hides the rival in their bedroom.
  - Guarded `Route103_EventScript_RivalEnd` (`call_if_lt VAR_BIRCH_LAB_STATE, 5`) so beating the rival on Route 103 never rewinds `VAR_BIRCH_LAB_STATE` back to `4` or re-triggers the Lab Pokédex cutscene.

### PR #31 Emulator Checks
1. **New Game → Birch's Lab:** Walk straight into Prof. Birch's Lab (no Route 101 chase), confirm north exit nudges you back before drafting, and talk to Birch to open the 3x3 9-Pick Draft Desk.
2. **Draft Controls & Cancel:** Test DPAD navigation across all 9 picks (verifying role/type footer updates), cancel with `B`, re-open, and draft a Kanto/Prospect pick (`CHARMANDER`, `EEVEE`, `LARVITAR`, or `BELDUM`).
3. **Registration & Rewards:** Confirm Lv. 5 mon arrives with `FLAG_SYS_POKEMON_GET`, Pokédex entry (Seen & Caught), Pokédex + 5x Poké Balls, and Running Shoes outside the Lab.
4. **Route 101 → Oldale → Route 103:** Confirm Route 101 grass encounters work immediately with zero Zigzagoon cutscene, Oldale opens cleanly, Route 103 rival battle launches correctly, and re-entering Birch's Lab afterwards does NOT replay the Pokédex cutscene.

## PR #32 — Broadcast Camera Pass: Letterboxing, Whip-Pans, Affine Zoom, Intro Sweep & H-Blank Effects (`codex/broadcast-camera-fx`)
- **All 5 GBA Hardware Camera Effects (`include/battle_anim.h`, `src/battle_anim.c`):**
  1. **Cinematic Letterboxing (`StartStadiumLetterbox`):** Uses `WIN0` (`REG_WIN0H/V`, `WININ_WIN0_ALL`, `WINOUT_WIN01_BG0`, `DISPCNT_WIN0_ON`) to smoothly slide top/bottom black cinema bars (`8–24px`) while keeping BG0 textboxes readable; saves and restores prior `WIN0/WIN1/WININ/WINOUT/DISPCNT` registers on exit.
  2. **Whip-Pans (`StartStadiumWhipPan`):** Smooth ease-in/ease-out horizontal scroll on `sStadiumWhipPanX`, layered additively with PR #29's `gBattle_BG3_X` shake inside `VBlankCB_Battle` (`gBattle_BG3_X - GetStadiumImpactShake() + GetStadiumCameraOffsetX()`).
  3. **Affine Sprite Zoom (`StartStadiumSpriteZoom`):** Safely allocates a matrix via `AllocOamMatrix()` (no-ops if busy or sprite already affine), scales smoothly up to `105%–125%` (`0x100 -> inv Q8.8 -> 0x100`), restores `ST_OAM_AFFINE_OFF`, and frees the matrix via `FreeOamMatrix()`.
  4. **Broadcast Intro Sweep (`src/battle_main.c` `BattleIntroRecordMonsToDex`):** Runs once before Turn 1 on official boss/Cup/Rival/E4 battles (`StartStadiumLetterbox(28, 16)`, `StartStadiumWhipPan(1, 34, 18)`, `StartStadiumScanlineAccent(1, 34)`); never runs on wild grass battles.
  5. **H-Blank Scanline Accent (`StartStadiumScanlineAccent`):** Guards against `gScanlineEffect.state != 0` and duplicate tasks; Mode `0` applies subtle alternating `±2px` speed-line warp on crit/KO impacts, Mode `1` applies gentle lower-arena perspective drift (`vcount >= 80`) during Intro Sweep / Final Ace spotlight. Restores `SetHBlankCallback(NULL)` and `DisableInterrupts(INTR_FLAG_HBLANK)`.
- **Guaranteed Hardware Cleanup (`ResetStadiumCameraFX`):**
  - Destroys all 4 camera tasks, restores saved `WIN*` / `DISPCNT` registers, frees any active affine zoom matrix, clears `SetHBlankCallback(NULL)` + `DisableInterrupts(INTR_FLAG_HBLANK)`, zeroes `sStadiumWhipPanX`, `gBattle_BG3_X`, `gBattle_BG3_Y`, `REG_OFFSET_BG3HOFS/VOFS`, and clears `stadiumImpactFrames`/`stadiumImpactDarken`/`stadiumArenaMoodFrames`.
  - Called in both `CB2_QuitRecordedBattle` and `ReturnFromBattleToOverworld`.
- **Triggers Wired (`src/battle_script_commands.c`):**
  - **Final Ace Send-Out:** Letterbox (`24f, 18px`), Whip-Pan, Affine Zoom (`118%`), Mode `1` floor drift.
  - **Lineage Variant Debut:** Letterbox (`18f, 16px`), Affine Zoom (`115%`) paired with PR #30 confetti burst.
  - **Heavy / Critical Hits:** Whip-Pan toward target; criticals also add Affine Zoom (`116%`) and Mode `0` speed-line warp.
  - **Boss/Cup Finishing KO:** Letterbox (`28f, 20px`) + Mode `0` speed-line warp paired with applause/confetti.

### PR #32 Emulator Checks
1. **Broadcast Intro Sweep:** Enter a Gym, Rival, or Cup bout and verify the smooth pan + slim letterbox bars + gentle lower-floor drift ease cleanly to center before Turn 1. Confirm wild grass battles skip the sweep.
2. **Letterbox Readability:** During an Ace reveal or Variant debut, confirm dialogue on BG0 remains legible inside the black bars and bars slide fully out afterward.
3. **Affine Zoom & Matrix Safety:** Trigger critical hits and Variant debuts in Single and Double Battles (e.g., Tate & Liza); confirm sprites scale crisply (`115–118%`) and return cleanly to `100%` with no stuck stretched sprites.
4. **Whip-Pan + Shake Layering:** Confirm whip-pan and camera shake feel smooth together without fighting or leaving a permanent horizontal offset.
5. **Whiteout / Forfeit / Battle End Cleanup:** Exit battles via win, loss, forfeit, and whiteout; verify zero residual letterboxing, BG3 drift, H-Blank flicker, or corrupted windows in the overworld.

## PR #33 — Anime Move Impact Pass: Elemental Stage Lighting, Hitstop, Power-Scaled Camera Choreography, Multi-Beat Signatures & Audio Layering (`codex/anime-move-impact-pass`)
- **17-Type Elemental Stage Lighting (`include/battle_anim.h`, `src/battle_anim.c`):**
  - Added `GetStadiumElementalColor(u8 moveType)` covering all 17 Gen 3 types (`TYPE_NORMAL`..`TYPE_DARK`) and `StartStadiumElementalFlash(moveType, holdFrames, intensity)` / `Task_StadiumElementalFlash` using `BeginNormalPaletteFade(PALETTES_BG, ...)` with duplicate-task and `gPaletteFade.active` guards.
  - Type palette map: `FIRE (31,10,2)`, `WATER (4,14,31)`, `ELECTRIC (31,29,6)`, `GRASS (6,28,10)`, `ICE (14,28,31)`, `FIGHTING (30,16,4)`, `POISON (20,6,26)`, `GROUND (24,17,6)`, `FLYING (18,23,30)`, `PSYCHIC (30,10,22)`, `BUG (18,28,6)`, `ROCK (22,18,12)`, `GHOST (10,6,22)`, `DRAGON (16,10,30)`, `DARK (6,6,10)`, `STEEL (20,24,28)`, `NORMAL (31,31,28)`.
- **Bounded Anime Hitstop (`StartStadiumHitstop`):**
  - Unified with PR #29's `gBattleStruct->stadiumImpactFrames`, clamped to max `8` frames (`2f` wild, `3f` Tier 1, `5f` Tier 2, `8f` boss KO).
- **Power-Scaled Choreography Dispatcher (`TriggerStadiumMoveChoreography` in `src/battle_anim.c` & `Cmd_hitanimation` in `src/battle_script_commands.c`):**
  - **Tier 0 (`< 80 BP`, neutral):** `2px` micro-shake only (`StartStadiumCameraShake(3, 1)`).
  - **Tier 1 (`80–109 BP` or Super-Effective):** BG3 shake + directional whip-pan (`14f, 10px`) + target zoom (`112%`) + subtle elemental flash (`10f, intensity 6`) + hitstop (`2–3f`) + non-SE `SE_EFFECTIVE` accent.
  - **Tier 2 (`>= 110 BP`, Critical Hit, or KO):** Heavy shake + letterbox (`22f, 16px`, skipped on non-KO wilds) + Mode 0 speed-line warp (`18f`) + whip-pan (`18f, 16px`) + target zoom (`120%`) + full elemental flash (`16f, intensity 10`) + hitstop (`5–8f`) + `SE_PIN` on non-SE crits; boss/Cup KOs add `StartStadiumConfettiBurst(10)` + `SE_APPLAUSE`.
- **16 Flagship Multi-Beat Signatures (`data/battle_anim_scripts.s`):**
  - Added lean Wind-Up / Impact accents (verified `playsewithpan`, `simple_palette_blend`, `AnimTask_HorizontalShake`) to `Move_FIRE_BLAST`, `Move_EARTHQUAKE`, `Move_BRICK_BREAK`, `Move_PSYCHIC`, `Move_THUNDER`, `Move_SOLAR_BEAM`, `Move_BLIZZARD`, `Move_HYDRO_PUMP`, `Move_SLUDGE_BOMB`, `Move_MEGAHORN`, `Move_CROSS_CHOP`, `Move_IRON_TAIL`, `Move_SHADOW_BALL`, `Move_HYPER_BEAM`, `Move_DRAGON_CLAW`, and `Move_OVERHEAT`.
- **Cleanup:** `ResetStadiumCameraFX()` now also destroys `Task_StadiumElementalFlash` and clears `sElementalFlashActive` and `sStadiumHitstopFrames`.

### PR #33 Emulator Checks
1. **Elemental Domain Flashes:** Test Fire, Water, Electric, Psychic, Ghost, and Dragon attacks (`>= 80 BP` and `>= 110 BP`) and confirm BG-only type tinting returns cleanly to the arena palette with zero permanent dimming.
2. **Tier 0 / 1 / 2 Scaling:** Compare a routine move (`< 80 BP`), a heavy/SE move (`80–109 BP`), and a `>= 110 BP` / crit / KO move; confirm hitstop stays snappy (`<= 8f`) and never stalls HP drain.
3. **16 Flagship Wind-Ups:** Spot-check `HYPER BEAM`, `FIRE BLAST`, `EARTHQUAKE`, `SHADOW BALL`, `DRAGON CLAW`, and `OVERHEAT` to confirm crisp Wind-Up beats with zero hung animations or audio clipping.
4. **Boss KO & Cleanup:** Finish a Gym/Cup bout with a Tier 2 move; confirm confetti + applause + speed-line warp + letterbox all clean up completely on return to the overworld.

## PR #34 — Progression & Narrative Cohesion Polish (`codex/narrative-cohesion-polish`)
- **5 Surgical Story & Signposting Fixes:**
  1. **`GetStadiumNextRankedTarget()` (`src/battle_util.c`):** Added `FLAG_STADIUM_ARENA_VERDANTURF_CLEARED` (`VERDANTURF`, `Rank 52`) right after `FLAG_BADGE01_GET`, and moved `!hasLineageOrFallarbor` (`LINEAGE CUP`, `Rank 12`) **above** `FLAG_BADGE07_GET` (`TATE & LIZA`) so the Trainer Card and Bracket Viewer always match `CheckStadiumGymReadiness()`.
  2. **Wanda's Rusturf Tunnel Dialogue (`data/maps/RusturfTunnel/scripts.inc`):** Replaced `RusturfTunnel_Text_BoyfriendOnOtherSideOfRock` so Wanda celebrates the open `QUALIFIER SHORTCUT` straight east to `VERDANTURF ARENA` and the `ROUTE 117 DAY CARE`.
  3. **Day Care Sign (`data/maps/Route117/scripts.inc`):** Added `"Hatch 1 Egg to qualify for\nFLANNERY, NORMAN & STAGE 3!"` so players aren't surprised later in Lavaridge.
  4. **May/Brendan `ChampionsRoom` Cameo (`data/maps/EverGrandeCity_ChampionsRoom/scripts.inc`):** Rewrote `MayAdvice`, `MayItsAlreadyOver`, `BrendanAdvice`, and `BrendanYouveWon` to react to the live Stadium broadcast and echo Wallace's handoff to Slateport's `CHAMPION'S BRACKET` for `Rank No.1`.
  5. **Unused Birch-Rescue Line (`data/maps/LittlerootTown/scripts.inc`):** Rewrote `LittlerootTown_Text_YouSavedBirch` to `"Good luck on the Stadium Circuit!\nClimb to Rank No.1!"`.

## PR #35 — Expanded 27-Pick Draft Desk & Early Wild Battle Juice (`codex/expanded-draft-wild-juice`)
- **27-Pick Paged Draft Desk (`include/starter_choose.h`, `src/starter_choose.c`, `src/field_specials.c`, `data/maps/LittlerootTown_ProfessorBirchsLab/scripts.inc`):**
  - Expanded `STADIUM_DRAFT_COUNT` to `27` (`3` pages × `9` choices), navigated with `L`/`R` (`PAGE 1/3`..`3/3`, `SE_SELECT` on flip, `SE_SHINY` on draft, cancel returns `27`):
    - **Page 1 — Starter Icons:** `TREECKO`, `TORCHIC`, `MUDKIP`, `BULBASAUR`, `CHARMANDER`, `SQUIRTLE`, `CHIKORITA`, `CYNDAQUIL`, `TOTODILE`
    - **Page 2 — Stadium Classics:** `EEVEE`, `LARVITAR`, `BELDUM`, `RALTS`, `ARON`, `TRAPINCH`, `BAGON`, `SLAKOTH`, `DUSKULL`
    - **Page 3 — Wildcards & Tactics:** `ABRA`, `GASTLY`, `GROWLITHE`, `MAGNEMITE`, `ELEKID`, `MAGBY`, `DRATINI`, `HERACROSS`, `SCYTHER`
  - Maps `VAR_STARTER_MON = globalIdx % 3` (`0..2`) for full Brendan/May rival compatibility.
  - Added `UpgradeStadiumDraftStarterLoadout()` so all 27 Lv. 5 starters leave Birch's Lab with a fun, authentic STAB/signature slot 0–1 loadout (e.g., `EEVEE`: `QUICK ATTACK` + `SAND ATTACK`, `ABRA`: `CONFUSION` + `QUICK ATTACK`, `BELDUM`: `BULLET PUNCH` + `METAL CLAW`).
- **Early Wild Battle & Catching Juice (`src/battle_anim.c`, `src/battle_message.c`, `src/battle_script_commands.c`):**
  - Upgraded Tier 0 (`< 80 BP`, neutral) in `TriggerStadiumMoveChoreography()` to a crisp micro-choreography beat: `4px` shake + `8f, 6px` whip-pan + `106%` attacker punch-in zoom + `2f` hitstop.
  - Lowered subtle elemental flash threshold to `>= 40 BP` non-`NORMAL` (`intensity = 4`, `8f`) and `>= 50 BP` `NORMAL` (`intensity = 3`, `8f`).
  - Added `StartStadiumSpriteZoom(opp, 110, 12)` + `SE_SHINY` chime on newly caught Spark/Variant wild Pokémon, and live `"Circuit Dex: X / {next_gate} caught!"` milestone feedback (`5, 10, 15, 20, 25, 35`) on standard catches below `35`.

## PR #37 — Radical Non-Vanilla Opening: Visual 36-Pick Draft, Lab Exhibition Bout, Live Commentary & Route Overhaul (`codex/radical-stadium-opening`)
- **Visual 36-Pick Draft Desk (`include/starter_choose.h`, `src/starter_choose.c`, `src/field_specials.c`):**
  - Expanded `STADIUM_DRAFT_PAGES` to `4` (`STADIUM_DRAFT_COUNT = 36`), adding **Page 4 — Powerhouses & Niche:** `SHROOMISH`, `CARVANHA`, `HOUNDOUR`, `PHANPY`, `SWINUB`, `SKARMORY`, `SLOWPOKE`, `SNORUNT`, `AERODACTYL`.
  - Added live front sprite preview (`CreateMonPicSprite_HandleDeoxys` / `FreeAndDestroyMonPicSprite`), species cry playback (`PlayCry_Normal`) on cursor moves and page flips, **`SELECT`** random pick, and live footer showing Type, 2 opening moves, and starter held item.
  - Granted every drafted Lv. 5 starter a fitting held item via `SetMonData(mon, MON_DATA_HELD_ITEM, &held)` in `UpgradeStadiumDraftStarterLoadout()`, while keeping `VAR_STARTER_MON = globalIdx % 3` (`0..2`) and full VRAM/OAM cleanup on `A` confirm and `B` cancel.
- **Immediate Lab Exhibition Scrimmage (`include/constants/opponents.h`, `include/constants/flags.h`, `src/data/trainers.h`, `src/data/trainer_parties.h`, `src/pokemon.c`, `src/battle_setup.c`, `src/battle_bg.c`, `src/battle_main.c`, `data/maps/LittlerootTown_ProfessorBirchsLab/scripts.inc`):**
  - Repurposed unused slot `853` (`TRAINER_BRENDAN_PLACEHOLDER`) as `TRAINER_STADIUM_LAB_AIDE` (`LAB AIDE`, Lv. 4 `SPECIES_EEVEE` replacing the vanilla Lv. 5 `GROUDON` placeholder), keeping `TRAINERS_COUNT <= 864`.
  - Added one-time lose-safe opening 1v1 exhibition bout (`FLAG_STADIUM_LAB_SCRIMMAGE_DONE = 0x2C`) with `MUS_B_ARENA`, `B_TRANSITION_FRONTIER_LOGO_WIGGLE`, broadcast letterbox/whip-pan intro, blue arena tint, full post-bout heal, and win (`1x POTION + 5x POKE_BALL`) / consolation (`3x POKE_BALL`) rewards.
  - Updated Birch's Aide greeting to reference the `36-Pick Draft Desk`.
- **Early-Game Battle Feel & Live Commentary (`src/battle_message.c`, `src/battle_main.c`, `src/data/trainer_parties.h`):**
  - Sharpened Stadium announcer lines (`"First strike! Momentum shifts!"`, `"Unstoppable momentum swing!"`, `"Final fighter! All on the line!"`, `"The battlefield just shifted!"`).
  - Added `StartStadiumSpriteZoom` + `StartStadiumElementalFlash` on wild lineage sparks (`114%`, `16f`, `intensity 6`) and rare variant cameos (`116%`, `20f`, `intensity 8`) in `BattleIntroPrintWildMonAttacked`.
  - Upgraded early-route trainer teams (`sParty_Billy`, `sParty_Allen`, `sParty_Tiana`, `sParty_Rick`) into thematic 2–3 mon mini-squads with zero Zigzagoon/double-Wurmple filler.
- **Early Route Atmosphere, BGM & Sponsor Drop Loop (`src/data/wild_encounters.json`, `src/field_specials.c`, `data/specials.inc`, `data/maps/Route102/map.json`, `data/maps/Route103/map.json`):**
  - Curated `MAP_ROUTE101..104` land pools (trimming Zigzagoon/Wurmple/Wingull bloat, adding early `MAREEP`, `NIDORAN_M/F`, `ABRA`, `PSYDUCK`, `SHELLDER`, `POLIWAG`, `SHROOMISH`, `HOPPIP`, and rare 5% `EEVEE` on Route 101 while keeping `RALTS` at 20% and PR #4's `EXPECTED_RATES` intact).
  - Added `CheckStadiumSponsorDrop` (persistent flags `0x2D`–`0x2F`) paying out bonus gear at Birch's Lab for `5`, `10`, and `15` caught species (`5x POKE_BALL`, `3x GREAT_BALL`, `1x SUPER_POTION`).
  - Updated `Route102` BGM to `MUS_ROUTE104` and `Route103` BGM to `MUS_ROUTE110` for immediate sonic variety leaving Littleroot Town.

### PR #37 Emulator Checks
1. **36-Pick Draft Desk:** Flip across Pages 1–4 (`L`/`R`), press `SELECT` for random pick, verify front sprite + cry update cleanly with zero VRAM/OAM leak on both `A` confirm and `B` cancel, and confirm the starter holds its advertised item.
2. **Lab Exhibition Scrimmage:** Confirm both win and loss paths heal the player, return cleanly to Birch's Lab without whiteout, award the right Balls/Potion, and set `FLAG_STADIUM_LAB_SCRIMMAGE_DONE` so it runs once.
3. **Sponsor Drops:** Talk to Birch after reaching `5`, `10`, and `15` caught species and verify each reward triggers exactly once.
4. **Early Routes & Battle Juice:** Walk Route 101 -> 102 -> 103 confirming BGM shifts (`MUS_ROUTE101`, `MUS_ROUTE104`, `MUS_ROUTE110`), wild sparks trigger zoom+flash intros, and Billy/Allen/Tiana/Rick field their upgraded mini-squads.

## PR #38 — Broadcast Visual Shell, Live Hype Battle Loop & Living Tournament World (`codex/broadcast-shell-hype-loop`)
- **Broadcast Visual Shell & Studio Lab (`src/battle_bg.c`, `src/fieldmap.c`, `data/maps/LittlerootTown_ProfessorBirchsLab/scripts.inc`):**
  - Added `ApplyStadiumBroadcastUIPalette()` reskinning battle textbox slot `BG_PLTT_ID(0)` to deep slate-navy (`RGB(3,6,12)`), electric cyan (`RGB(6,24,31)`), and broadcast gold (`RGB(31,25,6)`) with crisp white text (`RGB(31,31,31)`), plus subtle navy tint on `BG_PLTT_ID(1)` menu frames.
  - Added `ApplyStadiumMapBroadcastGrade()` in `LoadMapTilesetPalettes()` applying subtle `BlendPalette` color grades (slots `0..12` only, UI/text untouched) to `LittlerootTown`, `Birch's Lab`, `Routes 101-103`, and all 3 `BattleTentLobby` maps.
  - Turned Birch's Lab `Machine` and `PC` into live Qualifier Studio monitors pulling from `BufferStadiumCircuitTicker` and `BufferStadiumLeaderboard`.
- **Signature Live Hype Meter & Broadcast Matchup Card (`include/battle.h`, `include/battle_anim.h`, `include/battle_message.h`, `src/battle_anim.c`, `src/battle_script_commands.c`, `src/battle_message.c`):**
  - Added battle-only `BattleStruct` fields (`stadiumHype`, `stadiumHypePeak`, `stadiumHypeTier`, `stadiumHypeFeverUsed`, `stadiumRecapShown`, `stadiumHypeBonus`) — zero save struct changes — all reset inside `ResetStadiumCameraFX()`.
  - Hype builds on **Super-Effective (`+15`)**, **Critical Hit (`+20`)**, **KO (`+25`)**, and **clean switch-in (`+10`)** in trainer battles.
  - **Tiered Payoffs:** `50` (`HEATED`: electric stage flash + callout), `75` (`ELECTRIC`: `SE_APPLAUSE` + 2× post-match bonus multiplier), `100` (`FEVER`, once per match: slim letterbox + Mode 0 scanlines + `SE_EXP_MAX` + `+1 Atk/Sp.Atk` to active player mon, spends down to `40`).
  - Upgraded `sText_StadiumSquadBannerRanked` to the live Broadcast Matchup Card (`LIVE: No.X vs No.Y (format) / Official Match - No Bag Items!`).
- **Living Tournament World (`include/constants/battle_string_ids.h`, `include/battle_scripts.h`, `data/battle_scripts_1.s`, `src/field_specials.c`, `data/specials.inc`, 3 Battle Tent lobby scripts):**
  - Added post-match **Broadcast Recap** (`BattleScript_StadiumRecap` / `STRINGID_STADIUM_RECAP`) awarding `stadiumHypeBonus` (`peak * 10`, or `peak * 20` if `>= 75`) via `AddMoney` and displaying peak Hype, bonus, and next ranked target.
  - Added shared `Common_EventScript_StadiumLobbyHubMenu` hooked into all 3 Battle Tent Lobby Rules Boards (`Verdanturf`, `Slateport`, `Fallarbor`) offering: **Bracket Viewer**, **Live Circuit Ticker** (May/Brendan, Wally, Wallace driven off existing flags), and **Rank-Gated Circuit Prize Shop** (`Stage 1`, `Stage 2`, `Stage 3-4` `pokemart` lists).

### PR #38 Emulator Checks
1. **Visual Shell:** Confirm dark slate-navy battle textbox with white text, cyan/gold border, and zero palette leak when exiting to menus or overworld. Check subtle color grading in Littleroot, Birch's Lab, Routes 101-103, and all 3 Battle Tent lobbies.
2. **Hype Meter:** Trigger SE (`+15`), Crit (`+20`), KO (`+25`), and switch-in (`+10`) in a trainer bout; verify `50` flash, `75` applause, and `100` Fever (`+1 Atk/Sp.Atk`, letterbox, scanline pulse, reset to `40`).
3. **Post-Match Recap:** Win a Gym/Arena/Cup bout and verify peak Hype, bonus money award, and next target display cleanly, then reset to `0` on the next battle.
4. **Lobby Hub:** Interact with the Rules Board in Verdanturf, Slateport, and Fallarbor to verify Bracket Viewer, Circuit Ticker, and stage-gated Prize Shop inventory.

## PR #39 — Wild-Card Origin, Arena Hub Spawn, Hub-and-Spoke Charter Desk, Arc Mutators & Broadcast Title Screen (`codex/wildcard-arena-hub`)
- **First-Frame Broadcast Identity (`src/title_screen.c`, `src/text_window.c`, `data/text/birch_speech.inc`):**
  - Applied slate-navy / electric cyan / gold palette grading in `CB2_InitTitleScreen()` (`BG_PLTT_ID(0..14)` + `OBJ_PLTT_ID(0)`) right after palette load without altering Press Start or save-check flow.
  - Extended unified slate-navy Broadcast border tinting to `LoadMessageBoxGfx()` and `LoadWindowGfx()` in `src/text_window.c`.
  - Rewrote `birch_speech.inc` around the **Wild-Card Origin** (Lineage Boom, Wallace's **No. 1 Charter**, arriving straight at the **Broadcast Hub** as **Unseeded No. 100**).
- **Arena Hub Spawn & Opening Arrival Cutscene (`src/new_game.c`, `include/constants/flags.h`, `data/maps/SlateportCity_BattleTentLobby/scripts.inc`):**
  - Rewired `WarpToTruck()` to spawn New Game directly inside `MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY` at `(6, 8)` facing north, initializing `FLAG_RECEIVED_RUNNING_SHOES`, `FLAG_SYS_B_DASH`, `FLAG_SET_WALL_CLOCK`, `FLAG_HIDE_LITTLEROOT_TOWN_MOM_OUTSIDE`, and clearing `FLAG_HIDE_MAP_NAME_POPUP`.
  - Added one-time arrival cutscene guarded by `FLAG_STADIUM_HUB_OPENING_DONE` (`0x30`): introduces the player as Unseeded No. 100, opens the **36-Pick Draft Desk** immediately, sets opening progression flags, and offers the optional lose-safe 1v1 exhibition scrimmage (`TRAINER_STADIUM_LAB_AIDE`).
  - Littleroot Town and Birch's Lab remain 100% playable and directly reachable via the Charter Desk.
- **Hub-and-Spoke Charter / Warp Desk (`src/field_specials.c`, `data/specials.inc`, `data/maps/SlateportCity_BattleTentLobby/scripts.inc`):**
  - Added non-blocking task-based `ShowStadiumCharterMenu` (`CreateTask` + `ScriptContext_Enable`) accessible from all 3 Battle Tent lobbies (`Common_EventScript_StadiumLobbyHubMenu`), featuring **15 sectors** across 2 pages (`L/R` flip, `A` deploy, `B` exit):
    - Always open: `QUALIFIER GROUNDS` (`MAP_ROUTE101`, `10,18`), `DAY CARE SECTOR` (`MAP_ROUTE117`, `51,6`), `BIRCH STUDIO` (`MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB`, `6,11`), `RUSTBORO ARENA` (`MAP_RUSTBORO_CITY`, `27,20`), `VERDANTURF HUB` (`6,8`), `SLATEPORT HUB` (`6,8`).
    - Stage/Badge-gated: `DEWFORD` (`B1`, `3,4`), `MAUVILLE` (`B2`, `8,6`), `FALLARBOR HUB` (`S2`, `6,8`), `LAVARIDGE` (`S2`, `12,16`), `PETALBURG` (`B4`, `10,20`), `FORTREE` (`B5`, `5,7`), `MOSSDEEP` (`S3`, `28,10`), `SOOTOPOLIS` (`B7`, `43,32`), `EVER GRANDE` (`B8`, `18,6`).
- **4 Arc Mutators (`include/battle.h`, `src/battle_anim.c`, `src/battle_script_commands.c`, `src/battle_message.c`):**
  - **Arc 1 (`FAST 3v3`):** `+5` extra Hype on player SE/Crit hits.
  - **Arc 2 (`LINEAGE SURGE`):** `+20` bonus Hype once per battle (`stadiumArcMutatorUsed`) on sending out a Lineage Spark or Variant mon.
  - **Arc 3 (`GAUNTLET PACE`):** `+25%` Hype Bonus payout at post-match Recap.
  - **Arc 4 (`NO. 1 CHARTER`):** Full broadcast presentation + `+25%` Hype Bonus payout at Recap.
  - `ResetStadiumCameraFX()` clears `stadiumArcMutatorUsed` and all Hype state cleanly between battles.

### PR #39 Emulator Checks
1. **Title & New Game:** Confirm slate-navy/cyan/gold Title Screen, Wild-Card Origin Birch intro, and direct spawn inside `SlateportCity_BattleTentLobby` with Running Shoes working immediately.
2. **Hub Arrival Cutscene:** Confirm Draft Desk opens, `B`-cancel can be retried from the Rules Board, and the optional 1v1 scrimmage heals on win/loss.
3. **Charter Desk:** Open Charter Desk in all 3 lobbies, flip pages with `L/R`, confirm locked arenas buzz (`SE_BOO`), and deploy to `QUALIFIER GROUNDS`, `DAY CARE SECTOR`, and `BIRCH STUDIO`.
4. **Arc Mutators:** Confirm `+5` SE/Crit Hype in Stage 1, `+20` Spark/Variant Hype in Stage 2, and `+25%` Recap payout in Stage 3-4.

### PR #39 Refocus — Drome <-> Hoenn ("Perim") Two-World Port Loop
- **Zero Mandatory Dex or Egg Gates:**
  - `GetStadiumCircuitStage()`, `CheckStadiumCircuitGate()`, and `CheckStadiumGymReadiness()` now gate progression strictly by **prior Arena/Cup wins** (`VERDANTURF ARENA` -> `ROOKIE CUP` -> `LINEAGE CUP` / `FALLARBOR ARENA` -> `CHAMPION CUP`).
  - Catching milestones (`5 / 10 / 15`) remain **optional Sponsor Bounties** (`CheckStadiumSponsorDrop`) paying out Balls and healing items, and `Route117_Text_DayCareSign` frames Egg hatching as optional bonus power.
- **Port Console Framing:**
  - Reframed the 15-sector Charter Desk as the **Port Console** (`DROME HUB` <-> `PORT: ROUTE 101`, `PORT: DAY CARE`, `PORT: BIRCH LAB`, and ranked Hoenn Arenas) with all 15 verified `warpsilent` coordinates unchanged.
  - Opening arrival cutscene explicitly states the loop: fight in **the Drome** to climb `No. 100 -> No. 1`, **Port** out to Hoenn anytime to catch new partners, then **Port** back to battle with them.
- **No Random Twists / No Extra Giveaways:** Zero random pre-match Broadcast Twists and zero new `ScriptGiveMon` calls outside the opening 36-pick Draft Desk.

## PR #40 — Drome Ladder Polish, Story Continuity & Perim Water/Cave Encounter Pass (`codex/drome-ladder-perim-polish`)
- **Cleared Stale Dex/Egg Dialogue & Aligned Copy (`SlateportCity_BattleTentLobby/scripts.inc`, `VerdanturfTown_BattleTentLobby/scripts.inc`, `data/text/birch_speech.inc`):**
  - Removed all 5 leftover `"catch 10/20/35"` and `"Hatch 1 Egg"` gate lines (`RookieCleared`, `LineageCleared`, `ArenaCleared`, `ScottCanMeetToughTrainers`, `ScottVisitRegularly`).
  - Aligned `birch_speech.inc` `"Charter Desk"` → `"Port Console"`.
- **Fixed Fallarbor Stage 3 → 4 Gate (`FallarborTown_BattleTentLobby/scripts.inc`):**
  - `LineageTrial` (`Lv. 40-42`) now also sets `FLAG_STADIUM_ARENA_FALLARBOR_CLEARED` so Stage 4 flows `Lv. 42 -> Lv. 58` cleanly instead of blocking `Champion Cup` (`Lv. 58`) behind `MasterTrial` (`Lv. 58`).
- **Smoothed Drome Ladder & Added `Rec: Lv.XX+` Notes (`src/data/trainer_parties.h`, all 3 Battle Tent lobbies):**
  - Lowered `sParty_StadiumSparring` to `Lv. 10-15` (`ELECTRIKE 10`, `SHROOMISH 12`, `NUMEL 15`) for an immediate early repeatable Drome scrimmage.
  - Added concise `Rec: Lv.XX+` labels on `Sparring`, `Verdanturf`, `Rookie Cup`, `Lineage Cup`, `Lineage Trial`, `Master Trial`, and `Champion's Bracket` prompts.
- **Strictly Monotonic Target Ranks (`src/battle_util.c`):**
  - Updated `GetStadiumNextRankedTarget()` early/mid target ranks to climb strictly downward: `78 -> 68 -> 60 -> 54 -> 50 -> 46 -> 38 -> 30 -> 24 -> 18 -> 12 -> 1`.
- **Perim Water & Cave Encounter Pass (`src/data/wild_encounters.json`):**
  - Upgraded all **15** `100%`-filler `water_mons` surf tables with Arc-matched level bands (`Lv. 12-22` early, `Lv. 22-33` mid, `Lv. 32-42` late) and distinct Water/Ice/Dragon scouts (`POLIWAG`, `SLOWPOKE`, `CHINCHOU`, `CORPHISH`, `SHELLDER`, `STARYU`, `HORSEA`, `CARVANHA`, `SPHEAL`, `MANTINE`, `SEADRA`, `LANTURN`, `LAPRAS`, `DRATINI`).
  - Trimmed filler bloat across **15** cave maps (`MAP_RUSTURF_TUNNEL`, `MAP_CAVE_OF_ORIGIN_*`, `MAP_SEAFLOOR_CAVERN_ROOM1-8`, `MAP_DESERT_UNDERPASS`) and added 5% biome cameos (`EEVEE`, `MINDGAR`, `FROSTPERT`, `IRONLEM`).
  - Regenerated `src/data/wild_encounters.h` via `tools/jsonproc/jsonproc` (byte-identical) while preserving PR #4 `EXPECTED_RATES`.

## PR #41 — CI Stabilization, Mid-Tier Drome Bracket, Rival Drop-Ins & Mid-Game Broadcast Copy (`codex/drome-midtier-broadcast-copy`)
- **CI Build & Runtime Stabilization (`db313ef54`):**
  - Merged `codex/ci-runtime-stabilization` (`56d8e247f`, passing run `50506331218`) with zero conflicts — fixes the `agbcc` `sCharterLabels` brace-scalar-initializer failure from run `50531853074`, places Stadium camera state in zero-initialized EWRAM, fixes rank-up fanfare sequencing, and adds `tools/validate_stadium_runtime.py`.
- **Mid-Tier Drome Bracket & Rival/Wally Drop-Ins (`include/constants/opponents.h`, `src/data/trainers.h`, `src/data/trainer_parties.h`, `data/maps/SlateportCity_BattleTentLobby/scripts.inc`):**
  - Aliased unused slot `854` (`TRAINER_MAY_PLACEHOLDER`, formerly Lv. 5 Kyogre) as `TRAINER_STADIUM_MIDTIER` (`Lv. 29-33` 3v3: `KIRLIA 29`, `BRELOOM 31`, `MANECTRIC 33`, Stadium AI enabled), keeping `MAX_TRAINERS_COUNT = 864` (`max_id = 863`).
  - Removed the Stage 2 lock on early `Sparring` (`Lv. 10-15`) so players can spar inside the Drome immediately after drafting.
  - Added repeatable **Mid-Tier Bracket (`Rec: Lv.30+`)** to the Slateport Drome menu bridging `Rookie Cup` (`Lv. 22-24`) to `Lineage Cup` (`Lv. 40-42`).
  - Upgraded `SlateportCity_BattleTentLobby_EventScript_Girl` into Arc-reactive **Rival (`MAY`) & `WALLY` drop-ins** (toggled by `FLAG_BADGE03_GET`, `FLAG_BADGE06_GET`, `FLAG_SYS_GAME_CLEAR`, zero new save vars) offering an optional `Lv.30+` showcase bout.
- **8 Hoenn Gym Broadcast Copy Alignment (`Rustboro`, `Dewford`, `Mauville`, `Lavaridge_1F`, `Petalburg`, `Fortree`, `Mossdeep`, `Sootopolis_1F`):**
  - Rewrote all 8 Gym Leader Intro & Defeat strings to live Drome Qualifier / Wild-Card / No. 1 Charter hooks (zero changes to teams, puzzles, or badge logic).

### PR #41 Emulator Checks
1. **Drome Ladder:** Confirm `Sparring (Lv.10+)` is available in Stage 1, and `Mid-Tier Bracket (Lv.30+)` unlocks in Stage 2.
2. **Rival/Wally Drop-Ins:** Talk to the lobby challenger NPC after Badge 3 (May), Badge 6 (Wally), and Game Clear.
3. **8 Hoenn Gyms:** Confirm live qualifier intro/defeat copy in each Gym without breaking any badge/TM reward scripts.

## PR #42 — Living Drome Hub: Dedicated Stations, In-Hub Heal/PC, Dynamic NPCs & Arc Atmosphere (`codex/living-drome-hub`)
- **In-Hub Heal, PC & Station Layout (`data/maps/SlateportCity_BattleTentLobby/map.json`, `scripts.inc`):**
  - Verified against `data/layouts/BattleTentLobby/map.bin` (`13x10`, zero overlapping coordinates, doors `(6,9)/(7,9)` and spawn `(6,8)` unobstructed):
    - **`(8, 6)`** `OBJ_EVENT_GFX_NURSE` — **Heal & Prep Attendant** (`HealPlayerParty` + `SE_USE_ITEM` + optional direct `EventScript_PC` access).
    - **`(9, 5)`** `bg_event` — **PC / Storage Terminal** (facing north from `(9, 6)`).
    - **`(10, 6)`** `OBJ_EVENT_GFX_CAMERAMAN` — Stage 1-4 Arc-reactive broadcast reactions.
    - **`(11, 6)`** `OBJ_EVENT_GFX_REPORTER_F` — **Hot Sector Broadcast Monitor** (`BufferStadiumLeaderboard` + rotating PR #40 Perim scouting tips).
    - **`(2, 6)`** `OBJ_EVENT_GFX_HIKER` — **Perim Scout** (Arc-reactive tips for `Route 101-103`, `Route 110/113`, `Route 122/123` `LAPRAS`/`DRATINI`, and deep cave cameos).
    - **`(9, 8)`** `OBJ_EVENT_GFX_BLACK_BELT` — **Drome Contender** (Stage 1 skeptical -> Stage 2 buzzing -> Stage 3 No. 1 Charter hype -> Stage 4 crowd favorite).
- **Dynamic Stage Atmosphere (`src/fieldmap.c`):**
  - `MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY` (`MUS_B_DOME_LOBBY`) now shifts subtle world-tile palette grading (`BG_PLTT_ID(0..12)` only) across Stages 1-4: slate-navy (`S1`) -> electric cyan (`S2`) -> amber-crimson (`S3`) -> championship gold (`S4`).

### PR #42 Emulator Checks
1. **Heal & PC:** Talk to Nurse at `(8, 6)` to heal and open PC; interact with PC Terminal at `(9, 5)` facing north.
2. **Living Crowd:** Talk to Cameraman, Reporter, Perim Scout, and Contender across Stages 1-4 and confirm Arc-reactive lines and Hot Sector tips update cleanly.
3. **Palette Mood:** Confirm zero palette leak into overworld menus or other maps when exiting the Drome.

## PR #43 — Immersion Purge: Battle Tent, Frontier & Vanilla Copy Cleanup (`codex/immersion-purge-drome-copy`)
- **Zero internal symbol renames** (`MAP_*`, `FLAG_*`, `VAR_*`, `TRAINER_*`, filenames untouched); player-visible strings only:
  - **`data/text/battle_tent.inc` (36 replacements):** Replaced `FALLARBOR BATTLE TENT` → `FALLARBOR DROME`, `VERDANTURF BATTLE TENT` → `VERDANTURF ARENA`, `SLATEPORT BATTLE TENT` → `SLATEPORT DROME`, `BATTLE TENT` → `DROME ARENA`, and rewrote all `Battle Swap` / `rental POKéMON` rules text around your own wild-caught/bred roster.
  - **`data/maps/SlateportCity/scripts.inc`:** Updated exterior sign (`SLATEPORT DROME - BROADCAST HUB`), Scott's dialogue, and 2 town NPCs.
  - **`data/maps/VerdanturfTown/scripts.inc`:** Updated exterior sign (`VERDANTURF ARENA - DROME CIRCUIT`) and debut NPC.
  - **`data/maps/FallarborTown/scripts.inc`:** Updated exterior sign (`FALLARBOR DROME - TRIAL ARENA`) and `POKéMON LEAGUE` → `OPEN CIRCUIT`.
  - **`data/maps/FallarborTown_BattleTentLobby/scripts.inc`:** Rewrote `FallarborTentMyFavorite` and `CameToCampOut` to `DROME ARENAS` / `FALLARBOR DROME`.
  - **`data/maps/LittlerootTown_ProfessorBirchsLab/scripts.inc`:** Replaced `BATTLE FRONTIER` → `DROME CIRCUIT` in May/Brendan postgame lines.

## PR #44 — Early Mach Bike & Anti-A-Mashing Pacing Pass (`codex/early-bike-pacing-pass`)
- **Early `ITEM_MACH_BIKE` (`SlateportCity_BattleTentLobby/scripts.inc`):**
  - Opening arrival cutscene grants `ITEM_MACH_BIKE` + sets `FLAG_RECEIVED_BIKE` (`"Take this MACH BIKE to roll fast!"`).
  - Older saves get `ITEM_MACH_BIKE` quietly on first Heal Nurse visit (`GrantEarlyBikeQuiet`).
  - Rydel's Cycles (`MauvilleCity_BikeShop/scripts.inc:7`) already branches on `FLAG_RECEIVED_BIKE` to `AskSwitchBikes`, so free swapping between Mach and Acro Bike stays intact with zero duplicates.
- **Default Fast Text (`src/new_game.c`):**
  - Changed `optionsTextSpeed` default from `OPTIONS_TEXT_SPEED_MID` to `OPTIONS_TEXT_SPEED_FAST` (leaving `optionsBattleSceneOff` untouched so animations stay ON).
- **Cut Redundant Boxes & Waits (`data/text/birch_speech.inc`, `SlateportCity_BattleTentLobby/scripts.inc`):**
  - Trimmed Birch intro speech from 11 `\p` boxes down to 6 crisp boxes.
  - Trimmed Drome `WildCardWelcome` from 3 boxes down to 2 boxes.
  - Made Drome **Heal Nurse** 1-tap (dropped yes/no ask, `waitse`, and redundant PC prompt — PC Terminal sits adjacent at `(9, 5)`).
  - Removed extra `CupWelcome` greeting box from `EventScript_Man` (Match Desk) on repeat visits.
  - Audit note: `src/text.c:950` uses `JOY_NEW(A_BUTTON | B_BUTTON)` (tap to finish a line, not hold), while `OPTIONS_TEXT_SPEED_FAST` (`speed = 4`, `delay = 1`) cuts per-character wait significantly.

## PR #45 — Staged 3-Round Drome Tournaments & Drome-First Campaign (`codex/staged-drome-tournaments`)
- **Walk-Out Stadium Stage (`include/constants/vars.h`, `data/maps/SlateportCity_BattleTentBattleRoom/scripts.inc`, `data/maps/SlateportCity_BattleTentLobby/scripts.inc`):**
  - Claimed verified unused `VAR_UNUSED_0x404E` as `VAR_STADIUM_TOURNAMENT_BRACKET` (`0=none`, `1=Rookie`, `2=Mid-Tier`, `3=Lineage`, `4=Champion`).
  - Queuing any of the 4 official Drome Brackets warps players onto `MAP_SLATEPORT_CITY_BATTLE_TENT_BATTLE_ROOM` (`MUS_B_TOWER_RS`) with a walk-out entrance, `SE_APPLAUSE` crowd roar, auto-heal between rounds, and **3 staged rounds**:
    - **Quarterfinal → Semifinal → Final** (Headliner)
    - **Rookie Cup:** `SPARRING` → `ROOKIE_1` → `ROOKIE_2` (`HEART_SCALE`, sets `FLAG_STADIUM_CUP_ROOKIE_CLEARED`)
    - **Mid-Tier Bracket:** `ROOKIE_1` → `ROOKIE_2` → `MIDTIER` (`HYPER_POTION`)
    - **Lineage Cup:** `MIDTIER` → `LINEAGE_1` → `LINEAGE_2` (`RARE_CANDY`, sets `FLAG_STADIUM_CUP_LINEAGE_CLEARED`)
    - **Champion's Bracket:** `FALLARBOR_2` → `CHAMPION_1` → `CHAMPION_2` (`NUGGET` + `LEFTOVERS`, sets `FLAG_STADIUM_CUP_CHAMPION_CLEARED`)
  - **100% Lose-Safe (`src/battle_setup.c`):** Added `IsStadiumLoseSafeTrainer()` covering all 13 Stadium Drome trainers so any defeat returns `gSpecialVar_Result = 0`, heals the party, signs off, resets `VAR_STADIUM_TOURNAMENT_BRACKET = 0`, and warps cleanly back to `MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY, 6, 6`.
- **Drome-First Campaign (`src/battle_util.c`):**
  - Decoupled `GetStadiumNextRankedTarget()` completely from the 8 vanilla Gyms (`VERDANTURF (75)` → `ROOKIE CUP (58)` → `LINEAGE CUP (32)` → `FALLARBOR (18)` → `CHAMPION CUP (5)` → `WALLACE (1)` → `UNDISPUTED (1)`). All 8 Hoenn Gyms stay playable as optional Perim Qualifiers.

## PR #46 — True Stadium Combat Ruleset (`codex/stadium-combat-ruleset`)
- **Official Drome Bag Lock (`include/battle_util.h`, `src/battle_util.c`, `src/battle_controller_player.c`, `src/battle_main.c`, `src/battle_message.c`):**
  - Added `IsOfficialDromeTournamentBattle()` returning `TRUE` when `(gBattleTypeFlags & BATTLE_TYPE_TRAINER)` and `VarGet(VAR_STADIUM_TOURNAMENT_BRACKET) != 0`.
  - Selecting `BAG` in any of the 4 official Drome brackets plays `SE_FAILURE`, prints `"DROME RULE: Bag items are locked!"`, and returns cleanly to the action menu without consuming a turn or hanging.
  - Casual `Sparring` (`TRAINER_STADIUM_SPARRING` outside a bracket) and Hoenn/Perim wild battles continue to allow Bag items as normal.
- **Dynamic Opponent Level Scaling (`src/battle_main.c`):**
  - In `CreateNPCTrainerParty()`, official Drome tournament opponents compute `playerMaxLv` (non-egg party max, clamped to `100`) and `oppMaxLv` (opponent ace level). If `playerMaxLv > oppMaxLv`, every opponent Pokémon scales up by the difference (clamped to `100`) while preserving relative level offsets. Base levels remain the bracket floor.
- **Doubles Format & 1-Mon Safety Guard (`src/battle_main.c`, `data/maps/SlateportCity_BattleTentLobby/scripts.inc`):**
  - Bracket `2` (**Mid-Tier Bracket**) runs all 3 rounds as `BATTLE_TYPE_DOUBLE` (`ROOKIE_1`, `ROOKIE_2`, `MIDTIER`, each with 3 Pokémon).
  - Lobby entry checks `HasEnoughMonsForDoubleBattle`; players without `2+` usable partners see `"DOUBLES BRACKET: Bring 2+ partners!"` and return cleanly to the lobby.
- **Per-Bracket Stage Mutators (`include/battle_message.h`, `src/battle_message.c`, `src/battle_main.c`, `src/battle_anim.c`, `src/battle_script_commands.c`, `data/maps/SlateportCity_BattleTentBattleRoom/scripts.inc`):**
  - **1 — Rookie Cup (Hype Surge):** `+50%` faster Hype Meter charge.
  - **2 — Mid-Tier Bracket (Doubles Spotlight):** Official `2v2` Doubles format + `1.5x` broadcast recap payout.
  - **3 — Lineage Cup (Climate Stage):** Deterministic rotating turn-1 weather per round (`MIDTIER` Sun, `LINEAGE_1` Rain, `LINEAGE_2` Sandstorm, 5 turns).
  - **4 — Champion's Bracket (Championship Overdrive):** `+25%` Hype charge, `+1 Speed` on Fever trigger, rotating turn-1 weather (`FALLARBOR_2` Sun, `CHAMPION_1` Rain, `CHAMPION_2` Sandstorm), and `2x` broadcast Fever recap payout.

## PR #47 — Drome Prep & Squad-Crafting Counter (`codex/drome-prep-build-counter`)
- **Zero `map.json` crowding:** Upgraded `Common_EventScript_StadiumPrizeShop` inside `data/maps/SlateportCity_BattleTentLobby/scripts.inc` into the **Drome Build Counter** (accessible via the Rules Board hub menu across Slateport, Verdanturf, and Fallarbor lobbies).
- **Move Relearner & Move Deleter (in-Drome):**
  - **Move Relearner:** Costs **1 Heart Scale** (used first if owned) **or `1000` cash**; reuses vanilla `ChooseMonForMoveRelearner` / `TeachMoveRelearnerMove`, charging only after a move is taught (cancel with `B` is free).
  - **Move Deleter:** Free; reuses vanilla `ChoosePartyMon` / `MoveDeleterChooseMoveToForget` / `IsLastMonThatKnowsSurf` / `MoveDeleterForgetMove` (`MUS_MOVE_DELETED`).
- **Fast Prep Counter (Safe `checkmoney`/`removemoney` + `checkitemspace`/`giveitem`):**
  - **`ITEM_EXP_SHARE` (`price=0` in `items.h`):** Offered once if not owned for **`5000`**.
  - **`ITEM_RARE_CANDY`:** Single for **`2000`**, 5-pack for **`9000`**.
  - **`ITEM_MOON_STONE` (`price=0` in `items.h`):** Single for **`2500`**.
- **Stage-Gated Gear & TM Marts (Zero `0`-price items in any `pokemart`):**
  - **Stage 1+:** Balls, healing, `SITRUS`/`LUM`/`CHESTO` Berries, `QUICK_CLAW`, `BRIGHT_POWDER`, `FIRE`/`WATER`/`THUNDER`/`LEAF`/`SUN` Stones, `TM43` (Secret Power), `TM31` (Brick Break).
  - **Stage 2+ (after Rookie Cup):** Adds `ULTRA_BALL`, `HYPER_POTION`, `REVIVE`, `ETHER`, `EVERSTONE`, `MACHO_BRACE`, `SHELL_BELL`, `SCOPE_LENS`, `FOCUS_BAND`, `WHITE_HERB`, `MENTAL_HERB`, all 6 Vitamins, `TM40` (Aerial Ace), `TM44` (Rest), `TM36` (Sludge Bomb).
  - **Stage 3+ (after Lineage Cup):** Adds `MAX_POTION`, `FULL_RESTORE`, `FULL_HEAL`, `RARE_CANDY`, `LEFTOVERS`, `CHOICE_BAND`, `KINGS_ROCK`, and premium TMs `TM06` (Toxic), `TM13` (Ice Beam), `TM24` (Thunderbolt), `TM26` (Earthquake), `TM29` (Psychic), `TM30` (Shadow Ball), `TM35` (Flamethrower).

## PR #48 — Perim Bounties & Quick-Return Loop (`codex/perim-bounties-quick-return`)
- **Repeatable `DROME` Start Menu Quick-Return (`src/start_menu.c`, `include/event_scripts.h`, `data/maps/SlateportCity_BattleTentLobby/scripts.inc`):**
  - Added `MENU_ACTION_DROME` (`"DROME"`) in `BuildNormalStartMenu()` once `FLAG_STADIUM_HUB_OPENING_DONE` and `FLAG_SYS_POKEMON_GET` are set, capping total rows at **`<= 8`** (`<= 144px` inside the `160px` GBA screen; `B`/`START` always close).
  - Blocks cleanly with `SE_FAILURE` + `"Cannot port to the Drome right now."` if already in `MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY`, inside an active tournament (`VAR_STADIUM_TOURNAMENT_BRACKET != 0`), before arrival finishes, in Safari Zone, in Link/Union Room, a Trainer Hill challenge, cruise mode, underwater, or while a script is running. The Start menu lock itself is expected.
  - Otherwise plays `SE_WARP_OUT`, prints `"Porting to SLATEPORT DROME..."`, and warps to `MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY, 6, 6` using the normal avatar reset and destination weather handling. Temporary field flags are cleared; the route weather cycle is preserved.
- **Optional Perim Bounties Desk (`include/constants/flags.h`, `data/maps/SlateportCity_BattleTentLobby/scripts.inc`):**
  - Claimed verified unused flags `0x31–0x39` as `FLAG_PERIM_BOUNTY_ROXANNE`..`JUAN` + `FLAG_PERIM_BOUNTY_SWEEP` (zero SaveBlock resizing).
  - Added `PERIM BOUNTIES` to the Drome Hub Menu showing `X/8 CLAIMED` and checking space, granting items with checked `additem` results, rolling back the first item if a second grant fails, and only then marking claimed and paying money:
    - **Roxanne (`BADGE01`):** `3000` + `ITEM_HARD_STONE`
    - **Brawly (`BADGE02`):** `4000` + `ITEM_BLACK_BELT`
    - **Wattson (`BADGE03`):** `5000` + `ITEM_MAGNET`
    - **Flannery (`BADGE04`):** `6000` + `ITEM_CHARCOAL`
    - **Norman (`BADGE05`):** `7500` + `ITEM_SILK_SCARF` + `ITEM_RARE_CANDY`
    - **Winona (`BADGE06`):** `9000` + `ITEM_SHARP_BEAK`
    - **Tate & Liza (`BADGE07`):** `10000` + `ITEM_TWISTED_SPOON` + `ITEM_SCOPE_LENS`
    - **Juan (`BADGE08`):** `12000` + `ITEM_MYSTIC_WATER` + `2x ITEM_RARE_CANDY`
    - **All 8 Sweep Bonus:** `20000` + `ITEM_PP_MAX` (`MUS_LEVEL_UP`)
- **Stage 3 Mart Cleanup:** Removed duplicate vanilla `ITEM_RARE_CANDY` from `StadiumPrizeShop_Stage3` so players use Fast Prep's discounted `2000`/`9000` packs.

## PR #49 — Manic EMU UI & Text Polish (`codex/ui-polish-card-draft-battlemenu`)
- **Battle Action/Move Menu & PP Dark Palette (`src/battle_bg.c`, `src/battle_message.c`):**
  - `BG_PLTT_ID(5)` (`gBattleWindowTextPalette` / `text.pal`, `.paletteNum = 5`): filled previously ungraded slots `5–10` with `RGB(3, 6, 12)`, kept slot `14` fill at `RGB(3, 6, 12)`, slots `12–13` text/cursor at `RGB(31, 31, 31)`, and raised slot `15` shadow from `RGB(4, 9, 18)` to `RGB(10, 14, 22)`.
  - Fixed `SetPpNumbersPaletteInMoveSelection()` (`src/battle_message.c`), which was overwriting `BG_PLTT_ID(5) + 12` (text) and `+ 11` (shadow) with vanilla `gPPTextPalette` (dark grey text / white shadow at full PP). Added dark-mode Stadium PP colors (`white` / `gold` / `amber` / `red`).
- **Draft Desk Vertical Row Slicing (`src/field_specials.c`):**
  - Kept `sWindowTemplate_StadiumDraft` at `28x14` (`112px`, `baseBlock = 8`, `400/404` tiles inside `0x194` VRAM budget).
  - Switched all `DrawStadiumDraftBoard` text prints to `AddTextPrinterParameterized3(..., sDraftTextColors, ...)` with `TEXT_COLOR_TRANSPARENT` (`0`) background so rows never erase neighboring lines.
  - Updated `y` table: header `1`, tier0 `15`, row0 `26`, tier1 `38`, row1 `49`, tier2 `61`, row2 `72`, info `87`, hint `100` (all fit in `0..111px`, zero overlap).
- **Trainer Card Overlap & Stale Target (`src/trainer_card.c`):**
  - Replaced stale `GetStadiumNextBossName()` (`ROXANNE`) with decoupled `GetStadiumNextRankedTarget(&targetRank)` (`VERDANTURF (No.75)` etc.) and removed the unused helper.
  - Moved `RANK No.X · TIER` to `y = 22` (`FONT_SMALL`, clear between `IDNo.` and `NAME`) and `CAP: Lv.X · TARGET (No.Y)` to `y = 131` (`FONT_SMALL`, cleanly below badge tiles at `winY = 112..127`).
- **Literal `"Player defeated"` Fix (`src/battle_message.c`):**
  - Updated `sText_PlayerDefeatedLinkTrainerTrainer1` from `"Player defeated"` to `"{B_PLAYER_NAME} defeated"`.

## PR #50 — Drome Opening Pacing, Truck Removal & Lobby BGM (`codex/drome-opening-pacing-bgm`)
- **Root Cause (`src/overworld.c:1542`):** `CB2_NewGame()` called `StopMapMusic()` and still assigned `gFieldCallback = ExecuteTruckSequence;` (`src/field_special_scene.c:260`), even though `WarpToTruck()` (`src/new_game.c:131`) already spawns directly into `MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY (6, 8)`. That single leftover callback caused:
  1. The ~15s black-screen / frozen stall + moving-truck engine/stop/door SFX inside the Drome Lobby.
  2. Silent Drome Lobby BGM during `HOST:` and the Draft Desk (since `ExecuteTruckSequence()` never calls `Overworld_PlaySpecialMapMusic()`).
  3. Stray truck-door metatiles (`METATILE_InsideOfTruck_DoorClosedFloor_Top/Mid/Bottom`) stamped onto `(4, 1)`, `(4, 2)`, `(4, 3)` on the upper counter.
- **Fix:**
  - `src/overworld.c`: Changed `gFieldCallback = ExecuteTruckSequence;` to `gFieldCallback = FieldCB_WarpExitFadeFromBlack;` (starts `MUS_B_DOME_LOBBY` immediately via `Overworld_PlaySpecialMapMusic()`, fades in cleanly from black, zero truck SFX or metatile overwrites).
  - `data/maps/SlateportCity_BattleTentLobby/scripts.inc`: Added `turnobject LOCALID_PLAYER, DIR_NORTH` at the start of `HubOpeningCutscene` so the player always faces up toward the Host/counters on arrival.
  - Confirmed Draft Desk `TEXT_COLOR_TRANSPARENT` + non-overlapping `y` spacing (`1, 15, 26, 38, 49, 61, 72, 87, 100`) is already merged on `master` from PR #49 (`e70e1fc32`).

## PR #51 — Battle Atmosphere, Perim Hunts & Exhibition Sparring (`codex/battle-atmosphere-perim-hunts`)
- **Spotlight-Graded Battle Backgrounds (`src/battle_bg.c`):**
  - Grades `BG_PLTT_ID(2)` (`48` colors = slots `2, 3, 4` — never touching menu palettes `0, 1, 5` or `OBJ_PLTT_ID` sprites) when no boss/biome tint matched:
    - **Regular trainer / Drome battles:** `RGB(6, 10, 20), coeff = 4` (cool slate-indigo broadcast spotlight).
    - **Wild Perim hunts:** `RGB(8, 12, 18), coeff = 3` (richer dusk expedition contrast).
  - Re-invoked `ApplyStadiumArenaPaletteTint()` in `LoadChosenBattleElement` (`case 6`) so grading persists after Bag/Party/Summary reloads.
- **Arena BGM, Crowd Audio & Anti-Grind XP (`src/pokemon.c`, `src/battle_script_commands.c`):**
  - Upgraded `GetBattleBGM()`: `TRAINER_STADIUM_SPARRING` → `MUS_B_DOME`, `ROOKIE_1/2` → `MUS_B_FACTORY`, `MIDTIER` → `MUS_B_PALACE`, `LAB_AIDE` stays `MUS_B_ARENA`.
  - Non-blocking `PlaySE(SE_APPLAUSE)` on player Critical Hits, Super-Effective hits, and Opponent KOs across all trainer fights (zero extra textboxes).
  - `Cmd_getexp`: **`1.35x`** XP for trainer/scrimmage battles, **`1.75x`** XP for wild Perim Spark battles (`u32` math clamped to `<= 0xFFFF`).
- **Perim Spark Wild Hunts & Scout Capture Bounties (`include/battle.h`, `src/battle_main.c`, `src/battle_anim.c`, `src/battle_message.c`, `src/battle_script_commands.c`):**
  - Added temporary RAM-only fields `stadiumPerimSpark` (`bool8`) and `stadiumScoutBounty` (`u16`) to `BattleStruct` (cleared in `ResetStadiumCameraFX()`, zero SaveBlock changes).
  - **Perim Spark (~20% of wild spawns or lineage spark):** Raises 2 distinct IVs to `>= 20`, recalculates stats, plays `SE_PIN` (or `SE_SHINY` for lineage sparks), and prints `"PERIM SPARK! High-grade wild signal!"` once on intro.
  - **Scout Capture Bounty:** Checked **before** `GiveMonToPlayer()` registers the Pokédex entry: pays **`200 + (level * 20)`** (**`2x`** if new species, capped at **`5000`**), plays `SE_APPLAUSE`, and prints `"SCOUT BONUS! Broadcast paid {B_BUFF2}!"`.
- **Exhibition Sparring (`src/battle_util.c`, `src/battle_main.c`, `SlateportCity_BattleTentLobby/scripts.inc`, `SlateportCity_BattleTentBattleRoom/scripts.inc`):**
  - Scoped `IsOfficialDromeTournamentBattle()` strictly to brackets `1..4` so **Exhibition `1v1 Blitz` (`5`) / `2v2 Doubles Spar` (`6`)** allow Bag items, scale dynamically to `playerMaxLv` (floor Lv. 8, cap Lv. 100), guard Doubles with `HasEnoughMonsForDoubleBattle`, and run lose-safely on the BattleRoom stage returning healed to `MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY, 6, 6`.

## PR #52 — "Inside the Show" Arena Combat & Arcade Overhaul (`codex/inside-the-show-overhaul`)
- **Dramatic Show-Style Battle Transitions (`src/battle_setup.c`):**
  - Bracket-scoped reveals in `GetTrainerBattleTransition()`:
    - Rookie Cup (`1`): `B_TRANSITION_FRONTIER_LOGO_WIGGLE`
    - Mid-Tier Cup (`2`, 2v2 Doubles): `B_TRANSITION_FRONTIER_CIRCLES_CROSS`
    - Lineage Cup (`3`, Climate Stage): `B_TRANSITION_FRONTIER_SQUARES_SPIRAL`
    - Champion Cup (`4`, Overdrive): `B_TRANSITION_FRONTIER_LOGO_WAVE`
    - Exhibition 1v1 Blitz (`5`): `B_TRANSITION_SLICE`
    - Exhibition 2v2 Doubles (`6`): `B_TRANSITION_SHRED_SPLIT`
    - Gym Leaders (`TRAINER_CLASS_LEADER`): `B_TRANSITION_RECTANGULAR_SPIRAL`
    - Champion / Wallace (`TRAINER_CLASS_CHAMPION`): `B_TRANSITION_CHAMPION`
  - Fallback trainer IDs updated to match (`TRAINER_STADIUM_MIDTIER` added, `LAB_AIDE` → `SLICE`, `SPARRING` → `SHRED_SPLIT`).
- **One-Screen Pre-Match "Matchup Card" (`src/field_specials.c`, `data/specials.inc`, `data/maps/SlateportCity_BattleTentBattleRoom/scripts.inc`):**
  - Added `ShowStadiumMatchupCard` (`gSpecialVar_0x8004` = `trainerId`, `gSpecialVar_0x8005` = round code `1=QF, 2=SF, 3=MAIN, 4=EXH`).
  - Window `bg=0, tilemapLeft=2, tilemapTop=1, width=26, height=17, paletteNum=15, baseBlock=8` using `TEXT_COLOR_TRANSPARENT` and non-overlapping `y` rows (`2, 18, 32, 48, 62/76/90, 114`).
  - Shows round title + opponent name, format + active parity level, stage twist, **full species lineup preview** (all 4 `partyFlags` variants, up to 6 mons in 2 columns), and `A: LOCK IN   B: SWAP SQUAD` (clean exit back to `MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY, 6, 6` with party healed and zero softlocks).
- **Live In-Battle "On-Air" HUD Strip (`src/battle_interface.c`, `include/battle_interface.h`, `src/battle_main.c`):**
  - Persistent dynamic window on **`BG2`** (`charBaseIndex=1, mapBaseIndex=30, priority=1`):
    - Geometry: `tilemapLeft=2, tilemapTop=0, width=26, height=2` (top rafters/sky strip above healthboxes & sprites)
    - VRAM: **`baseBlock = 0x01A0`** (`0x01A0..0x01D3`, 52 tiles in `charBase 1`; clear of `B_WIN_VS_*` `0x0020..0x009F`, `B_WIN_LEVEL_UP_BOX` `0x0100..0x016D`, `B_WIN_LEVEL_UP_BANNER` `0x016E..0x0191`)
    - Palette: **`BG_PLTT_ID(5)`** (reuses `ApplyStadiumBroadcastUIPalette()`: slate-navy fill `14`, white `12/15`, gold `1/2`, cyan `3/4`)
  - Shows Mode/Round (`QF`/`SF`/`FIN`/`SPAR`/`ARENA`), live **Hype %** (flashes gold `SHOWTIME!` at 100% / Fever tier), Turn (`T1`..`T8`, flashing `SD!` at Turn 9+), and Weather/Format (`RAIN`/`SUN`/`SAND`/`HAIL`/`2v2`).
  - Auto-hides cleanly during `gDoingBattleAnim`, non-zero `BG2` scroll, battle outcome, and `ReturnFromBattleToOverworld()`.
- **Arcade-Show Combat Physics, Parity & AI (`src/battle_anim.c`, `src/battle_main.c`, `src/data/trainers.h`, `src/data/trainer_parties.h`):**
  - **Flat-Level Parity:** Retains the safer opponent-scaling model in `src/battle_main.c` (scales opponent party up to `playerMaxLv` without mutating `gPlayerParty`, avoiding faint/EXP/evolution/SaveBlock bugs).
  - **True Showtime Fever Swing:** When Hype hits `100%` (capped once per match via `stadiumHypeFeverUsed`), triggers `StartStadiumElementalFlash(TYPE_ELECTRIC, 12, 8)` + impact shake (`12` frames, strength `3`) + letterbox/scanline + `SE_APPLAUSE` + `+1 Atk & SpA` (`+1 Speed` on Champion bracket) + **`1/8 max HP` rally heal** synced to `gPlayerParty`.
  - **Mid-Match Arena Shifts (Turn 3 / 6):** Scoped strictly to official Drome bouts (`bracket 1..4`) — triggers electric flash + `SE_APPLAUSE` + `+15` Hype spark, and rotates weather (`SUN → RAIN → SAND → SUN`, 5 turns) on Climate (`3`) and Champion (`4`) stages.
  - **Sudden Death (Turn 9+):** Scoped strictly to Drome/Exhibition bouts (`bracket 1..6`, never wild Perim catches) — deals deterministic **`1/16 max HP`** chip damage per turn (clamped to `1 HP` min with `SetMonData` + `UpdateHealthboxAttribute` on the correct `gPlayerParty`/`gEnemyParty` slot so stall dies with zero faint desync).
  - **Competitive AI & Held Items:** Upgraded all 12 Drome bracket/exhibition trainers (`SPARRING`, `FALLARBOR_2`, `MIDTIER`/`MAY`, `ROOKIE_1/2`, `LINEAGE_1/2`, `CHAMPION_1/2`, `VERDANTURF_1/2`, `FALLARBOR_1`) to `AI_SCRIPT_CHECK_BAD_MOVE | AI_SCRIPT_TRY_TO_FAINT | AI_SCRIPT_CHECK_VIABILITY | AI_SCRIPT_SETUP_FIRST_TURN | AI_SCRIPT_HP_AWARE` (plus `AI_SCRIPT_DOUBLE_BATTLE` on Doubles-eligible brackets) and `BRENDAN_PLACEHOLDER`/`LAB_AIDE` to add `TRY_TO_FAINT | CHECK_VIABILITY`. Equipped `CHAMPION_1/2` and `FALLARBOR_2` with `ITEM_CHOICE_BAND`, `ITEM_LUM_BERRY`, `ITEM_QUICK_CLAW`, `ITEM_SCOPE_LENS`, `ITEM_FOCUS_BAND`, `ITEM_SITRUS_BERRY`, and `ITEM_LEFTOVERS`.
- **Start Menu & Show Dialogue (`src/start_menu.c`, `src/strings.c`, `src/battle_message.c`):**
  - Updated Start Menu labels: `POKéDEX`→`SCANNER`, `POKéMON`→`ROSTER`, `BAG`→`GEAR`, `POKéNAV`→`COMMS`, `DROME`→`PORT` (`SAVE` and `OPTION` unchanged).
  - Refreshed announcer, Hype, and Stage Twist banners for punchy Saturday-morning battle-show energy (every added visible line `<= 38` chars, zero forbidden charmap characters).

