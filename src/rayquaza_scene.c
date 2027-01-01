#include "global.h"
#include "rayquaza_scene.h"
#include "event_object_movement.h"
#include "sprite.h"
#include "task.h"
#include "graphics.h"
#include "bg.h"
#include "malloc.h"
#include "palette.h"
#include "scanline_effect.h"
#include "menu.h"
#include "menu_helpers.h"
#include "gpu_regs.h"
#include "decompress.h"
#include "sound.h"
#include "constants/songs.h"
#include "constants/rgb.h"
#include "constants/event_objects.h"
#include "constants/species.h"
#include "trig.h"
#include "util.h"
#include "random.h"

/*
    This file handles the cutscene where Circadra arrives to settle the Somnyx/Vigilion fight
    (Pokemon Dreamwake's version of Emerald's Rayquaza scene; the file and function names are unchanged).
    It consists of 5 separate scenes:
    - Vigilion and Somnyx facing off under a sky torn between day and night (RAY_ANIM_DUO_FIGHT)
    - Circadra taking flight                                                (RAY_ANIM_TAKES_FLIGHT)
    - Circadra emerging from a spotlight down through the clouds            (RAY_ANIM_DESCENDS)
    - Circadra diving                                                       (RAY_ANIM_CHARGES)
    - Circadra floating above Somnyx/Vigilion as they back away offscreen   (RAY_ANIM_CHASES_AWAY)

    A shortened version of the first scene is used when the player first arrives
    in Sootopolis during the conflict, before awakening Circadra (RAY_ANIM_DUO_FIGHT_PRE)
    This is indicated with the first two arguments to DoRayquazaScene

    All three legendaries are 64x64 sprites (graphics/rayquaza_scene/dreamwake/), enlarged
    with affine scaling and facing left unless flipped.
*/

enum
{
    RAY_ANIM_DUO_FIGHT_PRE,
    RAY_ANIM_DUO_FIGHT,
    RAY_ANIM_TAKES_FLIGHT,
    RAY_ANIM_DESCENDS,
    RAY_ANIM_CHARGES,
    RAY_ANIM_CHASES_AWAY,
    RAY_ANIM_END
};

#define TAG_SOMNYX        30505
#define TAG_VIGILION      30506
#define TAG_CIRCADRA      30507
#define TAG_FLIGHT_SMOKE  30555

#define MAX_SMOKE 10

// The two halves of the clash
#define CLASH_DAY_COLOR   RGB(31, 28, 13) // bleached, blinding gold
#define CLASH_NIGHT_COLOR RGB(4, 3, 15)   // deep twilight indigo

typedef u8 ALIGNED(4) TilemapBuffer[BG_SCREEN_SIZE];

struct RayquazaScene
{
    MainCallback exitCallback;
    TilemapBuffer tilemapBuffers[4];
    u16 unk; // never read
    u8 animId;
    bool8 endEarly;
    s16 revealedLightLine;
    s16 revealedLightTimer;
    u8 unused[12];
};

static EWRAM_DATA struct RayquazaScene *sRayScene = NULL;

static void CB2_InitRayquazaScene(void);
static void CB2_RayquazaScene(void);
static void Task_EndAfterFadeScreen(u8);

// RAY_ANIM_DUO_FIGHT_PRE / RAY_ANIM_DUO_FIGHT
static void Task_DuoFightAnim(u8);
static void Task_HandleDuoFight(u8);
static void Task_DuoFightEnd(u8);
static void DuoFightEnd(u8, s8);
static void Task_DuoFight_AnimateClouds(u8);
static void DuoFight_PanOffScene(u8);

// RAY_ANIM_TAKES_FLIGHT
static void Task_RayTakesFlightAnim(u8);
static void Task_HandleRayTakesFlight(u8);
static void Task_RayTakesFlightEnd(u8);
static void Task_TakesFlight_CreateSmoke(u8);
static void SpriteCB_TakesFlight_Smoke(struct Sprite *);

// RAY_ANIM_DESCENDS
static void Task_RayDescendsAnim(u8);
static void Task_HandleRayDescends(u8);
static void Task_RayDescendsEnd(u8);
static void CreateDescendsCircadraSprite(void);
static void SpriteCB_Descends_Circadra(struct Sprite *);

// RAY_ANIM_CHARGES
static void Task_RayChargesAnim(u8);
static void Task_HandleRayCharges(u8);
static void Task_RayChargesEnd(u8);
static void Task_RayCharges_ShakeCircadra(u8);
static void Task_RayCharges_FlyOffscreen(u8);
static void RayCharges_AnimateBg(void);

// RAY_ANIM_CHASES_AWAY
static void Task_RayChasesAwayAnim(u8);
static void Task_HandleRayChasesAway(u8);
static void Task_RayChasesAwayEnd(u8);
static void Task_ChasesAway_AnimateBg(u8);
static void ChasesAway_CreateTrioSprites(u8);
static void ChasesAway_DuoStartLeave(u8);
static void Task_ChasesAway_AnimateRing(u8);
static void SpriteCB_ChasesAway_SomnyxLeave(struct Sprite *);
static void SpriteCB_ChasesAway_VigilionLeave(struct Sprite *);
static void SpriteCB_ChasesAway_CircadraFloat(struct Sprite *);
static void SpriteCB_ChasesAway_Circadra(struct Sprite *);
static void SpriteCB_ChasesAway_DuoRingPush(struct Sprite *);

static const TaskFunc sTasksForAnimations[] =
{
    [RAY_ANIM_DUO_FIGHT_PRE] = Task_DuoFightAnim,
    [RAY_ANIM_DUO_FIGHT]     = Task_DuoFightAnim,
    [RAY_ANIM_TAKES_FLIGHT]  = Task_RayTakesFlightAnim,
    [RAY_ANIM_DESCENDS]      = Task_RayDescendsAnim,
    [RAY_ANIM_CHARGES]       = Task_RayChargesAnim,
    [RAY_ANIM_CHASES_AWAY]   = Task_RayChasesAwayAnim,
    [RAY_ANIM_END]           = Task_EndAfterFadeScreen,
};

static const struct OamData sOam_Legend =
{
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .priority = 1,
};

static const struct OamData sOam_32x16 =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x16),
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
    .affineParam = 0
};

// Frames of the legendary sheets. Somnyx and Vigilion: calm, roar, roar harder.
enum
{
    DUO_CALM,
    DUO_CHARGE,
    DUO_ROAR,
};

enum
{
    CIRCADRA_COILED,
    CIRCADRA_REARED,
    CIRCADRA_DIVE,
};

static const union AnimCmd sAnim_Legend_Frame0[] =
{
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_Legend_Frame1[] =
{
    ANIMCMD_FRAME(64, 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_Legend_Frame2[] =
{
    ANIMCMD_FRAME(128, 1),
    ANIMCMD_END
};

static const union AnimCmd *const sAnims_Legend[] =
{
    sAnim_Legend_Frame0,
    sAnim_Legend_Frame1,
    sAnim_Legend_Frame2,
};

// Affine scales are 8.8 fixed point (256 = normal size); a negative x scale mirrors the sprite
enum
{
    SCALE_DUO,           // facing off
    SCALE_DUO_FLIPPED,
    SCALE_SMALL,         // backing away
    SCALE_SMALL_FLIPPED,
    SCALE_BIG,
    SCALE_LOOM,          // Circadra over the other two
    SCALE_ZOOM_IN,
    SCALE_ZOOM_OUT,
};

#define AFFINE_SCALE(name, x, y)                 \
static const union AffineAnimCmd name[] =        \
{                                                \
    AFFINEANIMCMD_FRAME(x, y, 0, 0),             \
    AFFINEANIMCMD_END                            \
}

AFFINE_SCALE(sAffineAnim_Duo, 448, 448);
AFFINE_SCALE(sAffineAnim_DuoFlipped, -448, 448);
AFFINE_SCALE(sAffineAnim_Small, 256, 256);
AFFINE_SCALE(sAffineAnim_SmallFlipped, -256, 256);
AFFINE_SCALE(sAffineAnim_Big, 512, 512);
AFFINE_SCALE(sAffineAnim_Loom, 384, 384);

static const union AffineAnimCmd sAffineAnim_ZoomIn[] =
{
    AFFINEANIMCMD_FRAME(64, 64, 0, 0),
    AFFINEANIMCMD_FRAME(16, 16, 0, 28), // 64 + 16 * 28 = 512
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd sAffineAnim_ZoomOut[] =
{
    AFFINEANIMCMD_FRAME(512, 512, 0, 0),
    AFFINEANIMCMD_FRAME(16, 16, 0, 32),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd *const sAffineAnims_Legend[] =
{
    [SCALE_DUO]           = sAffineAnim_Duo,
    [SCALE_DUO_FLIPPED]   = sAffineAnim_DuoFlipped,
    [SCALE_SMALL]         = sAffineAnim_Small,
    [SCALE_SMALL_FLIPPED] = sAffineAnim_SmallFlipped,
    [SCALE_BIG]           = sAffineAnim_Big,
    [SCALE_LOOM]          = sAffineAnim_Loom,
    [SCALE_ZOOM_IN]       = sAffineAnim_ZoomIn,
    [SCALE_ZOOM_OUT]      = sAffineAnim_ZoomOut,
};

static const struct CompressedSpriteSheet sSpriteSheet_Somnyx =
{
    gRaySceneDreamwake_Somnyx_Gfx, 0x1800, TAG_SOMNYX
};

static const struct CompressedSpriteSheet sSpriteSheet_Vigilion =
{
    gRaySceneDreamwake_Vigilion_Gfx, 0x1800, TAG_VIGILION
};

static const struct CompressedSpriteSheet sSpriteSheet_Circadra =
{
    gRaySceneDreamwake_Circadra_Gfx, 0x2000, TAG_CIRCADRA
};

static const struct SpritePalette sSpritePal_Somnyx =
{
    gRaySceneDreamwake_Somnyx_Pal, TAG_SOMNYX
};

static const struct SpritePalette sSpritePal_Vigilion =
{
    gRaySceneDreamwake_Vigilion_Pal, TAG_VIGILION
};

static const struct SpritePalette sSpritePal_Circadra =
{
    gRaySceneDreamwake_Circadra_Pal, TAG_CIRCADRA
};

#define LEGEND_TEMPLATE(tag)              \
{                                         \
    .tileTag = tag,                       \
    .paletteTag = tag,                    \
    .oam = &sOam_Legend,                  \
    .anims = sAnims_Legend,               \
    .affineAnims = sAffineAnims_Legend,   \
}

static const struct SpriteTemplate sSpriteTemplate_Somnyx = LEGEND_TEMPLATE(TAG_SOMNYX);
static const struct SpriteTemplate sSpriteTemplate_Vigilion = LEGEND_TEMPLATE(TAG_VIGILION);
static const struct SpriteTemplate sSpriteTemplate_Circadra = LEGEND_TEMPLATE(TAG_CIRCADRA);

static u8 CreateLegendSprite(const struct SpriteTemplate *template, s16 x, s16 y, u8 frame, u8 scale)
{
    u8 spriteId = CreateSprite(template, x, y, 0);

    StartSpriteAnim(&gSprites[spriteId], frame);
    StartSpriteAffineAnim(&gSprites[spriteId], scale);
    return spriteId;
}

static void LoadCircadraSprite(void)
{
    LoadCompressedSpriteSheet(&sSpriteSheet_Circadra);
    LoadSpritePalette(&sSpritePal_Circadra);
}

static const struct ScanlineEffectParams sScanlineParams_DuoFight_Clouds =
{
    .dmaDest = &REG_BG1HOFS,
    .dmaControl = SCANLINE_EFFECT_DMACNT_16BIT,
    .initState = 1
};

static const struct BgTemplate sBgTemplates_DuoFight[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 0,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 0,
        .mapBaseIndex = 29,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
};

static const struct BgTemplate sBgTemplates_TakesFlight[] =
{
    {
        .bg = 0,
        .charBaseIndex = 2,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 0,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 1,
        .mapBaseIndex = 29,
        .screenSize = 1,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    }
};

static const union AnimCmd sAnim_TakesFlight_Smoke[] =
{
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END
};

static const union AnimCmd *const sAnims_TakesFlight_Smoke[] =
{
    sAnim_TakesFlight_Smoke
};

static const union AffineAnimCmd sAffineAnim_TakesFlight_Smoke[] =
{
    AFFINEANIMCMD_FRAME(-64, -64, 0, 1),
    AFFINEANIMCMD_FRAME(32, 32, 0, 14),
    AFFINEANIMCMD_FRAME(256, 256, 0, 0),
    AFFINEANIMCMD_JUMP(0)
};

static const union AffineAnimCmd *const sAffineAnims_TakesFlight_Smoke[] =
{
    sAffineAnim_TakesFlight_Smoke
};

static const struct CompressedSpriteSheet sSpriteSheet_TakesFlight_Smoke =
{
    gRaySceneTakesFlight_Smoke_Gfx, 0x100, TAG_FLIGHT_SMOKE
};

static const struct SpritePalette sSpritePal_TakesFlight_Smoke =
{
    gRaySceneTakesFlight_Smoke_Pal, TAG_FLIGHT_SMOKE
};

static const struct SpriteTemplate sSpriteTemplate_TakesFlight_Smoke =
{
    .tileTag = TAG_FLIGHT_SMOKE,
    .paletteTag = TAG_FLIGHT_SMOKE,
    .oam = &sOam_32x16,
    .anims = sAnims_TakesFlight_Smoke,
    .affineAnims = sAffineAnims_TakesFlight_Smoke,
    .callback = SpriteCB_TakesFlight_Smoke,
};

static const s8 sTakesFlight_SmokeCoords[MAX_SMOKE][2] =
{
    {-1,  5},
    {-3, -4},
    { 5, -3},
    {-7,  2},
    {-9, -1},
    { 1, -5},
    { 3,  4},
    {-5,  3},
    { 7, -2},
    { 9,  1}
};

static const struct BgTemplate sBgTemplates_Descends[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 1,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 29,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    },
    {
        .bg = 3,
        .charBaseIndex = 1,
        .mapBaseIndex = 28,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0
    }
};

static const struct BgTemplate sBgTemplates_Charges[] =
{
    {
        .bg = 0,
        .charBaseIndex = 2,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 1,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 29,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    },
    {
        .bg = 3,
        .charBaseIndex = 3,
        .mapBaseIndex = 28,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0
    }
};

static const struct BgTemplate sBgTemplates_ChasesAway[] =
{
    {
        .bg = 0,
        .charBaseIndex = 1,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 1,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 0,
        .mapBaseIndex = 29,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    }
};

void DoRayquazaScene(u8 animId, bool8 endEarly, MainCallback exitCallback)
{
    sRayScene = AllocZeroed(sizeof(*sRayScene));
    sRayScene->animId = animId;
    sRayScene->exitCallback = exitCallback;
    sRayScene->endEarly = endEarly;
    SetMainCallback2(CB2_InitRayquazaScene);
}

static void CB2_InitRayquazaScene(void)
{
    u32 i;
    SetVBlankHBlankCallbacksToNull();
    ClearScheduledBgCopiesToVram();
    ScanlineEffect_Stop();
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].graphicsId == OBJ_EVENT_GFX_RAYQUAZA)
            gObjectEvents[i].invisible = FALSE;
    }
    FreeAllSpritePalettes();
    ResetPaletteFade();
    ResetSpriteData();
    ResetTasks();
    FillPalette(RGB_BLACK, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    CreateTask(sTasksForAnimations[sRayScene->animId], 0);
    SetMainCallback2(CB2_RayquazaScene);
}

static void CB2_RayquazaScene(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void VBlankCB_RayquazaScene(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void Task_EndAfterFadeScreen(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        ResetSpriteData();
        FreeAllSpritePalettes();
        SetMainCallback2(sRayScene->exitCallback);
        Free(sRayScene);
        DestroyTask(taskId);
    }
}

static void Task_SetNextAnim(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (sRayScene->endEarly == TRUE)
        {
            gTasks[taskId].func = Task_EndAfterFadeScreen;
        }
        else
        {
            sRayScene->animId++;
            sRayScene->unk = 0;
            gTasks[taskId].func = sTasksForAnimations[sRayScene->animId];
        }
    }
}

// The cutscene window is cropped to a narrower view, with black borders on each vertical edge
// This function is used in scenes where sprites in these borders need to be hidden
static void SetWindowsHideVertBorders(void)
{
    SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_ALL);
    SetGpuReg(REG_OFFSET_WINOUT, 0);
    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(0, DISPLAY_WIDTH));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(24, DISPLAY_HEIGHT - 24));
    gPlttBufferUnfaded[0] = 0;
    gPlttBufferFaded[0] = 0;
}

static void ResetWindowDimensions(void)
{
    SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_ALL);
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_ALL);
}


// RAY_ANIM_DUO_FIGHT / RAY_ANIM_DUO_FIGHT_PRE

#define tTimer            data[0]
#define tHelperTaskId     data[1]
#define tVigilionSpriteId data[2]
#define tSomnyxSpriteId   data[3]
#define tSurgeTimer       data[4]
#define tSurgeIsDay       data[5]

#define SURGE_FRAMES 32

static void VBlankCB_DuoFight(void)
{
    VBlankCB_RayquazaScene();
    ScanlineEffect_InitHBlankDmaTransfer();
}

static void InitDuoFightSceneBgs(void)
{
    ResetVramOamAndBgCntRegs();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates_DuoFight, ARRAY_COUNT(sBgTemplates_DuoFight));
    SetBgTilemapBuffer(0, sRayScene->tilemapBuffers[0]);
    SetBgTilemapBuffer(1, sRayScene->tilemapBuffers[1]);
    ResetAllBgsCoordinates();
    ScheduleBgCopyTilemapToVram(0);
    ScheduleBgCopyTilemapToVram(1);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(0);
    ShowBg(1);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
}

static void LoadDuoFightSceneGfx(void)
{
    ResetTempTileDataBuffers();
    DecompressAndCopyTileDataToVram(0, gRaySceneDuoFight_Clouds_Gfx, 0, 0, 0);
    while (FreeTempTileDataBuffersIfPossible())
        ;
    DecompressDataWithHeaderWram(gRaySceneDuoFight_Clouds2_Tilemap, sRayScene->tilemapBuffers[0]);
    DecompressDataWithHeaderWram(gRaySceneDuoFight_Clouds1_Tilemap, sRayScene->tilemapBuffers[1]);
    LoadPalette(gRaySceneDuoFight_Clouds_Pal, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
    LoadCompressedSpriteSheet(&sSpriteSheet_Somnyx);
    LoadCompressedSpriteSheet(&sSpriteSheet_Vigilion);
    LoadSpritePalette(&sSpritePal_Somnyx);
    LoadSpritePalette(&sSpritePal_Vigilion);
}

static void Task_DuoFightAnim(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    ScanlineEffect_Clear();
    InitDuoFightSceneBgs();
    LoadDuoFightSceneGfx();
    CpuFastFill16(0, gScanlineEffectRegBuffers, sizeof(gScanlineEffectRegBuffers));
    ScanlineEffect_SetParams(sScanlineParams_DuoFight_Clouds);
    tTimer = 0;
    tSurgeTimer = 0;
    tHelperTaskId = CreateTask(Task_DuoFight_AnimateClouds, 0);
    tVigilionSpriteId = CreateLegendSprite(&sSpriteTemplate_Vigilion, 52, 92, DUO_CALM, SCALE_DUO_FLIPPED);
    tSomnyxSpriteId = CreateLegendSprite(&sSpriteTemplate_Somnyx, 188, 92, DUO_CALM, SCALE_DUO);
    gTasks[taskId].func = Task_HandleDuoFight;
    if (sRayScene->animId != RAY_ANIM_DUO_FIGHT_PRE)
        StopMapMusic();

    BlendPalettes(PALETTES_ALL, 0x10, RGB_BLACK);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB_DuoFight);
}

static void Task_DuoFight_AnimateClouds(u8 taskId)
{
    s16 i;
    u16 *data = (u16*)gTasks[taskId].data;

    for (i = 24; i < 92; i++)
    {
        if (i <= 47)
        {
            gScanlineEffectRegBuffers[0][i] = data[0] >> 8;
            gScanlineEffectRegBuffers[1][i] = data[0] >> 8;
        }
        else if (i <= 63)
        {
            gScanlineEffectRegBuffers[0][i] = data[1] >> 8;
            gScanlineEffectRegBuffers[1][i] = data[1] >> 8;
        }
        else if (i <= 75)
        {
            gScanlineEffectRegBuffers[0][i] = data[2] >> 8;
            gScanlineEffectRegBuffers[1][i] = data[2] >> 8;
        }
        else if (i <= 83)
        {
            gScanlineEffectRegBuffers[0][i] = data[3] >> 8;
            gScanlineEffectRegBuffers[1][i] = data[3] >> 8;
        }
        else if (i <= 87)
        {
            gScanlineEffectRegBuffers[0][i] = data[4] >> 8;
            gScanlineEffectRegBuffers[1][i] = data[4] >> 8;
        }
        else
        {
            gScanlineEffectRegBuffers[0][i] = data[5] >> 8;
            gScanlineEffectRegBuffers[1][i] = data[5] >> 8;
        }
    }

    if (sRayScene->animId == RAY_ANIM_DUO_FIGHT_PRE)
    {
        data[0] += 448;
        data[1] += 384;
        data[2] += 320;
        data[3] += 256;
        data[4] += 192;
        data[5] += 128;
    }
    else
    {
        data[0] += 768;
        data[1] += 640;
        data[2] += 512;
        data[3] += 384;
        data[4] += 256;
        data[5] += 128;
    }
}

// The sky swings between twilight and blinding day. A surge (one legendary roaring)
// floods the whole sky with its colour and washes out the other one.
static void DuoFight_AnimateSky(s16 *data)
{
    u32 phase = tTimer % 128;
    u32 swing = phase % 64;
    u32 color = (phase < 64) ? CLASH_DAY_COLOR : CLASH_NIGHT_COLOR;
    u32 coeff = 4 + (swing < 32 ? swing : 63 - swing) / 4;
    u32 washout = 0;
    u32 palIndex;

    if (tSurgeTimer != 0)
    {
        tSurgeTimer--;
        color = tSurgeIsDay ? CLASH_DAY_COLOR : CLASH_NIGHT_COLOR;
        coeff = 4 + (tSurgeTimer * 12) / SURGE_FRAMES;
        washout = (tSurgeTimer * 10) / SURGE_FRAMES;
    }

    // Ease in after the fade from black
    if (coeff > (u32)tTimer / 2)
        coeff = tTimer / 2;

    BlendPalette(BG_PLTT_ID(0), 32, coeff, color);

    palIndex = IndexOfSpritePaletteTag(tSurgeIsDay ? TAG_SOMNYX : TAG_VIGILION);
    if (palIndex != 0xFF)
        BlendPalette(OBJ_PLTT_ID(palIndex), 16, washout, color);
}

static void DuoFight_Roar(s16 *data, bool32 isDay, u32 frame)
{
    tSurgeTimer = SURGE_FRAMES;
    tSurgeIsDay = isDay;
    PlaySE(isDay ? SE_M_MORNING_SUN : SE_M_MOONLIGHT);
    StartSpriteAnim(&gSprites[isDay ? tVigilionSpriteId : tSomnyxSpriteId], frame);
    StartSpriteAnim(&gSprites[isDay ? tSomnyxSpriteId : tVigilionSpriteId], DUO_CALM);
}

static void DuoFight_MoveDuo(s16 *data)
{
    struct Sprite *vigilion = &gSprites[tVigilionSpriteId];
    struct Sprite *somnyx = &gSprites[tSomnyxSpriteId];
    s32 approach = min(tTimer / 16, 12);
    s32 shake = (tSurgeTimer != 0 && (tSurgeTimer & 2)) ? 2 : 0;

    vigilion->x2 = approach + (tSurgeIsDay ? shake : 0);
    somnyx->x2 = -approach - (tSurgeIsDay ? 0 : shake);
    vigilion->y2 = (tTimer / 24) % 2;
    somnyx->y2 = ((tTimer + 24) / 24) % 2 * 2; // floats a little deeper than Vigilion bobs
}

static void Task_HandleDuoFight(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    bool32 pre = (sRayScene->animId == RAY_ANIM_DUO_FIGHT_PRE);

    if (gPaletteFade.active)
        return;

    if (pre)
    {
        switch (tTimer)
        {
        case 64:
            DuoFight_Roar(data, TRUE, DUO_CHARGE);
            break;
        case 144:
            DuoFight_Roar(data, FALSE, DUO_CHARGE);
            break;
        case 232:
            DuoFight_Roar(data, TRUE, DUO_ROAR);
            StartSpriteAnim(&gSprites[tSomnyxSpriteId], DUO_ROAR);
            PlaySE(SE_THUNDER);
            break;
        case 328:
            DuoFightEnd(taskId, 0);
            return;
        }
    }
    else
    {
        switch (tTimer)
        {
        case 32:
            DuoFight_Roar(data, TRUE, DUO_CHARGE);
            break;
        case 112:
            DuoFight_Roar(data, FALSE, DUO_CHARGE);
            break;
        case 216:
        case 280:
        case 344:
            DuoFight_Roar(data, TRUE, DUO_ROAR);
            StartSpriteAnim(&gSprites[tSomnyxSpriteId], DUO_ROAR);
            PlaySE(SE_THUNDER);
            break;
        case 248:
        case 312:
            DuoFight_Roar(data, FALSE, DUO_ROAR);
            StartSpriteAnim(&gSprites[tVigilionSpriteId], DUO_ROAR);
            break;
        case 380:
            gTasks[tHelperTaskId].func = DuoFight_PanOffScene;
            gTasks[tHelperTaskId].data[2] = tVigilionSpriteId;
            gTasks[tHelperTaskId].data[3] = tSomnyxSpriteId;
            ScanlineEffect_Stop();
            break;
        case 412:
            DuoFightEnd(taskId, 2);
            return;
        }
    }

    DuoFight_MoveDuo(data);
    DuoFight_AnimateSky(data);
    tTimer++;
}

// Only used by the full version, which pans up at the end (so scene objects move down)
// DuoFightPre just fades to black with no pan
static void DuoFight_PanOffScene(u8 taskId)
{
    u16 bgY;
    s16 *data = gTasks[taskId].data;

    if (gSprites[tVigilionSpriteId].y <= DISPLAY_HEIGHT + 64)
    {
        gSprites[tVigilionSpriteId].y += 8;
        gSprites[tSomnyxSpriteId].y += 8;
    }

    bgY = GetBgY(1);
    if (GetBgY(1) == 0 || bgY > 0x8000)
        ChangeBgY(1, 0x400, BG_COORD_SUB);
}

static void DuoFightEnd(u8 taskId, s8 palDelay)
{
    // Keep the current sky tint while fading out
    CpuCopy16(&gPlttBufferFaded[BG_PLTT_ID(0)], &gPlttBufferUnfaded[BG_PLTT_ID(0)], 2 * PLTT_SIZE_4BPP);
    BeginNormalPaletteFade(PALETTES_ALL, palDelay, 0, 0x10, RGB_BLACK);
    gTasks[taskId].func = Task_DuoFightEnd;
}

static void Task_DuoFightEnd(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    if (!gPaletteFade.active)
    {
        DestroyTask(tHelperTaskId);
        ChangeBgY(1, 0, BG_COORD_SET);
        SetVBlankCallback(NULL);
        ScanlineEffect_Stop();
        ResetSpriteData();
        FreeAllSpritePalettes();
        tTimer = 0;
        gTasks[taskId].func = Task_SetNextAnim;
    }
}

#undef tTimer
#undef tHelperTaskId
#undef tVigilionSpriteId
#undef tSomnyxSpriteId
#undef tSurgeTimer
#undef tSurgeIsDay


// RAY_ANIM_TAKES_FLIGHT

#define tState    data[0]
#define tTimer    data[1]
#define tSpriteId data[2]

static void InitTakesFlightSceneBgs(void)
{
    ResetVramOamAndBgCntRegs();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(1, sBgTemplates_TakesFlight, ARRAY_COUNT(sBgTemplates_TakesFlight));
    SetBgTilemapBuffer(0, sRayScene->tilemapBuffers[0]);
    SetBgTilemapBuffer(1, sRayScene->tilemapBuffers[1]);
    SetBgTilemapBuffer(2, sRayScene->tilemapBuffers[2]);
    ResetAllBgsCoordinates();
    ScheduleBgCopyTilemapToVram(0);
    ScheduleBgCopyTilemapToVram(1);
    ScheduleBgCopyTilemapToVram(2);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(0);
    ShowBg(1);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
}

static void LoadTakesFlightSceneGfx(void)
{
    ResetTempTileDataBuffers();
    DecompressAndCopyTileDataToVram(0, gRaySceneDuoFight_Clouds_Gfx, 0, 0, 0); // Re-uses clouds from previous scene
    DecompressAndCopyTileDataToVram(1, gRaySceneTakesFlight_Bg_Gfx, 0, 0, 0);
    while (FreeTempTileDataBuffersIfPossible())
        ;
    DecompressDataWithHeaderWram(gRaySceneDuoFight_Clouds2_Tilemap, sRayScene->tilemapBuffers[0]);
    DecompressDataWithHeaderWram(gRaySceneTakesFlight_Bg_Tilemap, sRayScene->tilemapBuffers[1]);
    LoadPalette(gRaySceneTakesFlight_Rayquaza_Pal, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP); // The bg's palette
    LoadCompressedSpriteSheet(&sSpriteSheet_TakesFlight_Smoke);
    LoadSpritePalette(&sSpritePal_TakesFlight_Smoke);
    LoadCircadraSprite();
}

static void Task_RayTakesFlightAnim(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    PlayNewMapMusic(MUS_RAYQUAZA_APPEARS);
    InitTakesFlightSceneBgs();
    LoadTakesFlightSceneGfx();
    // Only the smoke (semi-transparent objects) blends; Circadra stays solid
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT2_BG1 | BLDCNT_EFFECT_BLEND);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(8, 8));
    BlendPalettes(PALETTES_ALL, 16, 0);
    SetVBlankCallback(VBlankCB_RayquazaScene);
    CreateTask(Task_TakesFlight_CreateSmoke, 0);
    tState = 0;
    tTimer = 0;
    gTasks[taskId].func = Task_HandleRayTakesFlight;
}

// Circadra swoops in from far away, hovers, then rushes past the screen
static void Task_HandleRayTakesFlight(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    switch (tState)
    {
    case 0:
        // Delay, then fade in
        if (tTimer == 8)
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK);
            tSpriteId = CreateLegendSprite(&sSpriteTemplate_Circadra, 120, 80, CIRCADRA_REARED, SCALE_ZOOM_IN);
            tTimer = 0;
            tState++;
        }
        else
        {
            tTimer++;
        }
        break;
    case 1:
        // Fly in
        gSprites[tSpriteId].y2 = tTimer - 28;
        if (++tTimer > 28)
        {
            tTimer = 0;
            tState++;
        }
        break;
    case 2:
        // Float up and down
        tTimer++;
        gSprites[tSpriteId].y2 = Sin((tTimer * 3) & 0xFF, 5);
        if (tTimer > 300)
        {
            tState++;
            StartSpriteAffineAnim(&gSprites[tSpriteId], SCALE_ZOOM_OUT);
            BeginNormalPaletteFade(PALETTES_ALL, 6, 0, 0x10, RGB_BLACK);
        }
        break;
    case 3:
        // Fly away, fade out
        Task_RayTakesFlightEnd(taskId);
        break;
    }
}

#undef tState
#undef tTimer
#undef tSpriteId

static void Task_RayTakesFlightEnd(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        SetVBlankCallback(NULL);
        ResetSpriteData();
        FreeAllSpritePalettes();
        gTasks[taskId].func = Task_SetNextAnim;
    }
}

#define tSmokeId data[0]
#define tTimer   data[1]

#define sSmokeId data[0]
#define sTimer   data[1]

static void Task_TakesFlight_CreateSmoke(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    if ((tTimer & 3) == 0)
    {
        u8 spriteId = CreateSprite(&sSpriteTemplate_TakesFlight_Smoke,
                                   (sTakesFlight_SmokeCoords[tSmokeId][0] * 4) + 120,
                                   (sTakesFlight_SmokeCoords[tSmokeId][1] * 4) + 80,
                                   0);
        gSprites[spriteId].sSmokeId = (s8)(tSmokeId);
        gSprites[spriteId].oam.objMode = ST_OAM_OBJ_BLEND;
        gSprites[spriteId].oam.affineMode = ST_OAM_AFFINE_DOUBLE;
        gSprites[spriteId].oam.priority = 2;
        InitSpriteAffineAnim(&gSprites[spriteId]);
        if (tSmokeId == MAX_SMOKE - 1)
        {
            DestroyTask(taskId);
            return;
        }
        else
        {
            tSmokeId++;
        }
    }

    tTimer++;
}

#undef tSmokeId
#undef tTimer

static void SpriteCB_TakesFlight_Smoke(struct Sprite *sprite)
{
    if (sprite->sTimer == 0)
    {
        sprite->x2 = 0;
        sprite->y2 = 0;
    }
    else
    {
        sprite->x2 += sTakesFlight_SmokeCoords[sprite->sSmokeId][0];
        sprite->y2 += sTakesFlight_SmokeCoords[sprite->sSmokeId][1];
    }

    sprite->sTimer++;
    sprite->sTimer &= 0xF;
}

#undef sSmokeId
#undef sTimer


// RAY_ANIM_DESCENDS

static void InitDescendsSceneBgs(void)
{
    ResetVramOamAndBgCntRegs();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates_Descends, ARRAY_COUNT(sBgTemplates_Descends));
    SetBgTilemapBuffer(0, sRayScene->tilemapBuffers[0]);
    SetBgTilemapBuffer(1, sRayScene->tilemapBuffers[1]);
    SetBgTilemapBuffer(2, sRayScene->tilemapBuffers[2]);
    SetBgTilemapBuffer(3, sRayScene->tilemapBuffers[3]);
    ResetAllBgsCoordinates();
    ScheduleBgCopyTilemapToVram(0);
    ScheduleBgCopyTilemapToVram(1);
    ScheduleBgCopyTilemapToVram(2);
    ScheduleBgCopyTilemapToVram(3);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(0);
    ShowBg(1);
    ShowBg(2);
    ShowBg(3);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
}

static void LoadDescendsSceneGfx(void)
{
    ResetTempTileDataBuffers();
    DecompressAndCopyTileDataToVram(0, gRaySceneDescends_Light_Gfx, 0, 0, 0);
    DecompressAndCopyTileDataToVram(1, gRaySceneDescends_Bg_Gfx, 0, 0, 0);
    while (FreeTempTileDataBuffersIfPossible())
        ;
    DecompressDataWithHeaderWram(gRaySceneDescends_Light_Tilemap, sRayScene->tilemapBuffers[0]);
    DecompressDataWithHeaderWram(gRaySceneDescends_Bg_Tilemap, sRayScene->tilemapBuffers[3]);
    CpuFastFill16(0, sRayScene->tilemapBuffers[2], BG_SCREEN_SIZE);
    CpuFastCopy(sRayScene->tilemapBuffers[3], sRayScene->tilemapBuffers[1], BG_SCREEN_SIZE);
    CpuFastFill16(0, &sRayScene->tilemapBuffers[1][0x100], 0x340);

    LoadPalette(gRaySceneDescends_Bg_Pal, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
    gPlttBufferUnfaded[0] = RGB_WHITE;
    gPlttBufferFaded[0] = RGB_WHITE;
    LoadCircadraSprite();
}

// Draw ray of light emerging from the clouds
static void HBlankCB_RayDescends(void)
{
    u16 vcount = GetGpuReg(REG_OFFSET_VCOUNT);
    if (vcount >= 24 && vcount <= 135 && vcount - 24 <= sRayScene->revealedLightLine)
        REG_BLDALPHA = 0xD08; // This line is above where light has been revealed, draw it
    else
        REG_BLDALPHA = 0x1000; // Below where light has been revealed, hide it

    if (vcount == 0)
    {
        if (sRayScene->revealedLightLine <= 0x1FFF)
        {
            // Increase the number of pixel rows of the light that have been revealed
            // Gradually slows as it reaches the bottom
            if (sRayScene->revealedLightLine <= 39)
                sRayScene->revealedLightLine += 4;
            else if (sRayScene->revealedLightLine <= 79)
                sRayScene->revealedLightLine += 2;
            else
                sRayScene->revealedLightLine += 1;
        }

        // Pointless
        sRayScene->revealedLightTimer++;
    }
}

#define tState data[0]
#define tTimer data[1]

static void Task_RayDescendsAnim(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    InitDescendsSceneBgs();
    LoadDescendsSceneGfx();
    SetGpuRegBits(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2 | BLDCNT_TGT2_BG3 | BLDCNT_TGT2_OBJ | BLDCNT_EFFECT_BLEND);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(0, 16));
    BlendPalettes(PALETTES_ALL, 0x10, RGB_BLACK);
    SetVBlankCallback(VBlankCB_RayquazaScene);
    sRayScene->revealedLightLine = 0;
    sRayScene->revealedLightTimer = 0;
    tState = 0;
    tTimer = 0;
    data[2] = 0; // Below data assignments do nothing
    data[3] = 0;
    data[4] = 0x1000;
    gTasks[taskId].func = Task_HandleRayDescends;
}

static void Task_HandleRayDescends(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    switch (tState)
    {
    case 0:
        // Delay, then fade in
        if (tTimer == 8)
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK);
            tTimer = 0;
            tState++;
        }
        else
        {
            tTimer++;
        }
        break;
    case 1:
        if (!gPaletteFade.active)
        {
            // Delay, then start ray of light
            if (tTimer == 10)
            {
                tTimer = 0;
                tState++;
                SetHBlankCallback(HBlankCB_RayDescends);
                EnableInterrupts(INTR_FLAG_HBLANK | INTR_FLAG_VBLANK);
            }
            else
            {
                tTimer++;
            }
        }
        break;
    case 2:
        // Delay, then start Rayquaza emerging from clouds
        if (tTimer == 80)
        {
            tTimer = 0;
            tState++;
            CreateDescendsCircadraSprite();
        }
        else
        {
            tTimer++;
        }
        break;
    case 3:
        // Wait while Rayquaza descends
        if (++tTimer == 368)
        {
            tTimer = 0;
            tState++;
        }
        break;
    case 4:
        // Fade out
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
        gTasks[taskId].func = Task_RayDescendsEnd;
        break;
    }
}

static void Task_RayDescendsEnd(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        SetVBlankCallback(NULL);
        SetHBlankCallback(NULL);
        ResetSpriteData();
        FreeAllSpritePalettes();
        gTasks[taskId].func = Task_SetNextAnim;
    }
}

#define sTimer       data[2]
#define sXMovePeriod data[3]
#define sYMovePeriod data[4]

static void CreateDescendsCircadraSprite(void)
{
    u8 spriteId = CreateLegendSprite(&sSpriteTemplate_Circadra, 164, 12, CIRCADRA_DIVE, SCALE_DUO);

    gSprites[spriteId].callback = SpriteCB_Descends_Circadra;
    gSprites[spriteId].oam.priority = 3;
}

// Circadra speeds up as it emerges
static void SpriteCB_Descends_Circadra(struct Sprite *sprite)
{
    s16 *data = sprite->data;

    switch (sTimer)
    {
    case 0:
        sXMovePeriod = 12;
        sYMovePeriod = 8;
        break;
    case 256:
        sXMovePeriod = 8;
        sYMovePeriod = 6;
        break;
    case 288:
        sXMovePeriod = 6;
        sYMovePeriod = 4;
        break;
    case 320:
        sXMovePeriod = 4;
        sYMovePeriod = 2;
        break;
    }

    if (sTimer % sXMovePeriod == 0)
        sprite->x2--;
    if (sTimer % sYMovePeriod == 0)
        sprite->y2++;

    sTimer++;
}

#undef sTimer
#undef sXMovePeriod
#undef sYMovePeriod


// RAY_ANIM_CHARGES

static void InitChargesSceneBgs(void)
{
    ResetVramOamAndBgCntRegs();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates_Charges, ARRAY_COUNT(sBgTemplates_Charges));
    SetBgTilemapBuffer(0, sRayScene->tilemapBuffers[0]);
    SetBgTilemapBuffer(1, sRayScene->tilemapBuffers[1]);
    SetBgTilemapBuffer(2, sRayScene->tilemapBuffers[2]);
    SetBgTilemapBuffer(3, sRayScene->tilemapBuffers[3]);
    ResetAllBgsCoordinates();
    ScheduleBgCopyTilemapToVram(0);
    ScheduleBgCopyTilemapToVram(1);
    ScheduleBgCopyTilemapToVram(2);
    ScheduleBgCopyTilemapToVram(3);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP | DISPCNT_WIN0_ON);
    ShowBg(0);
    ShowBg(1);
    ShowBg(2);
    ShowBg(3);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
}

static void LoadChargesSceneGfx(void)
{
    ResetTempTileDataBuffers();
    DecompressAndCopyTileDataToVram(2, gRaySceneCharges_Streaks_Gfx, 0, 0, 0);
    DecompressAndCopyTileDataToVram(3, gRaySceneCharges_Bg_Gfx, 0, 0, 0);
    while (FreeTempTileDataBuffersIfPossible())
        ;
    DecompressDataWithHeaderWram(gRaySceneCharges_Orbs_Tilemap, sRayScene->tilemapBuffers[0]);
    CpuFastFill16(0, sRayScene->tilemapBuffers[1], BG_SCREEN_SIZE);
    DecompressDataWithHeaderWram(gRaySceneCharges_Streaks_Tilemap, sRayScene->tilemapBuffers[2]);
    DecompressDataWithHeaderWram(gRaySceneCharges_Bg_Tilemap, sRayScene->tilemapBuffers[3]);
    LoadPalette(gRaySceneCharges_Bg_Pal, BG_PLTT_ID(0), 4 * PLTT_SIZE_4BPP);
    LoadCircadraSprite();
}

#define tState          data[0]
#define tTimer          data[1]
#define tHelperTaskId   data[2]
#define tSoundTimer     data[3]
#define tSpriteId       data[4]

static void Task_RayChargesAnim(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    InitChargesSceneBgs();
    LoadChargesSceneGfx();
    HideBg(1); // Circadra is a sprite here, not a background
    SetWindowsHideVertBorders();
    BlendPalettes(PALETTES_ALL, 0x10, RGB_BLACK);
    SetVBlankCallback(VBlankCB_RayquazaScene);
    tState = 0;
    tTimer = 0;
    tSpriteId = CreateLegendSprite(&sSpriteTemplate_Circadra, 128, 76, CIRCADRA_DIVE, SCALE_BIG);
    tHelperTaskId = CreateTask(Task_RayCharges_ShakeCircadra, 0);
    gTasks[tHelperTaskId].data[3] = tSpriteId;
    gTasks[taskId].func = Task_HandleRayCharges;
}

static void Task_HandleRayCharges(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    RayCharges_AnimateBg();
    if ((tSoundTimer & 7) == 0 && tState <= 1 && tTimer <= 89)
        PlaySE(SE_INTRO_BLAST);

    tSoundTimer++;
    switch (tState)
    {
    case 0:
        // Delay, then fade in
        if (tTimer == 8)
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK);
            tTimer = 0;
            tState++;
        }
        else
        {
            tTimer++;
        }
        break;
    case 1:
        // Delay while Circadra shakes, then start it moving offscreen
        if (tTimer == 127)
        {
            tTimer = 0;
            tState++;
            gTasks[tHelperTaskId].func = Task_RayCharges_FlyOffscreen;
        }
        else
        {
            tTimer++;
        }
        break;
    case 2:
        // Delay for Circadra's flying animation
        if (tTimer == 24)
        {
            tTimer = 0;
            tState++;
        }
        else
        {
            tTimer++;
        }
        break;
    case 3:
        // Fade out
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
        gTasks[taskId].func = Task_RayChargesEnd;
        break;
    }
}

#undef tState
#undef tTimer
#undef tSoundTimer
#undef tSpriteId

#define tState    data[0]
#define tOffset   data[1]
#define tShakeDir data[2]
#define tSpriteId data[3]
#define tTimer    data[15]

static void Task_RayCharges_ShakeCircadra(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    if ((tTimer & 3) == 0)
    {
        gSprites[tSpriteId].x2 = Random() % 8 - 4;
        gSprites[tSpriteId].y2 = Random() % 8 - 4;
    }

    tTimer++;
}

// Circadra backs up then launches forward
static void Task_RayCharges_FlyOffscreen(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    if (tState == 0)
    {
        gSprites[tSpriteId].x2 = 0;
        gSprites[tSpriteId].y2 = 0;
        tState++;
        tOffset = 8;
        tShakeDir = -1;
    }
    else if (tState == 1)
    {
        gSprites[tSpriteId].x2 += tOffset;
        gSprites[tSpriteId].y2 -= tOffset;
        tOffset += tShakeDir;
        if (tOffset == -20)
            tState++;
    }
}

#undef tState
#undef tOffset
#undef tShakeDir
#undef tSpriteId
#undef tTimer

static void RayCharges_AnimateBg(void)
{
    // Update yellow orbs
    ChangeBgX(2, 0x400, BG_COORD_SUB);
    ChangeBgY(2, 0x400, BG_COORD_ADD);

    // Update blue streaks
    ChangeBgX(0, 0x800, BG_COORD_SUB);
    ChangeBgY(0, 0x800, BG_COORD_ADD);
}

static void Task_RayChargesEnd(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    RayCharges_AnimateBg();
    if (!gPaletteFade.active)
    {
        SetVBlankCallback(NULL);
        ResetWindowDimensions();
        ResetSpriteData();
        FreeAllSpritePalettes();
        DestroyTask(tHelperTaskId);
        gTasks[taskId].func = Task_SetNextAnim;
    }
}

#undef tHelperTaskId


// RAY_ANIM_CHASES_AWAY

static void InitChasesAwaySceneBgs(void)
{
    ResetVramOamAndBgCntRegs();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(1, sBgTemplates_ChasesAway, ARRAY_COUNT(sBgTemplates_ChasesAway));
    SetBgTilemapBuffer(0, sRayScene->tilemapBuffers[0]);
    SetBgTilemapBuffer(1, sRayScene->tilemapBuffers[1]);
    SetBgTilemapBuffer(2, sRayScene->tilemapBuffers[2]);
    ResetAllBgsCoordinates();
    ScheduleBgCopyTilemapToVram(0);
    ScheduleBgCopyTilemapToVram(1);
    ScheduleBgCopyTilemapToVram(2);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP | DISPCNT_WIN0_ON);
    ShowBg(0);
    ShowBg(1);
    ShowBg(2);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
}

static void LoadChasesAwaySceneGfx(void)
{
    ResetTempTileDataBuffers();
    DecompressAndCopyTileDataToVram(2, gRaySceneChasesAway_Ring_Gfx, 0, 0, 0);
    DecompressAndCopyTileDataToVram(0, gRaySceneChasesAway_Light_Gfx, 0, 0, 0);
    while (FreeTempTileDataBuffersIfPossible())
        ;
    DecompressDataWithHeaderWram(gRaySceneChasesAway_Bg_Tilemap, sRayScene->tilemapBuffers[1]);
    DecompressDataWithHeaderWram(gRaySceneChasesAway_Light_Tilemap, sRayScene->tilemapBuffers[0]);
    DecompressDataWithHeaderWram(gRaySceneChasesAway_Ring_Tilemap, sRayScene->tilemapBuffers[2]);
    LoadPalette(gRaySceneChasesAway_Bg_Pal, BG_PLTT_ID(0), 3 * PLTT_SIZE_4BPP);
    LoadCompressedSpriteSheet(&sSpriteSheet_Somnyx);
    LoadCompressedSpriteSheet(&sSpriteSheet_Vigilion);
    LoadSpritePalette(&sSpritePal_Somnyx);
    LoadSpritePalette(&sSpritePal_Vigilion);
    LoadCircadraSprite();
}

#define tState    data[0]
#define tTimer    data[1]
#define tBgTaskId data[2]

#define tVigilionSpriteId taskData[3]
#define tSomnyxSpriteId   taskData[4]
#define tCircadraSpriteId taskData[5]
static void Task_RayChasesAwayAnim(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    InitChasesAwaySceneBgs();
    LoadChasesAwaySceneGfx();
    SetWindowsHideVertBorders();
    ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_BG2_ON);
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_TGT2_BG1 | BLDCNT_EFFECT_BLEND);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(9, 14));
    BlendPalettes(PALETTES_ALL, 0x10, RGB_BLACK);
    SetVBlankCallback(VBlankCB_RayquazaScene);
    tState = 0;
    tTimer = 0;
    gTasks[taskId].func = Task_HandleRayChasesAway;
    tBgTaskId = CreateTask(Task_ChasesAway_AnimateBg, 0);
    gTasks[tBgTaskId].data[0] = 0;
    gTasks[tBgTaskId].data[1] = 0;
    gTasks[tBgTaskId].data[2] = 0;
    gTasks[tBgTaskId].data[3] = 1;
    gTasks[tBgTaskId].data[4] = 1;
}

static void Task_HandleRayChasesAway(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    switch (tState)
    {
    case 0:
        // Delay, then fade in
        if (tTimer == 8)
        {
            ChasesAway_CreateTrioSprites(taskId);
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK);
            tTimer = 0;
            tState++;
        }
        else
        {
            tTimer++;
        }
        break;
    case 1:
        // Wait for Circadra to enter and finish shout anim
        if (gSprites[data[5]].callback == SpriteCB_ChasesAway_CircadraFloat)
        {
            // Delay, then start Somnyx/Vigilion leaving
            if (tTimer == 64)
            {
                ChasesAway_DuoStartLeave(taskId);
                tTimer = 0;
                tState++;
            }
            else
            {
                tTimer++;
            }
        }
        break;
    case 2:
        // Wait for Somnyx/Vigilion to leave
        if (tTimer == 448)
        {
            tTimer = 0;
            tState++;
        }
        else
        {
            // The sky flashes day and night as they retreat
            tTimer++;
            if (tTimer % 144 == 0)
            {
                BlendPalettesGradually(PALETTES_BG & ~1, 0, 16, 0, (tTimer % 288 == 0) ? CLASH_NIGHT_COLOR : CLASH_DAY_COLOR, 0, 0);
                BlendPalettesGradually(PALETTES_OBJECTS, 0, 16, 0, RGB_BLACK,      0, 1);
            }
        }
        break;
    case 3:
        // Fade out
        BeginNormalPaletteFade(PALETTES_ALL, 4, 0, 0x10, RGB_BLACK);
        gTasks[taskId].func = Task_RayChasesAwayEnd;
        break;
    }
}

#undef tState
#undef tTimer

#define tTimer      data[0]
#define tBlendHi    data[1]
#define tBlendLo    data[2]
#define tBlendHiDir data[3]
#define tBlendLoDir data[4]

// Flickers the ray of light behind Rayquaza
static void Task_ChasesAway_AnimateBg(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    if ((tTimer & 0xF) == 0)
    {
        SetGpuReg(REG_OFFSET_BLDALPHA, ((tBlendHi + 14) << 8 & 0x1F00) | ((tBlendLo + 9) & 0xF));
        tBlendHi -= tBlendHiDir;
        tBlendLo += tBlendLoDir;
        if (tBlendHi == -3 || tBlendHi == 0)
            tBlendHiDir *= -1;
        if (tBlendLo == 3 || tBlendLo == 0)
            tBlendLoDir *= -1;
    }

    tTimer++;
}

#undef tTimer
#undef tBlendHi
#undef tBlendLo
#undef tBlendHiDir
#undef tBlendLoDir

#define tTimer data[1]

static void Task_RayChasesAwayEnd(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    if (!gPaletteFade.active)
    {
        StopMapMusic();
        if (tTimer == 0)
        {
            SetVBlankCallback(NULL);
            ResetWindowDimensions();
            ResetSpriteData();
            FreeAllSpritePalettes();
            DestroyTask(tBgTaskId);
        }

        if (tTimer == 32)
        {
            tTimer = 0;
            gTasks[taskId].func = Task_SetNextAnim;
        }
        else
        {
            tTimer++;
        }
    }
}

#undef tTimer
#undef tBgTaskId

static void ChasesAway_DuoStartLeave(u8 taskId)
{
    s16 *taskData = gTasks[taskId].data;

    // Both turn tail
    StartSpriteAffineAnim(&gSprites[tVigilionSpriteId], SCALE_SMALL);
    StartSpriteAnim(&gSprites[tVigilionSpriteId], DUO_CALM);
    gSprites[tVigilionSpriteId].data[0] = 0;
    gSprites[tVigilionSpriteId].callback = SpriteCB_ChasesAway_VigilionLeave;

    StartSpriteAffineAnim(&gSprites[tSomnyxSpriteId], SCALE_SMALL_FLIPPED);
    StartSpriteAnim(&gSprites[tSomnyxSpriteId], DUO_CALM);
    gSprites[tSomnyxSpriteId].data[0] = 0;
    gSprites[tSomnyxSpriteId].callback = SpriteCB_ChasesAway_SomnyxLeave;
}

static void ChasesAway_CreateTrioSprites(u8 taskId)
{
    s16 *taskData = gTasks[taskId].data;

    tVigilionSpriteId = CreateLegendSprite(&sSpriteTemplate_Vigilion, 52, 108, DUO_CHARGE, SCALE_SMALL_FLIPPED);
    tSomnyxSpriteId = CreateLegendSprite(&sSpriteTemplate_Somnyx, 188, 108, DUO_CHARGE, SCALE_SMALL);
    tCircadraSpriteId = CreateLegendSprite(&sSpriteTemplate_Circadra, 120, -72, CIRCADRA_COILED, SCALE_LOOM);
    gSprites[tCircadraSpriteId].callback = SpriteCB_ChasesAway_Circadra;
}

#define sTimer  data[4]
#define sDecel  data[5]
#define sSpeed  data[6]
#define sPushDir data[7]

static void ChasesAway_PushDuoBack(u8 taskId)
{
    s16 *taskData = gTasks[taskId].data;
    struct Sprite *vigilion = &gSprites[tVigilionSpriteId];
    struct Sprite *somnyx = &gSprites[tSomnyxSpriteId];

    vigilion->sTimer = somnyx->sTimer = 0;
    vigilion->sDecel = somnyx->sDecel = 0;
    vigilion->sSpeed = somnyx->sSpeed = 4;
    vigilion->sPushDir = -1;
    somnyx->sPushDir = 1;
    vigilion->callback = somnyx->callback = SpriteCB_ChasesAway_DuoRingPush;
}

// Pushes Somnyx/Vigilion back slightly, for when Circadra's ring comes out
static void SpriteCB_ChasesAway_DuoRingPush(struct Sprite *sprite)
{
    if ((sprite->sTimer & 7) == 0)
    {
        sprite->x += sprite->sPushDir * sprite->sSpeed;
        sprite->sDecel++;
        sprite->sSpeed -= sprite->sDecel;
        if (sprite->sDecel == 3)
        {
            sprite->sTimer = 0;
            sprite->sDecel = 0;
            sprite->sSpeed = 0;
            sprite->callback = SpriteCallbackDummy;
            return;
        }
    }

    sprite->sTimer++;
}

#undef sTimer
#undef sDecel
#undef sSpeed
#undef sPushDir

// Vigilion bounds away to the left
static void SpriteCB_ChasesAway_VigilionLeave(struct Sprite *sprite)
{
    s16 timer = sprite->data[0]++;

    if (timer % 3 == 0)
        sprite->x2--;
    sprite->y2 = -((timer / 12) % 2) * 2;
}

// Somnyx swims off to the right, sinking back into the water
static void SpriteCB_ChasesAway_SomnyxLeave(struct Sprite *sprite)
{
    s16 timer = sprite->data[0]++;

    if (timer % 4 == 0)
        sprite->x2++;
    if (timer % 12 == 0)
        sprite->y2++;
    if (timer % 64 == 0)
        PlaySE(SE_M_WHIRLPOOL);
}

#define sYOffset    data[4]
#define sYOffsetDir data[5]
#define sFloatTimer data[6]
#define sTimer      data[7]

static void SpriteCB_ChasesAway_Circadra(struct Sprite *sprite)
{
    s16 frame = sprite->sTimer;

    if (frame <= 64)
    {
        sprite->y2 += 2;
        if (frame == 64)
        {
            StartSpriteAnim(sprite, CIRCADRA_REARED);
            sprite->sYOffset = 3;
            sprite->sYOffsetDir = -1;
        }
    }
    else
    {
        SpriteCB_ChasesAway_CircadraFloat(sprite);
        switch (frame)
        {
        case 112:
            PlaySE(SE_MUGSHOT);
            StartSpriteAnim(sprite, CIRCADRA_COILED);
            break;
        case 328:
            StartSpriteAnim(sprite, CIRCADRA_DIVE);
            sprite->x2 = 1;
            PlayCry_Normal(SPECIES_CIRCADRA, 0);
            CreateTask(Task_ChasesAway_AnimateRing, 0);
            break;
        case 352:
            ChasesAway_PushDuoBack(FindTaskIdByFunc(Task_HandleRayChasesAway));
            break;
        case 376:
            sprite->x2 = 0;
            StartSpriteAnim(sprite, CIRCADRA_COILED);
            sprite->callback = SpriteCB_ChasesAway_CircadraFloat;
            return;
        }
    }

    // Shake while crying
    if (frame > 328 && (frame & 1) == 0)
        sprite->x2 *= -1;

    sprite->sTimer++;
}

static void SpriteCB_ChasesAway_CircadraFloat(struct Sprite *sprite)
{
    if (!(sprite->sFloatTimer & 7))
    {
        sprite->y2 += sprite->sYOffset;
        sprite->sYOffset += sprite->sYOffsetDir;
        if (sprite->sYOffset >= 3 || sprite->sYOffset <= -3)
            sprite->sYOffsetDir *= -1;
    }

    sprite->sFloatTimer++;
}

#undef sYOffset
#undef sYOffsetDir
#undef sFloatTimer
#undef sTimer

#define tState      data[0]
#define tScale      data[1]
#define tNumRings   data[2]
#define tScaleTimer data[3]
#define tScaleSpeed data[4]
#define tSoundTimer data[5]

static void Task_ChasesAway_AnimateRing(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    switch (tState)
    {
    case 0:
        SetBgAffine(2, 0x4000, 0x4000, 120, 64, 256, 256, 0);
        SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_BG2_ON);
        tScaleSpeed = 16;
        tState++;
        break;
    case 1:
        if (tSoundTimer == 8)
            PlaySE(SE_SLIDING_DOOR);
        if (tNumRings == 2)
        {
            tState++;
        }
        else
        {
            tScale += tScaleSpeed;
            tSoundTimer++;
            if (tScaleTimer % 3 == 0 && tScaleSpeed != 4)
                tScaleSpeed -= 2;

            tScaleTimer++;
            SetBgAffine(2, 0x4000, 0x4000, 120, 64, 256 - tScale, 256 - tScale, 0);
            if (tScale > 255)
            {
                tScale = 0;
                tScaleTimer = 0;
                tSoundTimer = 0;
                tScaleSpeed = 16;
                tNumRings++;
            }
        }
        break;
    case 2:
        ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_BG2_ON);
        DestroyTask(taskId);
        break;
    }
}
