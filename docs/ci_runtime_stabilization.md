# CI and runtime stabilization

Baseline: master 0cc18d034596a8c40d874b4a7fc4cd6dfcb26e57; uploaded failed Actions job
136440594104. MODERN=0 stops at battle_bg.c:1002 because BlendPalette is
declared by util.h, not palette.h. A broader compile audit also found two
references to the nonexistent LoadStdWindowFrameGfx in field_specials.c.

Corrections:
- Include the actual palette helper declaration and gate arena tint to
  supported battles and in-range trainer IDs.
- Use the existing field textbox/border loader. Keep both board window tile
  allocations below the standard dialogue window at 0x194; hide any map-name
  popup first. Field scripts do not enter waitstate if setup fails.
- Guard the draft's give-mon failure before setting progression flags.
- Explicitly classify signature strikes in choreography (70-BP Leaf Blade)
  and only re-enter the hit instruction if a nonzero countdown was armed.
- Restore the full squad before evolutions, remapping level-up bits to
  original party slots; apply the promised gym/rival heal to reserves too.
  Prevent camera cleanup from overriding an unrelated HBlank callback,
  terminate residual camera/confetti effects, and guard confetti allocation.
- First PR CI passed C compilation but stopped at battle_scripts_1.s:3243.
  Replace the field-only waitfanfare with a valid battle waitmessage and
  use a registered 80-frame fanfare (MUS_LEVEL_UP); the original contest
  song was not in the fanfare table and silently fell back to this song.
- Second PR CI reached linking, which rejected ordinary writable .data
  in battle_anim.o. Move camera state to zero-initialized EWRAM, track
  affine ownership with an explicit active flag instead of an initialized
  nonzero sentinel, and preserve sprite flip bits when restoring.
- Add targeted host verification to the build workflow.

No persistent save types, indexes, flags or battle balance data changed.
Host tests exercise the actual extracted party restoration and hit command
with mocked engine dependencies, plus static field window bounds and
wait-state guards. This is not emulator coverage.

Commands: python3 tools/validate_stadium_runtime.py;
python3 tools/validate_rebalance.py; git diff --check.

## Emulator follow-up
- Neutral noncritical Leaf Blade (including Battle Scene Off), ordinary
  heavy hits, critical hits, misses and immunities.
- Gym/rival victory with six party members and a smaller match; verify
  reserve health/status, EXP, party ordering and a level-triggered evolution,
  especially Nincada at full and non-full party sizes. Also check defeat.
- Draft board all 36 choices and B cancellation; bracket in all three
  hubs; open immediately after entering a map and confirm dialogue/frame
  and surrounding map tiles remain intact.
- Camera/scanline effects across final KO, evolution, return to field,
  special battles and an immediate subsequent battle.

## Reconciliation with master a1a6b611 (uploaded job 136483883619)

The later opening/broadcast changes were merged without this PR, so the
rank-up script still assembled an unsupported field instruction. Preserve the
36-pick draft, lab bout, Hype, recap, ticker and prize shop while bringing
forward every previous stabilization. Correct the draft's 36-choice cancellation
sentinel, keep the new window below the dialogue tile allocation, and use
zero-initialized preview ownership with an independent OBJ palette. Fix picture
allocation failure cleanup and prevent draft progression without a party mon.
Hype now counts damage at HP application (including Battle Scene Off) and awards
KO points once even when the original print instruction resumes after a reaction.
The broadcast UI tint excludes unsupported special battle modes.

The draft board layout is compacted to stay within 396 allocated field tiles;
verify all four pages, preview visibility, long species names and hints in an
emulator. Verify Hype and recap across interrupted KO messages and with animations
off. The Lab scrimmage is retained unchanged pending an actual playthrough.

## Reconciliation with master bcae52d9 (uploaded job 136554124497)

The Port Console introduced a pointer array initialized by `_()` game-text byte
arrays. agbcc treats those scalar pointer initializers as invalid, producing
hundreds of warnings promoted to errors. Store the 15 labels as an 18-byte-wide
array of encoded strings instead. Preserve the latest Drome rank, encounter and
Arc Mutator changes; keep the Arc 1 +5 Hype bonus on damage application, not
on repeated animation instructions. Repair the Port Console window allocation,
initialization/task failure guard and new Hub Draft wait-state guard. Move the
Mauville arrival off Wally's spawn to the unobstructed tile (8, 8); validate
all 15 destination map bounds, collision bits and object/warp exclusions.
Initialize the default whiteout location in Slateport, because the new opening
skips the vanilla home sequence that used to set it.

The previous fixes remain unmerged on master; this merge brings them forward
without changing persistent save structure or species IDs. Emulator verification
is needed for the Drome new-game opening, draft retry, Port Console travel,
whiteout and return route, plus the prior runtime checklist. The Port Console
currently lives at the three Tent boards; a general return-to-Drome option from
Hoenn outside those boards remains a UX/progression issue to address separately.

## Drome quick-return and Perim bounty follow-up (master 0fd3a1a)

The PR #48 merge failed the ROM link in Actions log 136613642761: the
new quick-return event script referenced the nonexistent
`VAR_WEATHER_CHANGE_CYCLE`. Vanilla Emerald stores the route weather stage in
SaveBlock1; normal map loading already sets the destination's weather from its
header. Remove the invalid reference, preserve the route cycle and clear
temporary cycling-road, Strength and Flash flags before the warp.

The start-menu control lock is expected and must not reject the DROME action.
This action now skips the menu's generic black fade (the field warp handles
its own fade), requires the completed draft, and rejects active tournament,
Safari, link/Union Room, Trainer Hill, cruise, underwater and scripted states,
as well as the Drome itself. The normal warp command handles avatar reset.
The entry tile (6,6) is checked alongside the 15 Charter destinations.

Bounty grants now check actual AddBagItem results, with rollback if the second
item cannot be added. Only complete grants set the claim flag and pay money.
This prevents the shared-pocket one-free-slot failure, and retains all original
items, prices, claim flags and payout amounts. AddBagItem returns false rather
than dereferencing NULL if its temporary allocation fails. Registered fanfares
are used. No saved structures, species IDs or persistent flag assignments change.

Verification: host regression suite exercises the real C callback with mocked
field states, parses the actual reward script with a bounded shared-pocket
model, and validates entry coordinates; rebalance validator passes. The
changed C translation units pass the legacy agbcc compiler with asset
placeholders. Full ROM build is checked separately by GitHub Actions; emulator
playtesting of the resulting ROM is still required.
