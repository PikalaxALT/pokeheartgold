#include "unk_020755E8.h"

#include "msgdata/msg.naix"
#include "msgdata/msg/msg_0197.h"

#include "bg_window.h"
#include "evolution_particle_manager.h"
#include "gf_3d_vramman.h"
#include "msgdata.h"
#include "render_text.h"
#include "render_window.h"
#include "screen_fade.h"
#include "text.h"
#include "touchscreen.h"
#include "unk_02005D10.h"
#include "unk_020163E0.h"
#include "unk_02026E30.h"
#include "unk_02026E84.h"
#include "unk_0203A3B0.h"
#include "unk_02088288.h"
#include "yes_no_prompt.h"

struct EvolutionTaskData {
    BgConfig *unk_00;
    Window *unk_04;
    MsgData *unk_08;
    MessageFormat *unk_0C;
    String *unk_10;
    PaletteData *unk_14;
    PokepicManager *unk_18;
    Pokepic *unk_1C[2];
    Party *unk_24;
    Pokemon *unk_28;
    Options *unk_2C;
    u8 filler_30[4];
    GF3DVramMan *unk_34;
    int unk_38;
    PokemonSummaryArgs *unk_3C;
    u8 filler_40[4];
    PokepicAnimManager *unk_44;
    Pokedex *unk_48;
    Bag *unk_4C;
    GameStats *unk_50;
    u8 filler_54[4];
    UnkStruct_020163E0 *unk_58;
    enum HeapID unk_5C;
    u16 unk_60;
    u16 unk_62;
    u8 unk_64;
    u8 unk_65;
    u8 unk_66;
    u8 unk_67;
    int unk_68;
    u16 unk_6C;
    u8 unk_6E;
    u8 unk_6F;
    u8 unk_70;
    u8 unk_71;
    u8 unk_72;
    u8 unk_73;
    u8 unk_74;
    u8 unk_75;
    int unk_78;
    int unk_7C;
    u8 unk_80;
    NARC *unk_84;
    u8 unk_88;
    u8 unk_89;
    u8 unk_8A;
    u8 unk_8B;
    Window unk_8C[2];
    SpriteSystem *unk_AC;
    SpriteManager *unk_B0;
    ManagedSprite *unk_B4;
    BOOL unk_B8;
};

ManagedSprite *sub_020755E8(SpriteSystem *spriteSystem, SpriteManager *spriteManager, s16 x, s16 y, u8 animation);
void sub_02075630(EvolutionTaskData *evolutionData);
void sub_02075770(EvolutionTaskData *evolutionData);
void sub_020757AC(EvolutionTaskData *evolutionData);
void sub_02075804(EvolutionTaskData *evolutionData, Window *a1, MsgData *a2, int a3);
void sub_0207584C(EvolutionTaskData *evolutionData, BOOL a1);
BOOL sub_020758D0(EvolutionTaskData *evolutionData);
BOOL sub_020759CC(EvolutionTaskData *evolutionData);
YesNoResponse sub_02075A04(EvolutionTaskData *evolutionData);
void sub_02075D08(SysTask *sysTask, void *taskData);
void sub_02075E14(EvolutionTaskData *taskData);
void sub_02076E64(EvolutionTaskData *evolutionData, BgConfig *bgConfig);
void sub_020771E8(EvolutionTaskData *evolutionData);
void sub_020771A0(BgConfig *bgConfig);

extern const s16 _020FFEC4[2][2];
extern const TouchscreenHitbox _020FFECC[];

ManagedSprite *sub_020755E8(SpriteSystem *spriteSystem, SpriteManager *spriteManager, s16 x, s16 y, u8 animation) {
    extern const ManagedSpriteTemplate _020FFF5C;
    ManagedSpriteTemplate sp0 = _020FFF5C;

    sp0.x = x;
    sp0.y = y;
    sp0.animation = animation;

    ManagedSprite *sprite = SpriteSystem_NewSprite(spriteSystem, spriteManager, &sp0);
    ManagedSprite_SetAnimateFlag(sprite, TRUE);
    return sprite;
}

void sub_02075630(EvolutionTaskData *evolutionData) {
    evolutionData->unk_AC = SpriteSystem_Alloc(evolutionData->unk_5C);
    evolutionData->unk_B0 = SpriteManager_New(evolutionData->unk_AC);

    extern const OamManagerParam _020FFF14;
    OamManagerParam sp3C = _020FFF14;

    extern const OamCharTransferParam _020FFEE8;
    OamCharTransferParam sp28 = _020FFEE8;
    sp28.maxTasks = 16;

    SpriteSystem_Init(evolutionData->unk_AC, &sp3C, &sp28, 32);
    SpriteSystem_InitSprites(evolutionData->unk_AC, evolutionData->unk_B0, 16);

    extern const SpriteResourceCountsListUnion _020FFEFC;
    SpriteResourceCountsListUnion sp10 = _020FFEFC;

    SpriteSystem_InitManagerWithCapacities(evolutionData->unk_AC, evolutionData->unk_B0, &sp10);

    SpriteSystem *r6 = evolutionData->unk_AC;
    SpriteManager *r4 = evolutionData->unk_B0;
    NARC *r7 = NARC_New(NARC_a_2_3_7, evolutionData->unk_5C);
    SpriteSystem_LoadPlttResObjFromOpenNarc(r6, r4, r7, 11, FALSE, 1, NNS_G2D_VRAM_TYPE_2DSUB, 0);
    SpriteSystem_LoadCharResObjFromOpenNarc(r6, r4, r7, 12, FALSE, NNS_G2D_VRAM_TYPE_2DSUB, 0);
    SpriteSystem_LoadCellResObjFromOpenNarc(r6, r4, r7, 13, FALSE, 0);
    SpriteSystem_LoadAnimResObjFromOpenNarc(r6, r4, r7, 14, FALSE, 0);
    NARC_Delete(r7);

    evolutionData->unk_B4 = sub_020755E8(evolutionData->unk_AC, evolutionData->unk_B0, 0x80, 0x48, 1);
    ManagedSprite_SetDrawFlag(evolutionData->unk_B4, FALSE);
    evolutionData->unk_B8 = TRUE;
}

void sub_02075770(EvolutionTaskData *evolutionData) {
    SpriteSystem *r4 = evolutionData->unk_AC;
    SpriteManager *r6 = evolutionData->unk_B0;

    GF_ASSERT(evolutionData->unk_B4 != NULL);

    Sprite_DeleteAndFreeResources(evolutionData->unk_B4);
    SpriteSystem_FreeResourcesAndManager(r4, r6);
    SpriteSystem_Free(r4);
    evolutionData->unk_B8 = FALSE;
}

#ifndef __MWERKS__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wsometimes-uninitialized"
#endif // __MWERKS__
void sub_020757AC(EvolutionTaskData *evolutionData) {
    GF_ASSERT(evolutionData->unk_B8);
    GF_ASSERT(evolutionData->unk_B4 != NULL);

    int r4;
    switch (evolutionData->unk_8B) {
    case 1:
        r4 = 0;
        break;
    case 2:
        r4 = 1;
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    ManagedSprite_SetPositionXY(evolutionData->unk_B4, _020FFEC4[r4][0], _020FFEC4[r4][1]);
}
#ifndef __MWERKS__
#pragma clang diagnostic pop
#endif // __MWERKS__

void sub_02075804(EvolutionTaskData *evolutionData, Window *a1, MsgData *a2, int a3) {
    String *r4 = ReadMsgData_ExpandPlaceholders(evolutionData->unk_0C, evolutionData->unk_08, a3, evolutionData->unk_5C);
    FillWindowPixelBuffer(a1, 0);
    AddTextPrinterParameterizedWithColor(a1, FONT_UNK_4, r4, 0, 0, TEXT_SPEED_INSTANT, MAKE_TEXT_COLOR(1, 2, 0), NULL);
    CopyWindowToVram(a1);
    String_Delete(r4);
}

void sub_0207584C(EvolutionTaskData *evolutionData, BOOL a1) {
    int r6 = msg_0197_01181; // Forget a move!
    int r4 = msg_0197_01182; // Keep old moves!

    GF_ASSERT(evolutionData->unk_B8);
    if (!a1) {
        BufferMoveName(evolutionData->unk_0C, 0, evolutionData->unk_6C);
        r6 = msg_0197_01186; // Give up on %s!
        r4 = msg_0197_01187; // Don't give up on %s!
    }
    sub_02075804(evolutionData, &evolutionData->unk_8C[0], evolutionData->unk_08, r6);
    sub_02075804(evolutionData, &evolutionData->unk_8C[1], evolutionData->unk_08, r4);
    evolutionData->unk_8A = 0;
    evolutionData->unk_8B = 1;
    sub_020757AC(evolutionData);
    ToggleBgLayer(GF_BG_LYR_SUB_1, GF_PLANE_TOGGLE_ON);
    ToggleBgLayer(GF_BG_LYR_SUB_2, GF_PLANE_TOGGLE_ON);
    ManagedSprite_SetDrawFlag(evolutionData->unk_B4, TRUE);
}

BOOL sub_020758D0(EvolutionTaskData *evolutionData) {
    BOOL r4 = FALSE;
    int r6 = TouchscreenHitbox_FindRectAtTouchNew(_020FFECC);

    GF_ASSERT(evolutionData->unk_B8);

    if (r6 != TOUCH_MENU_NO_INPUT) {
        PlaySE(SEQ_SE_DP_SELECT);
        switch (r6) {
        case 0:
            evolutionData->unk_8B = YESNORESPONSE_YES;
            r4 = TRUE;
            break;
        case 1:
            evolutionData->unk_8B = YESNORESPONSE_NO;
            r4 = TRUE;
            break;
        default:
            GF_ASSERT(FALSE);
            break;
        }
    } else {
        if (gSystem.newKeys & PAD_KEY_UP) {
            if (evolutionData->unk_8B != YESNORESPONSE_YES) {
                evolutionData->unk_8B = YESNORESPONSE_YES;
                sub_020757AC(evolutionData);
                PlaySE(SEQ_SE_DP_SELECT);
            }
        } else if (gSystem.newKeys & PAD_KEY_DOWN) {
            if (evolutionData->unk_8B != YESNORESPONSE_NO) {
                evolutionData->unk_8B = YESNORESPONSE_NO;
                sub_020757AC(evolutionData);
                PlaySE(SEQ_SE_DP_SELECT);
            }
        } else if (gSystem.newKeys & PAD_BUTTON_A) {
            if (evolutionData->unk_8B == YESNORESPONSE_WAIT) {
                GF_ASSERT(FALSE);
                evolutionData->unk_8B = YESNORESPONSE_NO;
            }
            r4 = TRUE;
        } else if (gSystem.newKeys & PAD_BUTTON_B) {
            evolutionData->unk_8B = YESNORESPONSE_NO;
            r4 = TRUE;
        }
    }

    if (r4) {
        sub_020757AC(evolutionData);
        ManagedSprite_SetAnim(evolutionData->unk_B4, 3);
        PlaySE(SEQ_SE_DP_SELECT);
    }

    return r4;
}

BOOL sub_020759CC(EvolutionTaskData *evolutionData) {
    GF_ASSERT(evolutionData->unk_B8);
    GF_ASSERT(ManagedSprite_GetActiveAnim(evolutionData->unk_B4) == 3);
    return !ManagedSprite_IsAnimated(evolutionData->unk_B4);
}

YesNoResponse sub_02075A04(EvolutionTaskData *evolutionData) {
    switch (evolutionData->unk_8A) {
    case 0:
        if (sub_020758D0(evolutionData)) {
            ++evolutionData->unk_8A;
        }
        break;
    case 1:
        if (sub_020759CC(evolutionData)) {
            GF_ASSERT(evolutionData->unk_B8);
            GF_ASSERT(evolutionData->unk_8B != YESNORESPONSE_WAIT);
            ToggleBgLayer(GF_BG_LYR_SUB_1, GF_PLANE_TOGGLE_OFF);
            ToggleBgLayer(GF_BG_LYR_SUB_2, GF_PLANE_TOGGLE_OFF);
            ManagedSprite_SetDrawFlag(evolutionData->unk_B4, FALSE);
            return (YesNoResponse)evolutionData->unk_8B;
        }
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return YESNORESPONSE_WAIT;
}

EvolutionTaskData *sub_02075A7C(Party *party, Pokemon *mon, int species, Options *options, u32 a4, Pokedex *dex, Bag *bag, GameStats *stats, u32 evolutionCondition, u32 a9, enum HeapID heapID) {
    gSystem.screensFlipped = FALSE;
    GfGfx_SwapDisplay();
    FontID_Alloc(FONT_UNK_4, heapID);

    EvolutionTaskData *evolutionData = Heap_Alloc(heapID, sizeof(EvolutionTaskData));
    MI_CpuClearFast(evolutionData, sizeof(EvolutionTaskData));
    MI_CpuClear16(GetMainBgPlttAddr(), sub_02026E8C());
    MI_CpuClear16(GetSubBgPlttAddr(), sub_02026E9C());

    evolutionData->unk_24 = party;
    evolutionData->unk_28 = mon;
    evolutionData->unk_60 = GetMonData(mon, MON_DATA_SPECIES, NULL);
    evolutionData->unk_80 = GetMonData(mon, MON_DATA_FORM, NULL);
    evolutionData->unk_62 = species;
    evolutionData->unk_5C = heapID;
    evolutionData->unk_38 = 0;
    evolutionData->unk_84 = NARC_New(NARC_a_1_8_0, heapID);
    sub_020729A4(evolutionData->unk_84, &evolutionData->unk_88, evolutionData->unk_60, TRUE);
    sub_020729A4(evolutionData->unk_84, &evolutionData->unk_89, evolutionData->unk_62, TRUE);

    evolutionData->unk_14 = PaletteData_Init(heapID);
    PaletteData_SetAutoTransparent(evolutionData->unk_14, TRUE);
    PaletteData_AllocBuffers(evolutionData->unk_14, PLTTBUF_MAIN_BG, 0x200, heapID);
    PaletteData_AllocBuffers(evolutionData->unk_14, PLTTBUF_SUB_BG, 0x200, heapID);
    PaletteData_AllocBuffers(evolutionData->unk_14, PLTTBUF_MAIN_OBJ, 0x1C0, heapID);

    evolutionData->unk_00 = BgConfig_Alloc(heapID);
    evolutionData->unk_04 = AllocWindows(heapID, 1);
    evolutionData->unk_2C = options;

    evolutionData->unk_34 = EvolutionParticleManager_Create3DVramMan(heapID);
    EvolutionParticleManager_Disable2DEnginePlanes();
    EvolutionParticleManager_SetG2BlendAlpha();
    EvolutionParticleManager_AllocGfdSpace();

    sub_02076E64(evolutionData, evolutionData->unk_00);
    sub_02075630(evolutionData);
    AddWindowParameterized(evolutionData->unk_00, &evolutionData->unk_04[0], GF_BG_LYR_MAIN_1, 2, 19, 27, 4, 11, 0x01F);
    FillWindowPixelBuffer(&evolutionData->unk_04[0], 0xFF);
    Window_DrawMessageBoxWithScrollCursor(&evolutionData->unk_04[0], FALSE, 0x001, 10);
    AddWindowParameterized(evolutionData->unk_00, &evolutionData->unk_8C[0], GF_BG_LYR_SUB_2, 3, 8, 26, 2, 15, 0x050);
    AddWindowParameterized(evolutionData->unk_00, &evolutionData->unk_8C[1], GF_BG_LYR_SUB_2, 3, 14, 26, 2, 15, 0x084);

    evolutionData->unk_18 = PokepicManager_Create(heapID);
    evolutionData->unk_44 = sub_02016EDC(heapID, 1, 0);

    evolutionData->unk_67 = 0;
    evolutionData->unk_66 = 2;

    evolutionData->unk_08 = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, NARC_msgdata_msg, msg_0197, heapID);
    evolutionData->unk_0C = MessageFormat_New(heapID);
    evolutionData->unk_10 = String_New(0x140, heapID);

    evolutionData->unk_3C = Heap_Alloc(heapID, sizeof(PokemonSummaryArgs));
    MI_CpuClearFast(evolutionData->unk_3C, sizeof(PokemonSummaryArgs));
    evolutionData->unk_3C->unk2C = a4;
    evolutionData->unk_48 = dex;
    evolutionData->unk_4C = bag;
    evolutionData->unk_50 = stats;
    evolutionData->unk_78 = evolutionCondition;
    evolutionData->unk_7C = a9;
    sub_020771E8(evolutionData);

    PaletteData_BeginPaletteFade(evolutionData->unk_14, 0x000F, 0xFFFF, 1, 16, 0, RGB_BLACK);
    Pokepic_StartPaletteFadeAll(evolutionData->unk_18, 16, 0, 0, RGB_BLACK);

    evolutionData->unk_58 = sub_020163E0(evolutionData->unk_14, PM_LCD_TOP, 11, heapID);
    sub_0201649C(evolutionData->unk_58, 1);

    SysTask_CreateOnMainQueue(sub_02075D08, evolutionData, 0);
    TextFlags_SetCanABSpeedUpPrint(TRUE);
    TextFlags_SetCanTouchSpeedUpPrint(TRUE);
    sub_0203A880();

    return evolutionData;
}

void sub_02075D08(SysTask *sysTask, void *taskData) {
    EvolutionTaskData *evolutionData = taskData;

    sub_02075E14(evolutionData);
    if (!evolutionData->unk_38) {
        PokepicManager_DrawAll(evolutionData->unk_18);
        sub_020774E0();
        RequestSwap3DBuffers(GX_SORTMODE_MANUAL, GX_BUFFERMODE_Z);
    }
    if (evolutionData->unk_67) {
        SysTask_Destroy(sysTask);
    }
}

BOOL sub_02075D3C(EvolutionTaskData *evolutionData) {
    return evolutionData->unk_67 == TRUE;
}

void sub_02075D4C(EvolutionTaskData *evolutionData) {
    sub_0200FBF4(PM_LCD_TOP, RGB_BLACK);
    sub_0200FBF4(PM_LCD_BOTTOM, RGB_BLACK);
    Main_SetVBlankIntrCB(NULL, NULL);
    FontID_Release(FONT_UNK_4);
    sub_02075770(evolutionData);
    WindowArray_Delete(evolutionData->unk_04, 1);
    RemoveWindow(&evolutionData->unk_8C[0]);
    RemoveWindow(&evolutionData->unk_8C[1]);
    PaletteData_FreeBuffers(evolutionData->unk_14, PLTTBUF_MAIN_BG);
    PaletteData_FreeBuffers(evolutionData->unk_14, PLTTBUF_SUB_BG);
    PaletteData_FreeBuffers(evolutionData->unk_14, PLTTBUF_MAIN_OBJ);
    PaletteData_Free(evolutionData->unk_14);
    PokepicManager_Delete(evolutionData->unk_18);
    sub_02016F2C(evolutionData->unk_44);
    GF_3DVramMan_Delete(evolutionData->unk_34);
    sub_020771A0(evolutionData->unk_00);
    DestroyMsgData(evolutionData->unk_08);
    MessageFormat_Delete(evolutionData->unk_0C);
    Heap_Free(evolutionData->unk_10);
    Heap_Free(evolutionData->unk_3C);
    sub_020164C4(evolutionData->unk_58);
    Heap_Free(evolutionData->unk_00);
    NARC_Delete(evolutionData->unk_84);
    Heap_Free(evolutionData);
    TextFlags_SetCanABSpeedUpPrint(FALSE);
    TextFlags_SetCanTouchSpeedUpPrint(FALSE);
    gSystem.screensFlipped = TRUE;
    GfGfx_SwapDisplay();
}
