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
- Draft board all nine choices and B cancellation; bracket in all three
  hubs; open immediately after entering a map and confirm dialogue/frame
  and surrounding map tiles remain intact.
- Camera/scanline effects across final KO, evolution, return to field,
  special battles and an immediate subsequent battle.
