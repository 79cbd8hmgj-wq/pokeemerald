#ifndef GUARD_STARTER_CHOOSE_H
#define GUARD_STARTER_CHOOSE_H

extern const u16 gBirchBagGrass_Pal[];
extern const u32 gBirchBagTilemap[];
extern const u32 gBirchGrassTilemap[];
extern const u32 gBirchBagGrass_Gfx[];
extern const u32 gPokeballSelection_Gfx[];

#define STADIUM_DRAFT_PER_PAGE 9
#define STADIUM_DRAFT_PAGES    4
#define STADIUM_DRAFT_COUNT    (STADIUM_DRAFT_PER_PAGE * STADIUM_DRAFT_PAGES)

u16 GetStarterPokemon(u16 chosenStarterId);
u16 GetStadiumDraftSpecies(u8 index);
void CB2_ChooseStarter(void);

#endif // GUARD_STARTER_CHOOSE_H
