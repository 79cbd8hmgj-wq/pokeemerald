#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_controllers.h"
#include "battle_interface.h"
#include "bg.h"
#include "contest.h"
#include "decompress.h"
#include "dma3.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "scanline_effect.h"
#include "constants/songs.h"
#include "constants/rgb.h"
#include "main.h"
#include "m4a.h"
#include "palette.h"
#include "pokemon.h"
#include "sound.h"
#include "battle_message.h"
#include "battle_util.h"
#include "sprite.h"
#include "task.h"
#include "constants/battle_anim.h"

/*
    This file handles the commands for the macros defined in
    battle_anim_script.inc and used in battle_anim_scripts.s
*/

#define ANIM_SPRITE_INDEX_COUNT 8

extern const u16 gMovesWithQuietBGM[];
extern const u8 *const gBattleAnims_Moves[];

// Both battle sprites and the terrain move by just 2-3 pixels.
// No persistent offsets or animation task ownership are changed.
s16 GetStadiumImpactShake(void)
{
    u8 frames;
    s16 strength;

    if (gBattleStruct == NULL || gBattleStruct->stadiumImpactFrames == 0)
        return 0;

    frames = gBattleStruct->stadiumImpactFrames;
    strength = gBattleStruct->stadiumImpactStrength;
    return (frames & 2) ? strength : -strength;
}

#define tShakeFrames data[0]
#define tShakeStrength data[1]
static void Task_StadiumCameraShake(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (tShakeFrames <= 0)
    {
        gBattle_BG3_X = 0;
        gBattle_BG3_Y = 0;
        DestroyTask(taskId);
        return;
    }

    tShakeFrames--;
    {
        s16 mag = (tShakeFrames > 2) ? tShakeStrength : (tShakeStrength > 1 ? 1 : 0);
        gBattle_BG3_X = (tShakeFrames & 1) ? mag : -mag;
        gBattle_BG3_Y = (tShakeFrames & 2) ? (mag >> 1) : -(mag >> 1);
    }
}

void StartStadiumCameraShake(u8 frames, u8 strength)
{
    u8 taskId;

    if (FuncIsActiveTask(Task_StadiumCameraShake))
        return;

    taskId = CreateTask(Task_StadiumCameraShake, 80);
    if (taskId != TASK_NONE)
    {
        gTasks[taskId].tShakeFrames = frames;
        gTasks[taskId].tShakeStrength = strength;
    }
}
#undef tShakeFrames
#undef tShakeStrength

#define TAG_STADIUM_CONFETTI 0xD240
#define MAX_STADIUM_CONFETTI 10

static const struct OamData sOamData_StadiumConfetti =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
};

static const union AnimCmd sAnim_StadiumConfetti[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnims_StadiumConfetti[] =
{
    sAnim_StadiumConfetti,
};

static void SpriteCB_StadiumConfetti(struct Sprite *sprite)
{
    sprite->y2 += 1 + (sprite->data[0] & 1);
    sprite->x2 += (sprite->y2 & 4) ? 1 : -1;
}

static const struct SpriteTemplate sSpriteTemplate_StadiumConfetti =
{
    .tileTag = TAG_STADIUM_CONFETTI,
    .paletteTag = TAG_STADIUM_CONFETTI,
    .oam = &sOamData_StadiumConfetti,
    .anims = sAnims_StadiumConfetti,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_StadiumConfetti,
};

static const struct CompressedSpriteSheet sSpriteSheet_StadiumConfetti =
{
    .data = gConfetti_Gfx,
    .size = 0x220,
    .tag = TAG_STADIUM_CONFETTI,
};

static const struct CompressedSpritePalette sSpritePalette_StadiumConfetti =
{
    .data = gConfetti_Pal,
    .tag = TAG_STADIUM_CONFETTI,
};

static void Task_StadiumConfettiBurst(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 i;

    if (--data[0] <= 0)
    {
        for (i = 0; i < MAX_STADIUM_CONFETTI; i++)
        {
            u8 spriteId = data[1 + i];
            if (spriteId < MAX_SPRITES && gSprites[spriteId].inUse
             && gSprites[spriteId].template == &sSpriteTemplate_StadiumConfetti)
            {
                DestroySprite(&gSprites[spriteId]);
            }
        }
        FreeSpriteTilesByTag(TAG_STADIUM_CONFETTI);
        FreeSpritePaletteByTag(TAG_STADIUM_CONFETTI);
        DestroyTask(taskId);
    }
}

void StartStadiumConfettiBurst(u8 count)
{
    u8 taskId;
    s32 i;

    if (FuncIsActiveTask(Task_StadiumConfettiBurst))
        return;
    if (count > MAX_STADIUM_CONFETTI)
        count = MAX_STADIUM_CONFETTI;

    taskId = CreateTask(Task_StadiumConfettiBurst, 85);
    if (taskId == TASK_NONE)
        return;

    LoadCompressedSpriteSheet(&sSpriteSheet_StadiumConfetti);
    LoadCompressedSpritePalette(&sSpritePalette_StadiumConfetti);
    if (GetSpriteTileStartByTag(TAG_STADIUM_CONFETTI) == 0xFFFF
     || IndexOfSpritePaletteTag(TAG_STADIUM_CONFETTI) == 0xFF)
    {
        FreeSpriteTilesByTag(TAG_STADIUM_CONFETTI);
        FreeSpritePaletteByTag(TAG_STADIUM_CONFETTI);
        DestroyTask(taskId);
        return;
    }

    gTasks[taskId].data[0] = 64;
    for (i = 0; i < MAX_STADIUM_CONFETTI; i++)
    {
        if (i < count)
        {
            s16 x = 24 + ((i * 192) / count);
            s16 y = 12 + ((i & 3) * 10);
            u8 spriteId = CreateSprite(&sSpriteTemplate_StadiumConfetti, x, y, 0);
            if (spriteId < MAX_SPRITES)
                gSprites[spriteId].data[0] = i;
            gTasks[taskId].data[1 + i] = spriteId;
        }
        else
        {
            gTasks[taskId].data[1 + i] = MAX_SPRITES;
        }
    }
}

/* =========================================================================
 * PR #32 Broadcast Camera Pass: Letterbox, Whip-Pan, Affine Zoom & H-Blank
 * All state lives in temporary static/task RAM; zero save struct impact.
 * ========================================================================= */
static EWRAM_DATA s16 sStadiumWhipPanX = 0;
static EWRAM_DATA u16 sSavedWin0H = 0;
static EWRAM_DATA u16 sSavedWin0V = 0;
static EWRAM_DATA u16 sSavedWin1H = 0;
static EWRAM_DATA u16 sSavedWin1V = 0;
static EWRAM_DATA u16 sSavedWinIn = 0;
static EWRAM_DATA u16 sSavedWinOut = 0;
static EWRAM_DATA u16 sSavedDispCnt = 0;
static EWRAM_DATA bool8 sLetterboxActive = 0;

static EWRAM_DATA u8 sZoomSpriteId = 0;
static EWRAM_DATA u8 sZoomMatrixNum = 0;
static EWRAM_DATA bool8 sZoomActive = FALSE;
static EWRAM_DATA u8 sZoomOriginalMatrixBits = 0;

static EWRAM_DATA u8 sScanlineMode = 0;
static EWRAM_DATA u16 sScanlinePhase = 0;
static EWRAM_DATA bool8 sScanlineActive = 0;
static EWRAM_DATA bool8 sScanlineOwnedHBlank = 0;

s16 GetStadiumCameraOffsetX(void)
{
    return sStadiumWhipPanX;
}

static void RestoreStadiumLetterboxRegs(void)
{
    if (!sLetterboxActive)
        return;

    gBattle_WIN0H = sSavedWin0H;
    gBattle_WIN0V = sSavedWin0V;
    gBattle_WIN1H = sSavedWin1H;
    gBattle_WIN1V = sSavedWin1V;
    SetGpuReg(REG_OFFSET_WIN0H, sSavedWin0H);
    SetGpuReg(REG_OFFSET_WIN0V, sSavedWin0V);
    SetGpuReg(REG_OFFSET_WIN1H, sSavedWin1H);
    SetGpuReg(REG_OFFSET_WIN1V, sSavedWin1V);
    SetGpuReg(REG_OFFSET_WININ, sSavedWinIn);
    SetGpuReg(REG_OFFSET_WINOUT, sSavedWinOut);
    SetGpuReg(REG_OFFSET_DISPCNT, sSavedDispCnt);
    sLetterboxActive = FALSE;
}

static void Task_StadiumLetterbox(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s16 phase = data[0];
    s16 curH = data[1];
    s16 targetH = data[2];
    s16 hold = data[3];

    if (phase == 0)
    {
        curH += 2;
        if (curH >= targetH)
        {
            curH = targetH;
            data[0] = 1;
        }
    }
    else if (phase == 1)
    {
        if (--hold <= 0)
            data[0] = 2;
        data[3] = hold;
    }
    else
    {
        curH -= 2;
        if (curH <= 0)
        {
            RestoreStadiumLetterboxRegs();
            DestroyTask(taskId);
            return;
        }
    }

    data[1] = curH;
    gBattle_WIN0H = WIN_RANGE(0, DISPLAY_WIDTH);
    gBattle_WIN0V = WIN_RANGE(curH, DISPLAY_HEIGHT - curH);
    SetGpuReg(REG_OFFSET_WIN0H, gBattle_WIN0H);
    SetGpuReg(REG_OFFSET_WIN0V, gBattle_WIN0V);
}

void StartStadiumLetterbox(u16 holdFrames, u8 barHeight)
{
    u8 taskId;

    if (sLetterboxActive || FuncIsActiveTask(Task_StadiumLetterbox))
        return;
    if (barHeight < 8)
        barHeight = 8;
    if (barHeight > 24)
        barHeight = 24;

    taskId = CreateTask(Task_StadiumLetterbox, 78);
    if (taskId == TASK_NONE)
        return;

    sSavedWin0H = gBattle_WIN0H;
    sSavedWin0V = gBattle_WIN0V;
    sSavedWin1H = gBattle_WIN1H;
    sSavedWin1V = gBattle_WIN1V;
    sSavedWinIn = GetGpuReg(REG_OFFSET_WININ);
    sSavedWinOut = GetGpuReg(REG_OFFSET_WINOUT);
    sSavedDispCnt = GetGpuReg(REG_OFFSET_DISPCNT);
    sLetterboxActive = TRUE;

    SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_ALL);
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG0);
    SetGpuReg(REG_OFFSET_DISPCNT, sSavedDispCnt | DISPCNT_WIN0_ON);

    gTasks[taskId].data[0] = 0;
    gTasks[taskId].data[1] = 0;
    gTasks[taskId].data[2] = barHeight;
    gTasks[taskId].data[3] = holdFrames;
}

static void Task_StadiumWhipPan(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s16 frame = data[0];
    s16 total = data[1];
    s16 maxOffset = data[2];
    s16 half;
    s16 offset;

    if (frame >= total)
    {
        sStadiumWhipPanX = 0;
        DestroyTask(taskId);
        return;
    }

    half = total >> 1;
    if (half <= 0)
        half = 1;

    if (frame < half)
        offset = (maxOffset * (frame + 1)) / half;
    else
        offset = (maxOffset * (total - frame)) / half;

    sStadiumWhipPanX = offset;
    data[0] = frame + 1;
}

void StartStadiumWhipPan(s8 dirX, u8 frames, u8 strength)
{
    u8 taskId;
    s16 maxOffset;

    if (FuncIsActiveTask(Task_StadiumWhipPan))
        return;
    if (dirX == 0 || frames < 4)
        return;
    if (strength > 24)
        strength = 24;

    taskId = CreateTask(Task_StadiumWhipPan, 79);
    if (taskId == TASK_NONE)
        return;

    maxOffset = (dirX > 0) ? (s16)strength : (s16)(-strength);
    gTasks[taskId].data[0] = 0;
    gTasks[taskId].data[1] = frames;
    gTasks[taskId].data[2] = maxOffset;
}

static bool8 StadiumZoomOwnsSprite(void)
{
    return sZoomActive && sZoomSpriteId < MAX_SPRITES
        && gSprites[sZoomSpriteId].inUse
        && gSprites[sZoomSpriteId].oam.affineMode == ST_OAM_AFFINE_NORMAL
        && gSprites[sZoomSpriteId].oam.matrixNum == sZoomMatrixNum;
}

static void RestoreStadiumSpriteZoom(void)
{
    // EWRAM starts cleared, so the explicit active flag is the ownership
    // sentinel; matrix 0 is valid. Do not free a matrix taken by a new sprite.
    if (StadiumZoomOwnsSprite())
    {
        gSprites[sZoomSpriteId].oam.affineMode = ST_OAM_AFFINE_OFF;
        gSprites[sZoomSpriteId].oam.matrixNum = sZoomOriginalMatrixBits;
        FreeOamMatrix(sZoomMatrixNum);
    }
    sZoomActive = FALSE;
}

static void Task_StadiumSpriteZoom(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s16 phase = data[0];
    s16 curInv = data[1];
    s16 targetInv = data[2];
    s16 hold = data[3];

    if (!StadiumZoomOwnsSprite())
    {
        RestoreStadiumSpriteZoom();
        DestroyTask(taskId);
        return;
    }

    if (phase == 0)
    {
        curInv -= 10;
        if (curInv <= targetInv)
        {
            curInv = targetInv;
            data[0] = 1;
        }
    }
    else if (phase == 1)
    {
        if (--hold <= 0)
            data[0] = 2;
        data[3] = hold;
    }
    else
    {
        curInv += 10;
        if (curInv >= 0x100)
        {
            RestoreStadiumSpriteZoom();
            DestroyTask(taskId);
            return;
        }
    }

    data[1] = curInv;
    SetOamMatrix(sZoomMatrixNum, (u16)curInv, 0, 0, (u16)curInv);
}

void StartStadiumSpriteZoom(u8 battlerId, u16 scalePct, u16 holdFrames)
{
    u8 spriteId;
    u8 matrixNum;
    u8 taskId;
    s16 targetInv;

    if (FuncIsActiveTask(Task_StadiumSpriteZoom) || sZoomActive)
        return;
    if (battlerId >= gBattlersCount)
        return;

    spriteId = gBattlerSpriteIds[battlerId];
    if (spriteId >= MAX_SPRITES || !gSprites[spriteId].inUse)
        return;
    if (gSprites[spriteId].oam.affineMode != ST_OAM_AFFINE_OFF)
        return;

    if (scalePct < 105)
        scalePct = 105;
    if (scalePct > 125)
        scalePct = 125;

    matrixNum = AllocOamMatrix();
    if (matrixNum == 0xFF)
        return;

    taskId = CreateTask(Task_StadiumSpriteZoom, 81);
    if (taskId == TASK_NONE)
    {
        FreeOamMatrix(matrixNum);
        return;
    }

    targetInv = (s16)((256 * 100) / scalePct);
    sZoomSpriteId = spriteId;
    sZoomMatrixNum = matrixNum;
    sZoomOriginalMatrixBits = gSprites[spriteId].oam.matrixNum;
    sZoomActive = TRUE;
    gSprites[spriteId].oam.affineMode = ST_OAM_AFFINE_NORMAL;
    gSprites[spriteId].oam.matrixNum = matrixNum;
    SetOamMatrix(matrixNum, 0x100, 0, 0, 0x100);

    gTasks[taskId].data[0] = 0;
    gTasks[taskId].data[1] = 0x100;
    gTasks[taskId].data[2] = targetInv;
    gTasks[taskId].data[3] = holdFrames;
}

static void HBlankCB_StadiumScanline(void)
{
    u16 vcount = REG_VCOUNT;
    s16 baseX = gBattle_BG3_X - GetStadiumImpactShake() + sStadiumWhipPanX;
    s16 wave;

    if (vcount >= DISPLAY_HEIGHT)
        return;

    if (sScanlineMode == 0)
    {
        wave = ((vcount + sScanlinePhase) & 2) ? 2 : -2;
        REG_BG3HOFS = (u16)(baseX + wave);
    }
    else if (vcount >= 80)
    {
        s16 depth = (s16)((vcount - 80) >> 4);
        wave = ((sScanlinePhase & 8) ? depth : -depth) >> 1;
        REG_BG3HOFS = (u16)(baseX + wave);
    }
    else
    {
        REG_BG3HOFS = (u16)baseX;
    }
}

static void StopStadiumScanlineAccent(void)
{
    if (!sScanlineActive)
        return;

    // Do not tear down a callback installed by another battle effect.
    if (gMain.hblankCallback == HBlankCB_StadiumScanline)
    {
        SetHBlankCallback(NULL);
        if (sScanlineOwnedHBlank)
            DisableInterrupts(INTR_FLAG_HBLANK);
    }
    sScanlineOwnedHBlank = FALSE;
    SetGpuReg(REG_OFFSET_BG3HOFS, (u16)(gBattle_BG3_X + sStadiumWhipPanX));
    SetGpuReg(REG_OFFSET_BG3VOFS, gBattle_BG3_Y);
    sScanlineActive = FALSE;
}

static void Task_StadiumScanlineAccent(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    sScanlinePhase++;
    if (--data[0] <= 0)
    {
        StopStadiumScanlineAccent();
        DestroyTask(taskId);
    }
}

void StartStadiumScanlineAccent(u8 mode, u16 frames)
{
    u8 taskId;

    if (sScanlineActive || FuncIsActiveTask(Task_StadiumScanlineAccent))
        return;
    if (gScanlineEffect.state != 0 || gMain.hblankCallback != NULL || frames == 0)
        return;

    taskId = CreateTask(Task_StadiumScanlineAccent, 82);
    if (taskId == TASK_NONE)
        return;

    sScanlineMode = mode;
    sScanlinePhase = 0;
    sScanlineActive = TRUE;
    sScanlineOwnedHBlank = TRUE;
    gTasks[taskId].data[0] = frames;
    SetHBlankCallback(HBlankCB_StadiumScanline);
    EnableInterrupts(INTR_FLAG_HBLANK);
}

static EWRAM_DATA bool8 sElementalFlashActive = 0;
static EWRAM_DATA u8 sStadiumHitstopFrames = 0;

static u16 GetStadiumElementalColor(u8 moveType)
{
    switch (moveType)
    {
    case TYPE_FIRE:     return RGB(31, 10, 2);
    case TYPE_WATER:    return RGB(4, 14, 31);
    case TYPE_ELECTRIC: return RGB(31, 29, 6);
    case TYPE_GRASS:    return RGB(6, 28, 10);
    case TYPE_ICE:      return RGB(14, 28, 31);
    case TYPE_FIGHTING: return RGB(30, 16, 4);
    case TYPE_POISON:   return RGB(20, 6, 26);
    case TYPE_GROUND:   return RGB(24, 17, 6);
    case TYPE_FLYING:   return RGB(18, 23, 30);
    case TYPE_PSYCHIC:  return RGB(30, 10, 22);
    case TYPE_BUG:      return RGB(18, 28, 6);
    case TYPE_ROCK:     return RGB(22, 18, 12);
    case TYPE_GHOST:    return RGB(10, 6, 22);
    case TYPE_DRAGON:   return RGB(16, 10, 30);
    case TYPE_DARK:     return RGB(6, 6, 10);
    case TYPE_STEEL:    return RGB(20, 24, 28);
    case TYPE_NORMAL:
    default:            return RGB(31, 31, 28);
    }
}

static void Task_StadiumElementalFlash(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (--data[0] <= 0)
    {
        sElementalFlashActive = FALSE;
        DestroyTask(taskId);
    }
}

void StartStadiumElementalFlash(u8 moveType, u16 holdFrames, u8 intensity)
{
    u8 taskId;
    u16 color;

    if (sElementalFlashActive || FuncIsActiveTask(Task_StadiumElementalFlash))
        return;
    if (gPaletteFade.active || holdFrames == 0)
        return;

    if (intensity < 3)
        intensity = 3;
    if (intensity > 12)
        intensity = 12;

    taskId = CreateTask(Task_StadiumElementalFlash, 83);
    if (taskId == TASK_NONE)
        return;

    color = GetStadiumElementalColor(moveType);
    sElementalFlashActive = TRUE;
    gTasks[taskId].data[0] = holdFrames;
    BeginNormalPaletteFade(PALETTES_BG, 0, intensity, 0, color);
}

void StartStadiumHitstop(u8 frames)
{
    if (frames > 8)
        frames = 8;
    if (frames > sStadiumHitstopFrames)
        sStadiumHitstopFrames = frames;
    if (gBattleStruct != NULL && frames > gBattleStruct->stadiumImpactFrames)
        gBattleStruct->stadiumImpactFrames = frames;
}

void TriggerStadiumMoveChoreography(u8 attacker, u8 target, u16 move, u8 moveType, u8 power, u8 flags)
{
    s8 dirToTarget;
    bool8 isSe = (flags & STADIUM_MOVE_FLAG_SE) != 0;
    bool8 isCrit = (flags & STADIUM_MOVE_FLAG_CRIT) != 0;
    bool8 isKo = (flags & STADIUM_MOVE_FLAG_KO) != 0;
    bool8 isBoss = (flags & STADIUM_MOVE_FLAG_BOSS) != 0;
    bool8 isWild = (flags & STADIUM_MOVE_FLAG_WILD) != 0;
    bool8 isSignature = (flags & STADIUM_MOVE_FLAG_SIGNATURE) != 0;

    (void)attacker;
    (void)move;

    dirToTarget = (GetBattlerSide(target) == B_SIDE_OPPONENT) ? 1 : -1;

    /* Tier 2: Signature Finisher (>= 110 BP, Critical Hit, or KO) */
    if (power >= 110 || isCrit || isKo)
    {
        StartStadiumCameraShake(8, 3);
        if (!isWild || isKo)
            StartStadiumLetterbox(22, 16);
        StartStadiumScanlineAccent(0, 18);
        StartStadiumWhipPan(dirToTarget, 18, 16);
        StartStadiumSpriteZoom(target, 120, 22);
        StartStadiumElementalFlash(moveType, 16, 10);
        if (isKo && isBoss)
        {
            StartStadiumHitstop(8);
            StartStadiumConfettiBurst(10);
            PlaySE(SE_APPLAUSE);
        }
        else if (isWild)
        {
            StartStadiumHitstop(2);
        }
        else
        {
            StartStadiumHitstop(5);
        }
        if (isCrit && !isSe)
            PlaySE(SE_PIN);
        return;
    }

    /* Tier 1: Heavy (80-109 BP or Super-Effective) */
    if (power >= 80 || isSe || isSignature)
    {
        StartStadiumCameraShake(5, 2);
        StartStadiumWhipPan(dirToTarget, 14, 10);
        StartStadiumSpriteZoom(target, 112, 16);
        StartStadiumElementalFlash(moveType, 10, 6);
        StartStadiumHitstop(isWild ? 2 : 3);
        if (!isSe)
            PlaySE(SE_EFFECTIVE);
        return;
    }

    /* Tier 0: Routine (< 80 BP, neutral) - crisp micro-choreography */
    StartStadiumCameraShake(4, 2);
    StartStadiumWhipPan(dirToTarget, 8, 6);
    StartStadiumSpriteZoom(attacker, 106, 8);
    StartStadiumHitstop(2);
    if ((moveType != TYPE_NORMAL && power >= 40) || power >= 50)
        StartStadiumElementalFlash(moveType, 8, (moveType != TYPE_NORMAL) ? 4 : 3);
}

void ResetStadiumCameraFX(void)
{
    u8 taskId;

    taskId = FindTaskIdByFunc(Task_StadiumCameraShake);
    if (taskId != TASK_NONE)
        DestroyTask(taskId);
    taskId = FindTaskIdByFunc(Task_StadiumConfettiBurst);
    if (taskId != TASK_NONE)
    {
        gTasks[taskId].data[0] = 1;
        Task_StadiumConfettiBurst(taskId);
    }

    taskId = FindTaskIdByFunc(Task_StadiumLetterbox);
    if (taskId != TASK_NONE)
        DestroyTask(taskId);
    RestoreStadiumLetterboxRegs();

    taskId = FindTaskIdByFunc(Task_StadiumWhipPan);
    if (taskId != TASK_NONE)
        DestroyTask(taskId);
    sStadiumWhipPanX = 0;

    taskId = FindTaskIdByFunc(Task_StadiumSpriteZoom);
    if (taskId != TASK_NONE)
        DestroyTask(taskId);
    RestoreStadiumSpriteZoom();

    taskId = FindTaskIdByFunc(Task_StadiumScanlineAccent);
    if (taskId != TASK_NONE)
        DestroyTask(taskId);
    StopStadiumScanlineAccent();

    taskId = FindTaskIdByFunc(Task_StadiumElementalFlash);
    if (taskId != TASK_NONE)
        DestroyTask(taskId);
    sElementalFlashActive = FALSE;
    sStadiumHitstopFrames = 0;

    gBattle_BG3_X = 0;
    gBattle_BG3_Y = 0;
    SetGpuReg(REG_OFFSET_BG3HOFS, 0);
    SetGpuReg(REG_OFFSET_BG3VOFS, 0);
    if (gBattleStruct != NULL)
    {
        gBattleStruct->stadiumImpactFrames = 0;
        gBattleStruct->stadiumImpactDarken = FALSE;
        gBattleStruct->stadiumArenaMoodFrames = 0;
        gBattleStruct->stadiumHype = 0;
        gBattleStruct->stadiumHypePeak = 0;
        gBattleStruct->stadiumHypeTier = 0;
        gBattleStruct->stadiumHypeFeverUsed = FALSE;
        gBattleStruct->stadiumRecapShown = FALSE;
        gBattleStruct->stadiumHypeBonus = 0;
        gBattleStruct->stadiumArcMutatorUsed = FALSE;
        gBattleStruct->stadiumPerimSpark = FALSE;
        gBattleStruct->stadiumScoutBounty = 0;
    }
}

u8 AddStadiumHype(u8 amount, u8 battlerId)
{
    u16 next;
    u8 bracket = 0;

    if (gBattleStruct == NULL || !(gBattleTypeFlags & BATTLE_TYPE_TRAINER) || !StadiumPresentationEnabled())
        return 0xFF;

    if (IsOfficialDromeTournamentBattle())
    {
        bracket = VarGet(VAR_STADIUM_TOURNAMENT_BRACKET);
        if (bracket == 1)
            amount = (amount * 3) / 2;
        else if (bracket == 4)
            amount = (amount * 5) / 4;
    }

    next = (u16)gBattleStruct->stadiumHype + amount;
    if (next > 100)
        next = 100;
    gBattleStruct->stadiumHype = (u8)next;

    if (gBattleStruct->stadiumHype > gBattleStruct->stadiumHypePeak)
        gBattleStruct->stadiumHypePeak = gBattleStruct->stadiumHype;

    if (gBattleStruct->stadiumHype >= 100 && !gBattleStruct->stadiumHypeFeverUsed)
    {
        gBattleStruct->stadiumHypeFeverUsed = TRUE;
        gBattleStruct->stadiumHypeTier = 3;
        gBattleStruct->stadiumHype = 40;
        gBattleStruct->stadiumImpactFrames = 12;
        gBattleStruct->stadiumImpactStrength = 3;
        gBattleStruct->stadiumImpactDarken = FALSE;
        StartStadiumElementalFlash(TYPE_ELECTRIC, 12, 8);
        StartStadiumLetterbox(22, 16);
        StartStadiumScanlineAccent(1, 20);
        PlaySE(SE_APPLAUSE);
        if (battlerId < gBattlersCount && GetBattlerSide(battlerId) == B_SIDE_PLAYER)
        {
            u16 rallyHeal;

            if (gBattleMons[battlerId].statStages[STAT_ATK] < 12)
                gBattleMons[battlerId].statStages[STAT_ATK]++;
            if (gBattleMons[battlerId].statStages[STAT_SPATK] < 12)
                gBattleMons[battlerId].statStages[STAT_SPATK]++;
            if (bracket == 4 && gBattleMons[battlerId].statStages[STAT_SPEED] < 12)
                gBattleMons[battlerId].statStages[STAT_SPEED]++;
            rallyHeal = gBattleMons[battlerId].maxHP / 8;
            if (rallyHeal == 0)
                rallyHeal = 1;
            if (gBattleMons[battlerId].hp > 0 && gBattleMons[battlerId].hp < gBattleMons[battlerId].maxHP)
            {
                u16 newHp = gBattleMons[battlerId].hp + rallyHeal;
                if (newHp > gBattleMons[battlerId].maxHP)
                    newHp = gBattleMons[battlerId].maxHP;
                gBattleMons[battlerId].hp = newHp;
                SetMonData(&gPlayerParty[gBattlerPartyIndexes[battlerId]], MON_DATA_HP, &gBattleMons[battlerId].hp);
            }
        }
        return STADIUM_ANNOUNCER_HYPE_FEVER;
    }

    if (gBattleStruct->stadiumHype >= 75 && gBattleStruct->stadiumHypeTier < 2)
    {
        gBattleStruct->stadiumHypeTier = 2;
        PlaySE(SE_APPLAUSE);
        return STADIUM_ANNOUNCER_HYPE_ELECTRIC;
    }

    if (gBattleStruct->stadiumHype >= 50 && gBattleStruct->stadiumHypeTier < 1)
    {
        gBattleStruct->stadiumHypeTier = 1;
        StartStadiumElementalFlash(TYPE_ELECTRIC, 10, 5);
        return STADIUM_ANNOUNCER_HYPE_HEATED;
    }

    return 0xFF;
}

// BG3 terrain uses palette slots 2-4. Darken the *displayed* colors only,
// after the normal palette transfer, so the next transfer restores them.
void ApplyStadiumImpactPalette(void)
{
    u16 i;
    u16 scale;
    volatile u16 *palette = (volatile u16 *)BG_PLTT;

    if (gBattleStruct == NULL || gPaletteFade.active || gPaletteFade.bufferTransferDisabled)
        return;

    if (gBattleStruct->stadiumImpactDarken && gBattleStruct->stadiumImpactFrames != 0)
    {
        scale = gBattleStruct->stadiumImpactFrames > 3 ? 12 : 14;
        for (i = BG_PLTT_ID(2); i < BG_PLTT_ID(5); i++)
        {
            u16 color = gPlttBufferFaded[i];
            u16 r = ((color & 31) * scale) >> 4;
            u16 g = (((color >> 5) & 31) * scale) >> 4;
            u16 b = (((color >> 10) & 31) * scale) >> 4;
            palette[i] = r | (g << 5) | (b << 10);
        }
    }
    else if (gBattleStruct->stadiumArenaMoodFrames != 0)
    {
        gBattleStruct->stadiumArenaMoodFrames--;
        for (i = BG_PLTT_ID(2); i < BG_PLTT_ID(5); i++)
        {
            u16 color = gPlttBufferFaded[i];
            u16 r = ((color & 31) * 14) >> 4;
            u16 g = (((color >> 5) & 31) * 14) >> 4;
            u16 b = (((color >> 10) & 31) * 15) >> 4;
            palette[i] = r | (g << 5) | (b << 10);
        }
    }
}

static void Cmd_loadspritegfx(void);
static void Cmd_unloadspritegfx(void);
static void Cmd_createsprite(void);
static void Cmd_createvisualtask(void);
static void Cmd_delay(void);
static void Cmd_waitforvisualfinish(void);
static void Cmd_nop(void);
static void Cmd_nop2(void);
static void Cmd_end(void);
static void Cmd_playse(void);
static void Cmd_monbg(void);
static void Cmd_clearmonbg(void);
static void Cmd_setalpha(void);
static void Cmd_blendoff(void);
static void Cmd_call(void);
static void Cmd_return(void);
static void Cmd_setarg(void);
static void Cmd_choosetwoturnanim(void);
static void Cmd_jumpifmoveturn(void);
static void Cmd_goto(void);
static void Cmd_fadetobg(void);
static void Cmd_restorebg(void);
static void Cmd_waitbgfadeout(void);
static void Cmd_waitbgfadein(void);
static void Cmd_changebg(void);
static void Cmd_playsewithpan(void);
static void Cmd_setpan(void);
static void Cmd_panse(void);
static void Cmd_loopsewithpan(void);
static void Cmd_waitplaysewithpan(void);
static void Cmd_setbldcnt(void);
static void Cmd_createsoundtask(void);
static void Cmd_waitsound(void);
static void Cmd_jumpargeq(void);
static void Cmd_monbg_static(void);
static void Cmd_clearmonbg_static(void);
static void Cmd_jumpifcontest(void);
static void Cmd_fadetobgfromset(void);
static void Cmd_panse_adjustnone(void);
static void Cmd_panse_adjustall(void);
static void Cmd_splitbgprio(void);
static void Cmd_splitbgprio_all(void);
static void Cmd_splitbgprio_foes(void);
static void Cmd_invisible(void);
static void Cmd_visible(void);
static void Cmd_teamattack_moveback(void);
static void Cmd_teamattack_movefwd(void);
static void Cmd_stopsound(void);

static void RunAnimScriptCommand(void);
static void Task_UpdateMonBg(u8 taskId);
static void FlipBattlerBgTiles(void);
static void Task_ClearMonBg(u8 taskId);
static void Task_ClearMonBgStatic(u8 taskId);
static void Task_FadeToBg(u8 taskId);
static void Task_PanFromInitialToTarget(u8 taskId);
static void Task_LoopAndPlaySE(u8 taskId);
static void Task_WaitAndPlaySE(u8 taskId);
static void LoadDefaultBg(void);
static void LoadMoveBg(u16 bgId);

EWRAM_DATA static const u8 *sBattleAnimScriptPtr = NULL;
EWRAM_DATA static const u8 *sBattleAnimScriptRetAddr = NULL;
EWRAM_DATA void (*gAnimScriptCallback)(void) = NULL;
EWRAM_DATA static s8 sAnimFramesToWait = 0;
EWRAM_DATA bool8 gAnimScriptActive = FALSE;
EWRAM_DATA u8 gAnimVisualTaskCount = 0;
EWRAM_DATA u8 gAnimSoundTaskCount = 0;
EWRAM_DATA struct DisableStruct *gAnimDisableStructPtr = NULL;
EWRAM_DATA s32 gAnimMoveDmg = 0;
EWRAM_DATA u16 gAnimMovePower = 0;
EWRAM_DATA static u16 sAnimSpriteIndexArray[ANIM_SPRITE_INDEX_COUNT] = {0};
EWRAM_DATA u8 gAnimFriendship = 0;
EWRAM_DATA u16 gWeatherMoveAnim = 0;
EWRAM_DATA s16 gBattleAnimArgs[ANIM_ARGS_COUNT] = {0};
EWRAM_DATA static u16 sSoundAnimFramesToWait = 0;
EWRAM_DATA static u8 sMonAnimTaskIdArray[2] = {0};
EWRAM_DATA u8 gAnimMoveTurn = 0;
EWRAM_DATA static u8 sAnimBackgroundFadeState = 0;
EWRAM_DATA static u16 sAnimMoveIndex = 0; // Set but unused.
EWRAM_DATA u8 gBattleAnimAttacker = 0;
EWRAM_DATA u8 gBattleAnimTarget = 0;
EWRAM_DATA u16 gAnimBattlerSpecies[MAX_BATTLERS_COUNT] = {0};
EWRAM_DATA u8 gAnimCustomPanning = 0;

#include "data/battle_anim.h"

static void (*const sScriptCmdTable[])(void) =
{
    Cmd_loadspritegfx,        // 0x00
    Cmd_unloadspritegfx,      // 0x01
    Cmd_createsprite,         // 0x02
    Cmd_createvisualtask,     // 0x03
    Cmd_delay,                // 0x04
    Cmd_waitforvisualfinish,  // 0x05
    Cmd_nop,                  // 0x06
    Cmd_nop2,                 // 0x07
    Cmd_end,                  // 0x08
    Cmd_playse,               // 0x09
    Cmd_monbg,                // 0x0A
    Cmd_clearmonbg,           // 0x0B
    Cmd_setalpha,             // 0x0C
    Cmd_blendoff,             // 0x0D
    Cmd_call,                 // 0x0E
    Cmd_return,               // 0x0F
    Cmd_setarg,               // 0x10
    Cmd_choosetwoturnanim,    // 0x11
    Cmd_jumpifmoveturn,       // 0x12
    Cmd_goto,                 // 0x13
    Cmd_fadetobg,             // 0x14
    Cmd_restorebg,            // 0x15
    Cmd_waitbgfadeout,        // 0x16
    Cmd_waitbgfadein,         // 0x17
    Cmd_changebg,             // 0x18
    Cmd_playsewithpan,        // 0x19
    Cmd_setpan,               // 0x1A
    Cmd_panse,                // 0x1B
    Cmd_loopsewithpan,        // 0x1C
    Cmd_waitplaysewithpan,    // 0x1D
    Cmd_setbldcnt,            // 0x1E
    Cmd_createsoundtask,      // 0x1F
    Cmd_waitsound,            // 0x20
    Cmd_jumpargeq,            // 0x21
    Cmd_monbg_static,         // 0x22
    Cmd_clearmonbg_static,    // 0x23
    Cmd_jumpifcontest,        // 0x24
    Cmd_fadetobgfromset,      // 0x25
    Cmd_panse_adjustnone,     // 0x26
    Cmd_panse_adjustall,      // 0x27
    Cmd_splitbgprio,          // 0x28
    Cmd_splitbgprio_all,      // 0x29
    Cmd_splitbgprio_foes,     // 0x2A
    Cmd_invisible,            // 0x2B
    Cmd_visible,              // 0x2C
    Cmd_teamattack_moveback,  // 0x2D
    Cmd_teamattack_movefwd,   // 0x2E
    Cmd_stopsound,            // 0x2F
};

void ClearBattleAnimationVars(void)
{
    s32 i;

    sAnimFramesToWait = 0;
    gAnimScriptActive = FALSE;
    gAnimVisualTaskCount = 0;
    gAnimSoundTaskCount = 0;
    gAnimDisableStructPtr = NULL;
    gAnimMoveDmg = 0;
    gAnimMovePower = 0;
    gAnimFriendship = 0;

    // Clear index array.
    for (i = 0; i < ANIM_SPRITE_INDEX_COUNT; i++)
        sAnimSpriteIndexArray[i] = 0xFFFF;

    // Clear anim args.
    for (i = 0; i < ANIM_ARGS_COUNT; i++)
        gBattleAnimArgs[i] = 0;

    sMonAnimTaskIdArray[0] = TASK_NONE;
    sMonAnimTaskIdArray[1] = TASK_NONE;
    gAnimMoveTurn = 0;
    sAnimBackgroundFadeState = 0;
    sAnimMoveIndex = 0;
    gBattleAnimAttacker = 0;
    gBattleAnimTarget = 0;
    gAnimCustomPanning = 0;
}

void DoMoveAnim(u16 move)
{
    gBattleAnimAttacker = gBattlerAttacker;
    gBattleAnimTarget = gBattlerTarget;
    LaunchBattleAnimation(gBattleAnims_Moves, move, TRUE);
}

void LaunchBattleAnimation(const u8 *const animsTable[], u16 tableId, bool8 isMoveAnim)
{
    s32 i;

    if (!IsContest())
    {
        InitPrioritiesForVisibleBattlers();
        UpdateOamPriorityInAllHealthboxes(0);
        for (i = 0; i < MAX_BATTLERS_COUNT; i++)
        {
            if (GetBattlerSide(i) != B_SIDE_PLAYER)
                gAnimBattlerSpecies[i] = GetMonData(&gEnemyParty[gBattlerPartyIndexes[i]], MON_DATA_SPECIES);
            else
                gAnimBattlerSpecies[i] = GetMonData(&gPlayerParty[gBattlerPartyIndexes[i]], MON_DATA_SPECIES);
        }
    }
    else
    {
        for (i = 0; i < CONTESTANT_COUNT; i++)
            gAnimBattlerSpecies[i] = gContestResources->moveAnim->species;
    }

    if (!isMoveAnim)
        sAnimMoveIndex = 0;
    else
        sAnimMoveIndex = tableId;

    for (i = 0; i < ANIM_ARGS_COUNT; i++)
        gBattleAnimArgs[i] = 0;

    sMonAnimTaskIdArray[0] = TASK_NONE;
    sMonAnimTaskIdArray[1] = TASK_NONE;
    sBattleAnimScriptPtr = animsTable[tableId];
    gAnimScriptActive = TRUE;
    sAnimFramesToWait = 0;
    gAnimScriptCallback = RunAnimScriptCommand;

    for (i = 0; i < ANIM_SPRITE_INDEX_COUNT; i++)
        sAnimSpriteIndexArray[i] = 0xFFFF;

    if (isMoveAnim)
    {
        for (i = 0; gMovesWithQuietBGM[i] != 0xFFFF; i++)
        {
            if (tableId == gMovesWithQuietBGM[i])
            {
                m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, 128);
                break;
            }
        }
    }

    gBattle_WIN0H = 0;
    gBattle_WIN0V = 0;
    gBattle_WIN1H = 0;
    gBattle_WIN1V = 0;
}

void DestroyAnimSprite(struct Sprite *sprite)
{
    FreeSpriteOamMatrix(sprite);
    DestroySprite(sprite);
    gAnimVisualTaskCount--;
}

void DestroyAnimVisualTask(u8 taskId)
{
    DestroyTask(taskId);
    gAnimVisualTaskCount--;
}

void DestroyAnimSoundTask(u8 taskId)
{
    DestroyTask(taskId);
    gAnimSoundTaskCount--;
}

static void AddSpriteIndex(u16 index)
{
    s32 i;

    for (i = 0; i < ANIM_SPRITE_INDEX_COUNT; i++)
    {
        if (sAnimSpriteIndexArray[i] == 0xFFFF)
        {
            sAnimSpriteIndexArray[i] = index;
            return;
        }
    }
}

static void ClearSpriteIndex(u16 index)
{
    s32 i;

    for (i = 0; i < ANIM_SPRITE_INDEX_COUNT; i++)
    {
        if (sAnimSpriteIndexArray[i] == index)
        {
            sAnimSpriteIndexArray[i] = 0xFFFF;
            return;
        }
    }
}

static void WaitAnimFrameCount(void)
{
    if (sAnimFramesToWait <= 0)
    {
        gAnimScriptCallback = RunAnimScriptCommand;
        sAnimFramesToWait = 0;
    }
    else
    {
        sAnimFramesToWait--;
    }
}

static void RunAnimScriptCommand(void)
{
    do
    {
        sScriptCmdTable[sBattleAnimScriptPtr[0]]();
    } while (sAnimFramesToWait == 0 && gAnimScriptActive);
}

static void Cmd_loadspritegfx(void)
{
    u16 index;

    sBattleAnimScriptPtr++;
    index = T1_READ_16(sBattleAnimScriptPtr);
    LoadCompressedSpriteSheetUsingHeap(&gBattleAnimPicTable[GET_TRUE_SPRITE_INDEX(index)]);
    LoadCompressedSpritePaletteUsingHeap(&gBattleAnimPaletteTable[GET_TRUE_SPRITE_INDEX(index)]);
    sBattleAnimScriptPtr += 2;
    AddSpriteIndex(GET_TRUE_SPRITE_INDEX(index));
    sAnimFramesToWait = 1;
    gAnimScriptCallback = WaitAnimFrameCount;
}

static void Cmd_unloadspritegfx(void)
{
    u16 index;

    sBattleAnimScriptPtr++;
    index = T1_READ_16(sBattleAnimScriptPtr);
    FreeSpriteTilesByTag(gBattleAnimPicTable[GET_TRUE_SPRITE_INDEX(index)].tag);
    FreeSpritePaletteByTag(gBattleAnimPicTable[GET_TRUE_SPRITE_INDEX(index)].tag);
    sBattleAnimScriptPtr += 2;
    ClearSpriteIndex(GET_TRUE_SPRITE_INDEX(index));
}

static void Cmd_createsprite(void)
{
    s32 i;
    const struct SpriteTemplate *template;
    u8 argVar;
    u8 argsCount;
    s16 subpriority;

    sBattleAnimScriptPtr++;
    template = (const struct SpriteTemplate *)(T2_READ_32(sBattleAnimScriptPtr));
    sBattleAnimScriptPtr += 4;

    argVar = sBattleAnimScriptPtr[0];
    sBattleAnimScriptPtr++;

    argsCount = sBattleAnimScriptPtr[0];
    sBattleAnimScriptPtr++;
    for (i = 0; i < argsCount; i++)
    {
        gBattleAnimArgs[i] = T1_READ_16(sBattleAnimScriptPtr);
        sBattleAnimScriptPtr += 2;
    }

    if (argVar & ANIMSPRITE_IS_TARGET)
    {
        argVar ^= ANIMSPRITE_IS_TARGET;
        if (argVar >= 64)
            argVar -= 64;
        else
            argVar *= -1;

        subpriority = GetBattlerSpriteSubpriority(gBattleAnimTarget) + (s8)(argVar);
    }
    else
    {
        if (argVar >= 64)
            argVar -= 64;
        else
            argVar *= -1;

        subpriority = GetBattlerSpriteSubpriority(gBattleAnimAttacker) + (s8)(argVar);
    }

    if (subpriority < 3)
        subpriority = 3;

    CreateSpriteAndAnimate(
        template,
        GetBattlerSpriteCoord(gBattleAnimTarget, BATTLER_COORD_X_2),
        GetBattlerSpriteCoord(gBattleAnimTarget, BATTLER_COORD_Y_PIC_OFFSET),
        subpriority);
    gAnimVisualTaskCount++;
}

static void Cmd_createvisualtask(void)
{
    TaskFunc taskFunc;
    u8 taskPriority;
    u8 taskId;
    u8 numArgs;
    s32 i;

    sBattleAnimScriptPtr++;

    taskFunc = (TaskFunc)T2_READ_32(sBattleAnimScriptPtr);
    sBattleAnimScriptPtr += 4;

    taskPriority = sBattleAnimScriptPtr[0];
    sBattleAnimScriptPtr++;

    numArgs = sBattleAnimScriptPtr[0];
    sBattleAnimScriptPtr++;

    for (i = 0; i < numArgs; i++)
    {
        gBattleAnimArgs[i] = T1_READ_16(sBattleAnimScriptPtr);
        sBattleAnimScriptPtr += 2;
    }

    taskId = CreateTask(taskFunc, taskPriority);
    taskFunc(taskId);
    gAnimVisualTaskCount++;
}

static void Cmd_delay(void)
{
    sBattleAnimScriptPtr++;
    sAnimFramesToWait = sBattleAnimScriptPtr[0];
    if (sAnimFramesToWait == 0)
        sAnimFramesToWait = -1;
    sBattleAnimScriptPtr++;
    gAnimScriptCallback = WaitAnimFrameCount;
}

// Wait for visual tasks to finish.
static void Cmd_waitforvisualfinish(void)
{
    if (gAnimVisualTaskCount == 0)
    {
        sBattleAnimScriptPtr++;
        sAnimFramesToWait = 0;
    }
    else
    {
        sAnimFramesToWait = 1;
    }
}

static void Cmd_nop(void)
{
}

static void Cmd_nop2(void)
{
}

static void Cmd_end(void)
{
    s32 i;
    bool32 continuousAnim = FALSE;

    // Keep waiting as long as there are animations to be done.
    if (gAnimVisualTaskCount != 0 || gAnimSoundTaskCount != 0
     || sMonAnimTaskIdArray[0] != TASK_NONE || sMonAnimTaskIdArray[1] != TASK_NONE)
    {
        sSoundAnimFramesToWait = 0;
        sAnimFramesToWait = 1;
        return;
    }

    // Finish the sound effects.
    if (IsSEPlaying())
    {
        if (++sSoundAnimFramesToWait <= 90) // Wait 90 frames, then halt the sound effect.
        {
            sAnimFramesToWait = 1;
            return;
        }
        else
        {
            m4aMPlayStop(&gMPlayInfo_SE1);
            m4aMPlayStop(&gMPlayInfo_SE2);
        }
    }

    // The SE has halted, so set the SE Frame Counter to 0 and continue.
    sSoundAnimFramesToWait = 0;

    for (i = 0; i < ANIM_SPRITE_INDEX_COUNT; i++)
    {
        if (sAnimSpriteIndexArray[i] != 0xFFFF)
        {
            FreeSpriteTilesByTag(gBattleAnimPicTable[sAnimSpriteIndexArray[i]].tag);
            FreeSpritePaletteByTag(gBattleAnimPicTable[sAnimSpriteIndexArray[i]].tag);
            sAnimSpriteIndexArray[i] = 0xFFFF; // set terminator.
        }
    }

    if (!continuousAnim) // May have been used for debug?
    {
        m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, 256);
        if (!IsContest())
        {
            InitPrioritiesForVisibleBattlers();
            UpdateOamPriorityInAllHealthboxes(1);
        }
        gAnimScriptActive = FALSE;
    }
}

static void Cmd_playse(void)
{
    sBattleAnimScriptPtr++;
    PlaySE(T1_READ_16(sBattleAnimScriptPtr));
    sBattleAnimScriptPtr += 2;
}

// These two tasks share context and similar task data
// To differentiate them the task data for Task_UpdateMonBg is prefixed t2

// Task data for Task_InitUpdateMonBg
#define tBattlerId  data[0]
#define tInBg2      data[1]
#define tActive     data[2]
#define tIsPartner  data[3]

// Task data for Task_UpdateMonBg
#define t2_SpriteId  data[0]
#define t2_SpriteX   data[1]
#define t2_SpriteY   data[2]
#define t2_BgX       data[3]
#define t2_BgY       data[4]
#define t2_InBg2     data[5]
#define t2_BattlerId data[6]

static void Task_InitUpdateMonBg(u8 taskId)
{
    u8 updateTaskId;

    s16 *data = gTasks[taskId].data;
    u8 battlerSpriteId = gBattlerSpriteIds[tBattlerId];
    gSprites[battlerSpriteId].invisible = TRUE;

    if (!tActive)
    {
        DestroyAnimVisualTask(taskId);
        return;
    }

    updateTaskId = CreateTask(Task_UpdateMonBg, 10);
    gTasks[updateTaskId].t2_SpriteId = battlerSpriteId;
    gTasks[updateTaskId].t2_SpriteX = gSprites[battlerSpriteId].x + gSprites[battlerSpriteId].x2;
    gTasks[updateTaskId].t2_SpriteY = gSprites[battlerSpriteId].y + gSprites[battlerSpriteId].y2;

    if (!tInBg2)
    {
        gTasks[updateTaskId].t2_BgX = gBattle_BG1_X;
        gTasks[updateTaskId].t2_BgY = gBattle_BG1_Y;
    }
    else
    {
        gTasks[updateTaskId].t2_BgX = gBattle_BG2_X;
        gTasks[updateTaskId].t2_BgY = gBattle_BG2_Y;
    }

    gTasks[updateTaskId].t2_InBg2 = tInBg2;
    gTasks[updateTaskId].t2_BattlerId = tBattlerId;
    sMonAnimTaskIdArray[tIsPartner] = updateTaskId;
    DestroyAnimVisualTask(taskId);
}

static void Cmd_monbg(void)
{
    bool8 toBG_2;
    u8 taskId;
    u8 battler;
    u8 animBattler;

    sBattleAnimScriptPtr++;

    animBattler = sBattleAnimScriptPtr[0];
    if (animBattler & ANIM_TARGET)
        battler = gBattleAnimTarget;
    else
        battler = gBattleAnimAttacker;

    // Move designated battler to background
    if (IsBattlerSpriteVisible(battler))
    {
        u8 position = GetBattlerPosition(battler);
        if (position == B_POSITION_OPPONENT_LEFT || position == B_POSITION_PLAYER_RIGHT || IsContest())
            toBG_2 = FALSE;
        else
            toBG_2 = TRUE;

        MoveBattlerSpriteToBG(battler, toBG_2, FALSE);
        taskId = CreateTask(Task_InitUpdateMonBg, 10);
        gAnimVisualTaskCount++;
        gTasks[taskId].tBattlerId = battler;
        gTasks[taskId].tInBg2 = toBG_2;
        gTasks[taskId].tActive = TRUE;
        gTasks[taskId].tIsPartner = FALSE;

    }

    // Move battler's partner to background
    battler ^= BIT_FLANK;
    if (IsBattlerSpriteVisible(battler))
    {
        u8 position = GetBattlerPosition(battler);
        if (position == B_POSITION_OPPONENT_LEFT || position == B_POSITION_PLAYER_RIGHT || IsContest())
            toBG_2 = FALSE;
        else
            toBG_2 = TRUE;

        MoveBattlerSpriteToBG(battler, toBG_2, FALSE);
        taskId = CreateTask(Task_InitUpdateMonBg, 10);
        gAnimVisualTaskCount++;
        gTasks[taskId].tBattlerId = battler;
        gTasks[taskId].tInBg2 = toBG_2;
        gTasks[taskId].tActive = TRUE;
        gTasks[taskId].tIsPartner = TRUE;
    }

    sBattleAnimScriptPtr++;
    sAnimFramesToWait = 1;
    gAnimScriptCallback = WaitAnimFrameCount;
}

bool8 IsBattlerSpriteVisible(u8 battler)
{
    if (IsContest())
    {
        if (battler == gBattleAnimAttacker)
            return TRUE;
        else
            return FALSE;
    }
    if (!IsBattlerSpritePresent(battler))
        return FALSE;
    if (IsContest())
        return TRUE; // This line won't ever be reached.
    if (!gBattleSpritesDataPtr->battlerData[battler].invisible || !gSprites[gBattlerSpriteIds[battler]].invisible)
        return TRUE;

    return FALSE;
}

void MoveBattlerSpriteToBG(u8 battler, bool8 toBG_2, bool8 setSpriteInvisible)
{
    struct BattleAnimBgData animBg;
    u8 battlerSpriteId;

    if (!toBG_2)
    {
        u8 battlerPosition;

        if (IsContest() == TRUE)
        {
            RequestDma3Fill(0, (void *)(BG_SCREEN_ADDR(16)), 0x2000, 1);
            RequestDma3Fill(0xFF, (void *)(BG_SCREEN_ADDR(30)), 0x1000, 0);
        }
        else
        {
            RequestDma3Fill(0, (void *)(BG_SCREEN_ADDR(8)), 0x2000, 1);
            RequestDma3Fill(0xFF, (void *)(BG_SCREEN_ADDR(28)), 0x1000, 0);
        }

        GetBattleAnimBg1Data(&animBg);
        CpuFill16(0, animBg.bgTiles, 0x1000);
        CpuFill16(0xFF, animBg.bgTilemap, 0x800);

        SetAnimBgAttribute(1, BG_ANIM_PRIORITY, 2);
        SetAnimBgAttribute(1, BG_ANIM_SCREEN_SIZE, 1);
        SetAnimBgAttribute(1, BG_ANIM_AREA_OVERFLOW_MODE, 0);

        battlerSpriteId = gBattlerSpriteIds[battler];

        gBattle_BG1_X =  -(gSprites[battlerSpriteId].x + gSprites[battlerSpriteId].x2) + 0x20;
        if (IsContest() && IsSpeciesNotUnown(gContestResources->moveAnim->species))
            gBattle_BG1_X--;

        gBattle_BG1_Y =  -(gSprites[battlerSpriteId].y + gSprites[battlerSpriteId].y2) + 0x20;
        if (setSpriteInvisible)
            gSprites[gBattlerSpriteIds[battler]].invisible = TRUE;

        SetGpuReg(REG_OFFSET_BG1HOFS, gBattle_BG1_X);
        SetGpuReg(REG_OFFSET_BG1VOFS, gBattle_BG1_Y);

        LoadPalette(&gPlttBufferUnfaded[OBJ_PLTT_ID(battler)], BG_PLTT_ID(animBg.paletteId), PLTT_SIZE_4BPP);
        CpuCopy32(&gPlttBufferUnfaded[OBJ_PLTT_ID(battler)], (void *)(BG_PLTT + PLTT_OFFSET_4BPP(animBg.paletteId)), PLTT_SIZE_4BPP);

        if (IsContest())
            battlerPosition = 0;
        else
            battlerPosition = GetBattlerPosition(battler);

        DrawBattlerOnBg(1, 0, 0, battlerPosition, animBg.paletteId, animBg.bgTiles, animBg.bgTilemap, animBg.tilesOffset);

        if (IsContest())
            FlipBattlerBgTiles();
    }
    else
    {
        RequestDma3Fill(0, (void *)(BG_SCREEN_ADDR(12)), 0x2000, 1);
        RequestDma3Fill(0, (void *)(BG_SCREEN_ADDR(30)), 0x1000, 1);
        GetBattleAnimBgData(&animBg, 2);
        CpuFill16(0, animBg.bgTiles + 0x1000, 0x1000);
        CpuFill16(0, animBg.bgTilemap + 0x400, 0x800);
        SetAnimBgAttribute(2, BG_ANIM_PRIORITY, 2);
        SetAnimBgAttribute(2, BG_ANIM_SCREEN_SIZE, 1);
        SetAnimBgAttribute(2, BG_ANIM_AREA_OVERFLOW_MODE, 0);

        battlerSpriteId = gBattlerSpriteIds[battler];

        gBattle_BG2_X =  -(gSprites[battlerSpriteId].x + gSprites[battlerSpriteId].x2) + 0x20;
        gBattle_BG2_Y =  -(gSprites[battlerSpriteId].y + gSprites[battlerSpriteId].y2) + 0x20;

        if (setSpriteInvisible)
            gSprites[gBattlerSpriteIds[battler]].invisible = TRUE;

        SetGpuReg(REG_OFFSET_BG2HOFS, gBattle_BG2_X);
        SetGpuReg(REG_OFFSET_BG2VOFS, gBattle_BG2_Y);

        LoadPalette(&gPlttBufferUnfaded[OBJ_PLTT_ID(battler)], BG_PLTT_ID(9), PLTT_SIZE_4BPP);
        CpuCopy32(&gPlttBufferUnfaded[OBJ_PLTT_ID(battler)], (void *)(BG_PLTT + PLTT_OFFSET_4BPP(9)), PLTT_SIZE_4BPP);

        DrawBattlerOnBg(2, 0, 0, GetBattlerPosition(battler), animBg.paletteId, animBg.bgTiles + 0x1000, animBg.bgTilemap + 0x400, animBg.tilesOffset);
    }
}

static void FlipBattlerBgTiles(void)
{
    s32 i, j;
    struct BattleAnimBgData animBg;
    u16 *ptr;

    if (IsSpeciesNotUnown(gContestResources->moveAnim->species))
    {
        GetBattleAnimBg1Data(&animBg);
        ptr = animBg.bgTilemap;
        for (i = 0; i < 8; i++)
        {
            for (j = 0; j < 4; j++)
            {
                u16 temp;
                SWAP(ptr[j + i * 32], ptr[7 - j + i * 32], temp);
            }
        }
        for (i = 0; i < 8; i++)
        {
            for (j = 0; j < 8; j++)
                ptr[j + i * 32] ^= 0x400;
        }
    }
}

void RelocateBattleBgPal(u16 paletteNum, u16 *dest, u32 offset, bool8 largeScreen)
{
    s32 i, j;
    s32 size;

    if (!largeScreen)
        size = 32;
    else
        size = 64;
    paletteNum <<= 12;
    for (i = 0; i < size; i++)
    {
        for (j = 0; j < 32; j++)
            dest[j + i * 32] = ((dest[j + i * 32] & 0xFFF) | paletteNum) + offset;
    }
}

void ResetBattleAnimBg(bool8 toBG2)
{
    struct BattleAnimBgData animBg;
    GetBattleAnimBg1Data(&animBg);

    if (!toBG2 || IsContest())
    {
        ClearBattleAnimBg(1);
        gBattle_BG1_X = 0;
        gBattle_BG1_Y = 0;
    }
    else
    {
        ClearBattleAnimBg(2);
        gBattle_BG2_X = 0;
        gBattle_BG2_Y = 0;
    }
}

static void Task_UpdateMonBg(u8 taskId)
{
    u8 spriteId, battler;
    s16 x, y;
    struct BattleAnimBgData animBg;

    spriteId = gTasks[taskId].t2_SpriteId;
    battler = gTasks[taskId].t2_BattlerId;
    GetBattleAnimBg1Data(&animBg);
    x = gTasks[taskId].t2_SpriteX - (gSprites[spriteId].x + gSprites[spriteId].x2);
    y = gTasks[taskId].t2_SpriteY - (gSprites[spriteId].y + gSprites[spriteId].y2);

    if (!gTasks[taskId].t2_InBg2)
    {
        gBattle_BG1_X = x + gTasks[taskId].t2_BgX;
        gBattle_BG1_Y = y + gTasks[taskId].t2_BgY;
        CpuCopy32(&gPlttBufferFaded[OBJ_PLTT_ID(battler)], &gPlttBufferFaded[BG_PLTT_ID(animBg.paletteId)], PLTT_SIZE_4BPP);
    }
    else
    {
        gBattle_BG2_X = x + gTasks[taskId].t2_BgX;
        gBattle_BG2_Y = y + gTasks[taskId].t2_BgY;
        CpuCopy32(&gPlttBufferFaded[OBJ_PLTT_ID(battler)], &gPlttBufferFaded[BG_PLTT_ID(9)], PLTT_SIZE_4BPP);
    }
}

#undef tBattlerId
#undef tInBg2
#undef tActive
#undef tIsPartner

#undef t2_SpriteId
#undef t2_SpriteX
#undef t2_SpriteY
#undef t2_BgX
#undef t2_BgY
#undef t2_InBg2
#undef t2_BattlerId

static void Cmd_clearmonbg(void)
{
    u8 animBattlerId;
    u8 battler;
    u8 taskId;

    sBattleAnimScriptPtr++;
    animBattlerId = sBattleAnimScriptPtr[0];

    if (animBattlerId == ANIM_ATTACKER)
        animBattlerId = ANIM_ATK_PARTNER;
    else if (animBattlerId == ANIM_TARGET)
        animBattlerId = ANIM_DEF_PARTNER;

    if (animBattlerId == ANIM_ATTACKER || animBattlerId == ANIM_ATK_PARTNER)
        battler = gBattleAnimAttacker;
    else
        battler = gBattleAnimTarget;

    if (sMonAnimTaskIdArray[0] != TASK_NONE)
        gSprites[gBattlerSpriteIds[battler]].invisible = FALSE;
    if (animBattlerId > 1 && sMonAnimTaskIdArray[1] != TASK_NONE)
        gSprites[gBattlerSpriteIds[BATTLE_PARTNER(battler)]].invisible = FALSE;
    else
        animBattlerId = 0;

    taskId = CreateTask(Task_ClearMonBg, 5);
    gTasks[taskId].data[0] = animBattlerId;
    gTasks[taskId].data[2] = battler;

    sBattleAnimScriptPtr++;
}

static void Task_ClearMonBg(u8 taskId)
{
    gTasks[taskId].data[1]++;
    if (gTasks[taskId].data[1] != 1)
    {
        u8 to_BG2;
        u8 position = GetBattlerPosition(gTasks[taskId].data[2]);
        if (position == B_POSITION_OPPONENT_LEFT || position == B_POSITION_PLAYER_RIGHT || IsContest())
            to_BG2 = FALSE;
        else
            to_BG2 = TRUE;

        if (sMonAnimTaskIdArray[0] != TASK_NONE)
        {
            ResetBattleAnimBg(to_BG2);
            DestroyTask(sMonAnimTaskIdArray[0]);
            sMonAnimTaskIdArray[0] = TASK_NONE;
        }
        if (gTasks[taskId].data[0] > 1)
        {
            ResetBattleAnimBg(to_BG2 ^ 1);
            DestroyTask(sMonAnimTaskIdArray[1]);
            sMonAnimTaskIdArray[1] = TASK_NONE;
        }
        DestroyTask(taskId);
    }
}

// Equivalent to Cmd_monbg but never creates Task_InitUpdateMonBg / Task_UpdateMonBg
static void Cmd_monbg_static(void)
{
    bool8 toBG_2;
    u8 battler;
    u8 animBattlerId;

    sBattleAnimScriptPtr++;

    animBattlerId = sBattleAnimScriptPtr[0];

    if (animBattlerId == ANIM_ATTACKER)
        animBattlerId = ANIM_ATK_PARTNER;
    else if (animBattlerId == ANIM_TARGET)
        animBattlerId = ANIM_DEF_PARTNER;

    if (animBattlerId == ANIM_ATTACKER || animBattlerId == ANIM_ATK_PARTNER)
        battler = gBattleAnimAttacker;
    else
        battler = gBattleAnimTarget;

    if (IsBattlerSpriteVisible(battler))
    {
        u8 position = GetBattlerPosition(battler);
        if (position == B_POSITION_OPPONENT_LEFT || position == B_POSITION_PLAYER_RIGHT || IsContest())
            toBG_2 = FALSE;
        else
            toBG_2 = TRUE;

        MoveBattlerSpriteToBG(battler, toBG_2, FALSE);
    }

    battler ^= BIT_FLANK;
    if (animBattlerId > 1 && IsBattlerSpriteVisible(battler))
    {
        u8 position = GetBattlerPosition(battler);
        if (position == B_POSITION_OPPONENT_LEFT || position == B_POSITION_PLAYER_RIGHT || IsContest())
            toBG_2 = FALSE;
        else
            toBG_2 = TRUE;

        MoveBattlerSpriteToBG(battler, toBG_2, FALSE);
    }

    sBattleAnimScriptPtr++;
}

static void Cmd_clearmonbg_static(void)
{
    u8 animBattlerId;
    u8 battler;
    u8 taskId;

    sBattleAnimScriptPtr++;
    animBattlerId = sBattleAnimScriptPtr[0];

    if (animBattlerId == ANIM_ATTACKER)
        animBattlerId = ANIM_ATK_PARTNER;
    else if (animBattlerId == ANIM_TARGET)
        animBattlerId = ANIM_DEF_PARTNER;

    if (animBattlerId == ANIM_ATTACKER || animBattlerId == ANIM_ATK_PARTNER)
        battler = gBattleAnimAttacker;
    else
        battler = gBattleAnimTarget;

    if (IsBattlerSpriteVisible(battler))
        gSprites[gBattlerSpriteIds[battler]].invisible = FALSE;
    if (animBattlerId > 1 && IsBattlerSpriteVisible(BATTLE_PARTNER(battler)))
        gSprites[gBattlerSpriteIds[BATTLE_PARTNER(battler)]].invisible = FALSE;
    else
        animBattlerId = 0;

    taskId = CreateTask(Task_ClearMonBgStatic, 5);
    gTasks[taskId].data[0] = animBattlerId;
    gTasks[taskId].data[2] = battler;

    sBattleAnimScriptPtr++;
}

static void Task_ClearMonBgStatic(u8 taskId)
{
    gTasks[taskId].data[1]++;
    if (gTasks[taskId].data[1] != 1)
    {
        bool8 toBG_2;
        u8 battler = gTasks[taskId].data[2];
        u8 position = GetBattlerPosition(battler);
        if (position == B_POSITION_OPPONENT_LEFT || position == B_POSITION_PLAYER_RIGHT || IsContest())
            toBG_2 = FALSE;
        else
            toBG_2 = TRUE;

        if (IsBattlerSpriteVisible(battler))
            ResetBattleAnimBg(toBG_2);
        if (gTasks[taskId].data[0] > 1 && IsBattlerSpriteVisible(BATTLE_PARTNER(battler)))
            ResetBattleAnimBg(toBG_2 ^ 1);

        DestroyTask(taskId);
    }
}

static void Cmd_setalpha(void)
{
    u16 half1, half2;

    sBattleAnimScriptPtr++;
    half1 = *(sBattleAnimScriptPtr++);
    half2 = *(sBattleAnimScriptPtr++) << 8;
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL);
    SetGpuReg(REG_OFFSET_BLDALPHA, half1 | half2);
}

static void Cmd_setbldcnt(void)
{
    u16 half1, half2;

    sBattleAnimScriptPtr++;
    half1 = *(sBattleAnimScriptPtr++);
    half2 = *(sBattleAnimScriptPtr++) << 8;
    SetGpuReg(REG_OFFSET_BLDCNT, half1 | half2);
}

static void Cmd_blendoff(void)
{
    sBattleAnimScriptPtr++;
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
}

static void Cmd_call(void)
{
    sBattleAnimScriptPtr++;
    sBattleAnimScriptRetAddr = sBattleAnimScriptPtr + 4;
    sBattleAnimScriptPtr = T2_READ_PTR(sBattleAnimScriptPtr);
}

static void Cmd_return(void)
{
    sBattleAnimScriptPtr = sBattleAnimScriptRetAddr;
}

static void Cmd_setarg(void)
{
    // Save original address to return to
    // after the T1_READ_16, + 4.
    // They could have equivalently just advanced
    // sBattleAnimScriptPtr by 2 afterwards.
    const u8 *addr = sBattleAnimScriptPtr;
    u16 value;
    u8 argId;

    sBattleAnimScriptPtr++;
    argId = sBattleAnimScriptPtr[0];
    sBattleAnimScriptPtr++;
    value = T1_READ_16(sBattleAnimScriptPtr);
    sBattleAnimScriptPtr = addr + 4;
    gBattleAnimArgs[argId] = value;
}

static void Cmd_choosetwoturnanim(void)
{
    sBattleAnimScriptPtr++;
    if (gAnimMoveTurn & 1)
        sBattleAnimScriptPtr += 4;
    sBattleAnimScriptPtr = T2_READ_PTR(sBattleAnimScriptPtr);
}

static void Cmd_jumpifmoveturn(void)
{
    u8 toCheck;
    sBattleAnimScriptPtr++;
    toCheck = sBattleAnimScriptPtr[0];
    sBattleAnimScriptPtr++;

    if (toCheck == gAnimMoveTurn)
        sBattleAnimScriptPtr = T2_READ_PTR(sBattleAnimScriptPtr);
    else
        sBattleAnimScriptPtr += 4;
}

static void Cmd_goto(void)
{
    sBattleAnimScriptPtr++;
    sBattleAnimScriptPtr = T2_READ_PTR(sBattleAnimScriptPtr);
}

// Uses of this function that rely on a TRUE return are expecting inBattle to not be ticked as defined in contest behavior.
// As a result, if misused, this function cannot reliably discern between field and contest status and could result in undefined behavior.
bool8 IsContest(void)
{
    if (!gMain.inBattle)
        return TRUE;
    else
        return FALSE;
}

#define tBackgroundId   data[0]
#define tState          data[10]

static void Cmd_fadetobg(void)
{
    u8 backgroundId;
    u8 taskId;

    sBattleAnimScriptPtr++;
    backgroundId = sBattleAnimScriptPtr[0];
    sBattleAnimScriptPtr++;
    taskId = CreateTask(Task_FadeToBg, 5);
    gTasks[taskId].tBackgroundId = backgroundId;
    sAnimBackgroundFadeState = 1;
}

static void Cmd_fadetobgfromset(void)
{
    u8 bg1, bg2, bg3;
    u8 taskId;

    sBattleAnimScriptPtr++;
    bg1 = sBattleAnimScriptPtr[0];
    bg2 = sBattleAnimScriptPtr[1];
    bg3 = sBattleAnimScriptPtr[2];
    sBattleAnimScriptPtr += 3;
    taskId = CreateTask(Task_FadeToBg, 5);

    if (IsContest())
        gTasks[taskId].tBackgroundId = bg3;
    else if (GetBattlerSide(gBattleAnimTarget) == B_SIDE_PLAYER)
        gTasks[taskId].tBackgroundId = bg2;
    else
        gTasks[taskId].tBackgroundId = bg1;

    sAnimBackgroundFadeState = 1;
}

static void Task_FadeToBg(u8 taskId)
{
    if (gTasks[taskId].tState == 0)
    {
        BeginHardwarePaletteFade(0xE8, 0, 0, 16, 0);
        gTasks[taskId].tState++;
        return;
    }
    if (gPaletteFade.active)
        return;
    if (gTasks[taskId].tState == 1)
    {
        gTasks[taskId].tState++;
        sAnimBackgroundFadeState = 2;
    }
    else if (gTasks[taskId].tState == 2)
    {
        s16 bgId = gTasks[taskId].tBackgroundId;

        if (bgId == -1)
            LoadDefaultBg();
        else
            LoadMoveBg(bgId);

        BeginHardwarePaletteFade(0xE8, 0, 16, 0, 1);
        gTasks[taskId].tState++;
        return;
    }
    if (gPaletteFade.active)
        return;
    if (gTasks[taskId].tState == 3)
    {
        DestroyTask(taskId);
        sAnimBackgroundFadeState = 0;
    }
}

static void LoadMoveBg(u16 bgId)
{
    if (IsContest())
    {
        const u32 *tilemap = gBattleAnimBackgroundTable[bgId].tilemap;
        void *dmaSrc;
        void *dmaDest;

        LZDecompressWram(tilemap, gDecompressionBuffer);
        RelocateBattleBgPal(GetBattleBgPaletteNum(), (void *)gDecompressionBuffer, 0x100, FALSE);
        dmaSrc = gDecompressionBuffer;
        dmaDest = (void *)BG_SCREEN_ADDR(26);
        DmaCopy32(3, dmaSrc, dmaDest, 0x800);
        LZDecompressVram(gBattleAnimBackgroundTable[bgId].image, (void *)BG_SCREEN_ADDR(4));
        LoadCompressedPalette(gBattleAnimBackgroundTable[bgId].palette, BG_PLTT_ID(GetBattleBgPaletteNum()), PLTT_SIZE_4BPP);
    }
    else
    {
        LZDecompressVram(gBattleAnimBackgroundTable[bgId].tilemap, (void *)BG_SCREEN_ADDR(26));
        LZDecompressVram(gBattleAnimBackgroundTable[bgId].image, (void *)BG_CHAR_ADDR(2));
        LoadCompressedPalette(gBattleAnimBackgroundTable[bgId].palette, BG_PLTT_ID(2), PLTT_SIZE_4BPP);
    }
}

static void LoadDefaultBg(void)
{
    if (IsContest())
        LoadContestBgAfterMoveAnim();
    else
        DrawMainBattleBackground();
}

static void Cmd_restorebg(void)
{
    u8 taskId;

    sBattleAnimScriptPtr++;
    taskId = CreateTask(Task_FadeToBg, 5);
    gTasks[taskId].tBackgroundId = -1;
    sAnimBackgroundFadeState = 1;
}

#undef tBackgroundId
#undef tState

static void Cmd_waitbgfadeout(void)
{
    if (sAnimBackgroundFadeState == 2)
    {
        sBattleAnimScriptPtr++;
        sAnimFramesToWait = 0;
    }
    else
    {
        sAnimFramesToWait = 1;
    }
}

static void Cmd_waitbgfadein(void)
{
    if (sAnimBackgroundFadeState == 0)
    {
        sBattleAnimScriptPtr++;
        sAnimFramesToWait = 0;
    }
    else
    {
        sAnimFramesToWait = 1;
    }
}

static void Cmd_changebg(void)
{
    sBattleAnimScriptPtr++;
    LoadMoveBg(sBattleAnimScriptPtr[0]);
    sBattleAnimScriptPtr++;
}

s8 BattleAnimAdjustPanning(s8 pan)
{
    if (!IsContest() && gBattleSpritesDataPtr->healthBoxesData[gBattleAnimAttacker].statusAnimActive)
    {
        if (GetBattlerSide(gBattleAnimAttacker) != B_SIDE_PLAYER)
            pan = SOUND_PAN_TARGET;
        else
            pan = SOUND_PAN_ATTACKER;
    }
    else if (IsContest())
    {
        if (gBattleAnimAttacker != gBattleAnimTarget || gBattleAnimAttacker != 2 || pan != SOUND_PAN_TARGET)
            pan *= -1;
    }
    else if (GetBattlerSide(gBattleAnimAttacker) == B_SIDE_PLAYER)
    {
        if (GetBattlerSide(gBattleAnimTarget) == B_SIDE_PLAYER)
        {
            if (pan == SOUND_PAN_TARGET)
                pan = SOUND_PAN_ATTACKER;
            else if (pan != SOUND_PAN_ATTACKER)
                pan *= -1;
        }
    }
    else if (GetBattlerSide(gBattleAnimTarget) == B_SIDE_OPPONENT)
    {
        if (pan == SOUND_PAN_ATTACKER)
            pan = SOUND_PAN_TARGET;
    }
    else
    {
        pan *= -1;
    }

    if (pan > SOUND_PAN_TARGET)
        pan = SOUND_PAN_TARGET;
    else if (pan < SOUND_PAN_ATTACKER)
        pan = SOUND_PAN_ATTACKER;

    return pan;
}

s8 BattleAnimAdjustPanning2(s8 pan)
{
    if (!IsContest() && gBattleSpritesDataPtr->healthBoxesData[gBattleAnimAttacker].statusAnimActive)
    {
        if (GetBattlerSide(gBattleAnimAttacker) != B_SIDE_PLAYER)
            pan = SOUND_PAN_TARGET;
        else
            pan = SOUND_PAN_ATTACKER;
    }
    else
    {
        if (GetBattlerSide(gBattleAnimAttacker) != B_SIDE_PLAYER || IsContest())
            pan = -pan;
    }
    return pan;
}

s16 KeepPanInRange(s16 panArg, int oldPan)
{
    s16 pan = panArg;

    if (pan > SOUND_PAN_TARGET)
        pan = SOUND_PAN_TARGET;
    else if (pan < SOUND_PAN_ATTACKER)
        pan = SOUND_PAN_ATTACKER;

    return pan;
}

s16 CalculatePanIncrement(s16 sourcePan, s16 targetPan, s16 incrementPan)
{
    s16 ret;

    if (sourcePan < targetPan)
        ret = ((incrementPan < 0) ? -incrementPan : incrementPan);
    else if (sourcePan > targetPan)
        ret = -((incrementPan < 0) ? -incrementPan : incrementPan);
    else
        ret = 0;

    return ret;
}

static void Cmd_playsewithpan(void)
{
    u16 songId;
    s8 pan;

    sBattleAnimScriptPtr++;
    songId = T1_READ_16(sBattleAnimScriptPtr);
    pan = sBattleAnimScriptPtr[2];
    PlaySE12WithPanning(songId, BattleAnimAdjustPanning(pan));
    sBattleAnimScriptPtr += 3;
}

static void Cmd_setpan(void)
{
    s8 pan;

    sBattleAnimScriptPtr++;
    pan = sBattleAnimScriptPtr[0];
    SE12PanpotControl(BattleAnimAdjustPanning(pan));
    sBattleAnimScriptPtr++;
}

#define tInitialPan     data[0]
#define tTargetPan      data[1]
#define tIncrementPan   data[2]
#define tFramesToWait   data[3]
#define tCurrentPan     data[4]
#define tFrameCounter   data[8]

static void Cmd_panse(void)
{
    u16 songNum;
    s8 currentPanArg, incrementPan, incrementPanArg, currentPan, targetPan;
    u8 framesToWait;
    u8 taskId;

    sBattleAnimScriptPtr++;
    songNum = T1_READ_16(sBattleAnimScriptPtr);
    currentPanArg = sBattleAnimScriptPtr[2];
    incrementPan = sBattleAnimScriptPtr[3]; // targetPan, var is re-used
    incrementPanArg = sBattleAnimScriptPtr[4];
    framesToWait = sBattleAnimScriptPtr[5];

    currentPan = BattleAnimAdjustPanning(currentPanArg);
    targetPan = BattleAnimAdjustPanning(incrementPan);
    incrementPan = CalculatePanIncrement(currentPan, targetPan, incrementPanArg);

    taskId = CreateTask(Task_PanFromInitialToTarget, 1);
    gTasks[taskId].tInitialPan = currentPan;
    gTasks[taskId].tTargetPan = targetPan;
    gTasks[taskId].tIncrementPan = incrementPan;
    gTasks[taskId].tFramesToWait = framesToWait;
    gTasks[taskId].tCurrentPan = currentPan;

    PlaySE12WithPanning(songNum, currentPan);

    gAnimSoundTaskCount++;
    sBattleAnimScriptPtr += 6;
}

void Task_PanFromInitialToTarget(u8 taskId)
{
    bool32 destroyTask = FALSE;
    if (gTasks[taskId].tFrameCounter++ >= gTasks[taskId].tFramesToWait)
    {
        s16 pan;
        s16 initialPanning, targetPanning, currentPan, incrementPan;

        gTasks[taskId].tFrameCounter = 0;
        initialPanning = gTasks[taskId].tInitialPan;
        targetPanning = gTasks[taskId].tTargetPan;
        currentPan = gTasks[taskId].tCurrentPan;
        incrementPan = gTasks[taskId].tIncrementPan;
        pan = currentPan + incrementPan;
        gTasks[taskId].tCurrentPan = pan;

        if (incrementPan == 0) // If we're not incrementing, just cancel the task immediately.
        {
            destroyTask = TRUE;
        }
        else if (initialPanning < targetPanning) // Panning increasing.
        {
            if (pan >= targetPanning) // Target reached.
                destroyTask = TRUE;
        }
        else // Panning decreasing.
        {
            if (pan <= targetPanning) // Target reached.
                destroyTask = TRUE;
        }

        if (destroyTask)
        {
            pan = targetPanning;
            DestroyTask(taskId);
            gAnimSoundTaskCount--;
        }

        SE12PanpotControl(pan);
    }
}

static void Cmd_panse_adjustnone(void)
{
    u16 songId;
    s8 currentPan, targetPan, incrementPan;
    u8 framesToWait;
    u8 taskId;

    sBattleAnimScriptPtr++;
    songId = T1_READ_16(sBattleAnimScriptPtr);
    currentPan = sBattleAnimScriptPtr[2];
    targetPan = sBattleAnimScriptPtr[3];
    incrementPan = sBattleAnimScriptPtr[4];
    framesToWait = sBattleAnimScriptPtr[5];

    taskId = CreateTask(Task_PanFromInitialToTarget, 1);
    gTasks[taskId].tInitialPan = currentPan;
    gTasks[taskId].tTargetPan = targetPan;
    gTasks[taskId].tIncrementPan = incrementPan;
    gTasks[taskId].tFramesToWait = framesToWait;
    gTasks[taskId].tCurrentPan = currentPan;

    PlaySE12WithPanning(songId, currentPan);

    gAnimSoundTaskCount++;
    sBattleAnimScriptPtr += 6;
}

static void Cmd_panse_adjustall(void)
{
    u16 songId;
    s8 targetPanArg, incrementPanArg, currentPanArg, currentPan, targetPan, incrementPan;
    u8 framesToWait;
    u8 taskId;

    sBattleAnimScriptPtr++;
    songId = T1_READ_16(sBattleAnimScriptPtr);
    currentPanArg = sBattleAnimScriptPtr[2];
    targetPanArg = sBattleAnimScriptPtr[3];
    incrementPanArg = sBattleAnimScriptPtr[4];
    framesToWait = sBattleAnimScriptPtr[5];

    currentPan = BattleAnimAdjustPanning2(currentPanArg);
    targetPan = BattleAnimAdjustPanning2(targetPanArg);
    incrementPan = BattleAnimAdjustPanning2(incrementPanArg);

    taskId = CreateTask(Task_PanFromInitialToTarget, 1);
    gTasks[taskId].tInitialPan = currentPan;
    gTasks[taskId].tTargetPan = targetPan;
    gTasks[taskId].tIncrementPan = incrementPan;
    gTasks[taskId].tFramesToWait = framesToWait;
    gTasks[taskId].tCurrentPan = currentPan;

    PlaySE12WithPanning(songId, currentPan);

    gAnimSoundTaskCount++;
    sBattleAnimScriptPtr += 6;
}

#undef tInitialPan
#undef tTargetPan
#undef tIncrementPan
#undef tFramesToWait
#undef tCurrentPan
#undef tFrameCounter

#define tSongId         data[0]
#define tPanning        data[1]
#define tFramesToWait   data[2]
#define tNumberOfPlays  data[3]
#define tFrameCounter   data[8]

static void Cmd_loopsewithpan(void)
{
    u16 songId;
    s8 panningArg, panning;
    u8 framesToWait, numberOfPlays;
    u8 taskId;

    sBattleAnimScriptPtr++;
    songId = T1_READ_16(sBattleAnimScriptPtr);
    panningArg = sBattleAnimScriptPtr[2];
    framesToWait = sBattleAnimScriptPtr[3];
    numberOfPlays = sBattleAnimScriptPtr[4];
    panning = BattleAnimAdjustPanning(panningArg);

    taskId = CreateTask(Task_LoopAndPlaySE, 1);
    gTasks[taskId].tSongId = songId;
    gTasks[taskId].tPanning = panning;
    gTasks[taskId].tFramesToWait = framesToWait;
    gTasks[taskId].tNumberOfPlays = numberOfPlays;
    gTasks[taskId].tFrameCounter = framesToWait;
    gTasks[taskId].func(taskId);

    gAnimSoundTaskCount++;
    sBattleAnimScriptPtr += 5;
}

static void Task_LoopAndPlaySE(u8 taskId)
{
    if (gTasks[taskId].tFrameCounter++ >= gTasks[taskId].tFramesToWait)
    {
        u16 songId;
        s8 panning;
        u8 numberOfPlays;

        gTasks[taskId].tFrameCounter = 0;
        songId = gTasks[taskId].tSongId;
        panning = gTasks[taskId].tPanning;
        numberOfPlays = --gTasks[taskId].tNumberOfPlays;
        PlaySE12WithPanning(songId, panning);
        if (numberOfPlays == 0)
        {
            DestroyTask(taskId);
            gAnimSoundTaskCount--;
        }
    }
}

#undef tSongId
#undef tPanning
#undef tFramesToWait
#undef tNumberOfPlays
#undef tFrameCounter

#define tSongId         data[0]
#define tPanning        data[1]
#define tFramesToWait   data[2]

static void Cmd_waitplaysewithpan(void)
{
    u16 songId;
    s8 panningArg, panning;
    u8 framesToWait;
    u8 taskId;

    sBattleAnimScriptPtr++;
    songId = T1_READ_16(sBattleAnimScriptPtr);
    panningArg = sBattleAnimScriptPtr[2];
    framesToWait = sBattleAnimScriptPtr[3];
    panning = BattleAnimAdjustPanning(panningArg);

    taskId = CreateTask(Task_WaitAndPlaySE, 1);
    gTasks[taskId].tSongId = songId;
    gTasks[taskId].tPanning = panning;
    gTasks[taskId].tFramesToWait = framesToWait;

    gAnimSoundTaskCount++;
    sBattleAnimScriptPtr += 4;
}

static void Task_WaitAndPlaySE(u8 taskId)
{
    if (gTasks[taskId].tFramesToWait-- <= 0)
    {
        PlaySE12WithPanning(gTasks[taskId].tSongId, gTasks[taskId].tPanning);
        DestroyTask(taskId);
        gAnimSoundTaskCount--;
    }
}

#undef tSongId
#undef tPanning
#undef tFramesToWait

static void Cmd_createsoundtask(void)
{
    TaskFunc func;
    u8 numArgs, taskId;
    s32 i;

    sBattleAnimScriptPtr++;
    func = (TaskFunc)T2_READ_32(sBattleAnimScriptPtr);
    sBattleAnimScriptPtr += 4;
    numArgs = sBattleAnimScriptPtr[0];
    sBattleAnimScriptPtr++;
    for (i = 0; i < numArgs; i++)
    {
        gBattleAnimArgs[i] = T1_READ_16(sBattleAnimScriptPtr);
        sBattleAnimScriptPtr += 2;
    }
    taskId = CreateTask(func, 1);
    func(taskId);
    gAnimSoundTaskCount++;
}

static void Cmd_waitsound(void)
{
    if (gAnimSoundTaskCount != 0)
    {
        sSoundAnimFramesToWait = 0;
        sAnimFramesToWait = 1;
    }
    else if (IsSEPlaying())
    {
        if (++sSoundAnimFramesToWait > 90)
        {
            m4aMPlayStop(&gMPlayInfo_SE1);
            m4aMPlayStop(&gMPlayInfo_SE2);
            sSoundAnimFramesToWait = 0;
        }
        else
        {
            sAnimFramesToWait = 1;
        }
    }
    else
    {
        sSoundAnimFramesToWait = 0;
        sBattleAnimScriptPtr++;
        sAnimFramesToWait = 0;
    }
}

static void Cmd_jumpargeq(void)
{
    u8 argId;
    s16 valueToCheck;

    sBattleAnimScriptPtr++;
    argId = sBattleAnimScriptPtr[0];
    valueToCheck = T1_READ_16(sBattleAnimScriptPtr + 1);

    if (valueToCheck == gBattleAnimArgs[argId])
        sBattleAnimScriptPtr = T2_READ_PTR(sBattleAnimScriptPtr + 3);
    else
        sBattleAnimScriptPtr += 7;
}

static void Cmd_jumpifcontest(void)
{
    sBattleAnimScriptPtr++;
    if (IsContest())
        sBattleAnimScriptPtr = T2_READ_PTR(sBattleAnimScriptPtr);
    else
        sBattleAnimScriptPtr += 4;
}

static void Cmd_splitbgprio(void)
{
    u8 wantedBattler;
    u8 battler;
    u8 battlerPosition;

    wantedBattler = sBattleAnimScriptPtr[1];
    sBattleAnimScriptPtr += 2;

    if (wantedBattler != ANIM_ATTACKER)
        battler = gBattleAnimTarget;
    else
        battler = gBattleAnimAttacker;

    // Apply only if the given battler is the lead (on left from team's perspective)
    battlerPosition = GetBattlerPosition(battler);
    if (!IsContest() && (battlerPosition == B_POSITION_PLAYER_LEFT || battlerPosition == B_POSITION_OPPONENT_RIGHT))
    {
        SetAnimBgAttribute(1, BG_ANIM_PRIORITY, 1);
        SetAnimBgAttribute(2, BG_ANIM_PRIORITY, 2);
    }
}

static void Cmd_splitbgprio_all(void)
{
    sBattleAnimScriptPtr++;
    if (!IsContest())
    {
        SetAnimBgAttribute(1, BG_ANIM_PRIORITY, 1);
        SetAnimBgAttribute(2, BG_ANIM_PRIORITY, 2);
    }
}

static void Cmd_splitbgprio_foes(void)
{
    u8 wantedBattler;
    u8 battlerPosition;
    u8 battler;

    wantedBattler = sBattleAnimScriptPtr[1];
    sBattleAnimScriptPtr += 2;

    // Apply only if the attacking the opposing side
    if (GetBattlerSide(gBattleAnimAttacker) != GetBattlerSide(gBattleAnimTarget))
    {
        if (wantedBattler != ANIM_ATTACKER)
            battler = gBattleAnimTarget;
        else
            battler = gBattleAnimAttacker;

        // Apply only if the given battler is the lead (on left from team's perspective)
        battlerPosition = GetBattlerPosition(battler);
        if (!IsContest() && (battlerPosition == B_POSITION_PLAYER_LEFT || battlerPosition == B_POSITION_OPPONENT_RIGHT))
        {
            SetAnimBgAttribute(1, BG_ANIM_PRIORITY, 1);
            SetAnimBgAttribute(2, BG_ANIM_PRIORITY, 2);
        }
    }
}

static void Cmd_invisible(void)
{
    u8 spriteId;

    spriteId = GetAnimBattlerSpriteId(sBattleAnimScriptPtr[1]);
    if (spriteId != SPRITE_NONE)
        gSprites[spriteId].invisible = TRUE;

    sBattleAnimScriptPtr += 2;
}

static void Cmd_visible(void)
{
    u8 spriteId;

    spriteId = GetAnimBattlerSpriteId(sBattleAnimScriptPtr[1]);
    if (spriteId != SPRITE_NONE)
        gSprites[spriteId].invisible = FALSE;

    sBattleAnimScriptPtr += 2;
}

// Below two commands are never used
static void Cmd_teamattack_moveback(void)
{
    u8 wantedBattler;
    u8 priorityRank;
    u8 spriteId;

    wantedBattler = sBattleAnimScriptPtr[1];
    sBattleAnimScriptPtr += 2;

    // Apply to double battles when attacking own side
    if (!IsContest() && IsDoubleBattle()
     && GetBattlerSide(gBattleAnimAttacker) == GetBattlerSide(gBattleAnimTarget))
    {
        if (wantedBattler == ANIM_ATTACKER)
        {
            priorityRank = GetBattlerSpriteBGPriorityRank(gBattleAnimAttacker);
            spriteId = GetAnimBattlerSpriteId(ANIM_ATTACKER);
        }
        else
        {
            priorityRank = GetBattlerSpriteBGPriorityRank(gBattleAnimTarget);
            spriteId = GetAnimBattlerSpriteId(ANIM_TARGET);
        }
        if (spriteId != SPRITE_NONE)
        {
            gSprites[spriteId].invisible = FALSE;
            if (priorityRank == 2)
                gSprites[spriteId].oam.priority = 3;

            if (priorityRank == 1)
                ResetBattleAnimBg(FALSE);
            else
                ResetBattleAnimBg(TRUE);
        }
    }
}

static void Cmd_teamattack_movefwd(void)
{
    u8 wantedBattler;
    u8 priorityRank;
    u8 spriteId;

    wantedBattler = sBattleAnimScriptPtr[1];
    sBattleAnimScriptPtr += 2;

    // Apply to double battles when attacking own side
    if (!IsContest() && IsDoubleBattle()
     && GetBattlerSide(gBattleAnimAttacker) == GetBattlerSide(gBattleAnimTarget))
    {
        if (wantedBattler == ANIM_ATTACKER)
        {
            priorityRank = GetBattlerSpriteBGPriorityRank(gBattleAnimAttacker);
            spriteId = GetAnimBattlerSpriteId(ANIM_ATTACKER);
        }
        else
        {
            priorityRank = GetBattlerSpriteBGPriorityRank(gBattleAnimTarget);
            spriteId = GetAnimBattlerSpriteId(ANIM_TARGET);
        }

        if (spriteId != SPRITE_NONE && priorityRank == 2)
            gSprites[spriteId].oam.priority = 2;
    }
}

static void Cmd_stopsound(void)
{
    m4aMPlayStop(&gMPlayInfo_SE1);
    m4aMPlayStop(&gMPlayInfo_SE2);
    sBattleAnimScriptPtr++;
}
