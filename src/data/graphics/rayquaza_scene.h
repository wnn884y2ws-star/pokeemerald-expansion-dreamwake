// Scene 1 (RAY_ANIM_DUO_FIGHT / RAY_ANIM_DUO_FIGHT_PRE)
const u32 gRaySceneDuoFight_Clouds_Gfx[]            = INCGFX_U32("graphics/rayquaza_scene/scene_1/clouds.png", ".4bpp.smol");
const u16 gRaySceneDuoFight_Clouds_Pal[]            = INCGFX_U16("graphics/rayquaza_scene/scene_1/clouds.png", ".gbapal"); // pal 1 clouds
const u32 gRaySceneDuoFight_Clouds1_Tilemap[]       = INCGFX_U32("graphics/rayquaza_scene/scene_1/clouds1.bin", ".smolTM");
const u32 gRaySceneDuoFight_Clouds2_Tilemap[]       = INCGFX_U32("graphics/rayquaza_scene/scene_1/clouds2.bin", ".smolTM");

// Somnyx, Vigilion and Circadra, used by every scene
const u32 gRaySceneDreamwake_Somnyx_Gfx[] = INCGFX_U32("graphics/rayquaza_scene/dreamwake/somnyx.png", ".4bpp.smol");
const u16 gRaySceneDreamwake_Somnyx_Pal[] = INCGFX_U16("graphics/rayquaza_scene/dreamwake/somnyx.png", ".gbapal");
const u32 gRaySceneDreamwake_Vigilion_Gfx[] = INCGFX_U32("graphics/rayquaza_scene/dreamwake/vigilion.png", ".4bpp.smol");
const u16 gRaySceneDreamwake_Vigilion_Pal[] = INCGFX_U16("graphics/rayquaza_scene/dreamwake/vigilion.png", ".gbapal");
const u32 gRaySceneDreamwake_Circadra_Gfx[] = INCGFX_U32("graphics/rayquaza_scene/dreamwake/circadra.png", ".4bpp.smol");
const u16 gRaySceneDreamwake_Circadra_Pal[] = INCGFX_U16("graphics/rayquaza_scene/dreamwake/circadra.png", ".gbapal");

// Scene 2 (RAY_ANIM_TAKES_FLIGHT)
const u32 gRaySceneTakesFlight_Smoke_Gfx[]        = INCGFX_U32("graphics/rayquaza_scene/scene_2/smoke.png", ".4bpp.smol");
const u16 gRaySceneTakesFlight_Smoke_Pal[]        = INCGFX_U16("graphics/rayquaza_scene/scene_2/smoke.png", ".gbapal");
const u16 gRaySceneTakesFlight_Rayquaza_Pal[]     = INCGFX_U16("graphics/rayquaza_scene/scene_2/rayquaza.png", ".gbapal");
const u32 gRaySceneTakesFlight_Bg_Gfx[]           = INCGFX_U32("graphics/rayquaza_scene/scene_2/bg.png", ".4bpp.smol", "-num_tiles 313 -Wnum_tiles"); // uses pal 2 of gRaySceneTakesFlight_Rayquaza_Pal
const u32 gRaySceneTakesFlight_Bg_Tilemap[]       = INCGFX_U32("graphics/rayquaza_scene/scene_2/bg.bin", ".smolTM");

// Scene 3 (RAY_ANIM_DESCENDS)
const u32 gRaySceneDescends_Bg_Gfx[]           = INCGFX_U32("graphics/rayquaza_scene/scene_3/bg.png", ".4bpp.smol");
const u32 gRaySceneDescends_Light_Gfx[]        = INCGFX_U32("graphics/rayquaza_scene/scene_3/light.png", ".4bpp.smol"); // uses pal 2 of gRaySceneDescends_Bg_Pal
const u16 gRaySceneDescends_Bg_Pal[]           = INCGFX_U16("graphics/rayquaza_scene/scene_3/bg.pal", ".gbapal");
const u32 gRaySceneDescends_Bg_Tilemap[]       = INCGFX_U32("graphics/rayquaza_scene/scene_3/bg.bin", ".smolTM");
const u32 gRaySceneDescends_Light_Tilemap[]    = INCGFX_U32("graphics/rayquaza_scene/scene_3/light.bin", ".smolTM");

// Scene 4 (RAY_ANIM_CHARGES)
const u32 gRaySceneCharges_Bg_Gfx[]           = INCGFX_U32("graphics/rayquaza_scene/scene_4/bg.png", ".4bpp.smol");
const u32 gRaySceneCharges_Bg_Tilemap[]       = INCGFX_U32("graphics/rayquaza_scene/scene_4/bg.bin", ".smolTM");
const u32 gRaySceneCharges_Streaks_Gfx[]      = INCGFX_U32("graphics/rayquaza_scene/scene_4/streaks.png", ".4bpp.smol", "-num_tiles 19 -Wnum_tiles");
const u32 gRaySceneCharges_Streaks_Tilemap[]  = INCGFX_U32("graphics/rayquaza_scene/scene_4/streaks.bin", ".smolTM");
const u32 gRaySceneCharges_Orbs_Tilemap[]     = INCGFX_U32("graphics/rayquaza_scene/scene_4/orbs.bin", ".smolTM");
const u16 gRaySceneCharges_Bg_Pal[]           = INCGFX_U16("graphics/rayquaza_scene/scene_4/bg.pal", ".gbapal");

// Scene 5 (RAY_ANIM_CHASES_AWAY)
const u32 gRaySceneChasesAway_Light_Gfx[]        = INCGFX_U32("graphics/rayquaza_scene/scene_5/light.png", ".4bpp.smol");
const u32 gRaySceneChasesAway_Ring_Gfx[]         = INCGFX_U32("graphics/rayquaza_scene/scene_5/ring.png", ".8bpp.smol");
const u32 gRaySceneChasesAway_Light_Tilemap[]    = INCGFX_U32("graphics/rayquaza_scene/scene_5/light.bin", ".smolTM");
const u32 gRaySceneChasesAway_Bg_Tilemap[]       = INCGFX_U32("graphics/rayquaza_scene/scene_5/bg.bin", ".smolTM");
const u32 gRaySceneChasesAway_Ring_Tilemap[]     = INCGFX_U32("graphics/rayquaza_scene/scene_5/ring.bin", ".smolTM");
const u16 gRaySceneChasesAway_Bg_Pal[]           = INCGFX_U16("graphics/rayquaza_scene/scene_5/bg.pal", ".gbapal");
