#include "unk_020755E8.h"

#include "msgdata/msg/msg_0197.h"

#include "bg_window.h"
#include "gf_3d_vramman.h"
#include "msgdata.h"
#include "text.h"
#include "touchscreen.h"
#include "unk_02005D10.h"
#include "yes_no_prompt.h"

typedef struct UnkStruct_02075A7C {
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
    u8 filler_38[4];
    void *unk_3C;
    u8 filler_40[4];
    PokepicAnimManager *unk_44;
    Pokedex *unk_48;
    Bag *unk_4C;
    GameStats *unk_50;
    u8 filler_54[8];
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
} UnkStruct_02075A7C;

ManagedSprite *sub_020755E8(SpriteSystem *spriteSystem, SpriteManager *spriteManager, s16 x, s16 y, u8 animation);
void sub_02075630(UnkStruct_02075A7C *a0);
void sub_02075770(UnkStruct_02075A7C *a0);
void sub_020757AC(UnkStruct_02075A7C *a0);
void sub_02075804(UnkStruct_02075A7C *a0, Window *a1, MsgData *a2, int a3);
void sub_0207584C(UnkStruct_02075A7C *a0, BOOL a1);
BOOL sub_020758D0(UnkStruct_02075A7C *a0);
BOOL sub_020759CC(UnkStruct_02075A7C *a0);
YesNoResponse sub_02075A04(UnkStruct_02075A7C *a0);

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

void sub_02075630(UnkStruct_02075A7C *a0) {
    a0->unk_AC = SpriteSystem_Alloc(a0->unk_5C);
    a0->unk_B0 = SpriteManager_New(a0->unk_AC);

    extern const OamManagerParam _020FFF14;
    OamManagerParam sp3C = _020FFF14;

    extern const OamCharTransferParam _020FFEE8;
    OamCharTransferParam sp28 = _020FFEE8;
    sp28.maxTasks = 16;

    SpriteSystem_Init(a0->unk_AC, &sp3C, &sp28, 32);
    SpriteSystem_InitSprites(a0->unk_AC, a0->unk_B0, 16);

    extern const SpriteResourceCountsListUnion _020FFEFC;
    SpriteResourceCountsListUnion sp10 = _020FFEFC;

    SpriteSystem_InitManagerWithCapacities(a0->unk_AC, a0->unk_B0, &sp10);

    SpriteSystem *r6 = a0->unk_AC;
    SpriteManager *r4 = a0->unk_B0;
    NARC *r7 = NARC_New(NARC_a_2_3_7, a0->unk_5C);
    SpriteSystem_LoadPlttResObjFromOpenNarc(r6, r4, r7, 11, FALSE, 1, NNS_G2D_VRAM_TYPE_2DSUB, 0);
    SpriteSystem_LoadCharResObjFromOpenNarc(r6, r4, r7, 12, FALSE, NNS_G2D_VRAM_TYPE_2DSUB, 0);
    SpriteSystem_LoadCellResObjFromOpenNarc(r6, r4, r7, 13, FALSE, 0);
    SpriteSystem_LoadAnimResObjFromOpenNarc(r6, r4, r7, 14, FALSE, 0);
    NARC_Delete(r7);

    a0->unk_B4 = sub_020755E8(a0->unk_AC, a0->unk_B0, 0x80, 0x48, 1);
    ManagedSprite_SetDrawFlag(a0->unk_B4, FALSE);
    a0->unk_B8 = TRUE;
}

void sub_02075770(UnkStruct_02075A7C *a0) {
    SpriteSystem *r4 = a0->unk_AC;
    SpriteManager *r6 = a0->unk_B0;

    GF_ASSERT(a0->unk_B4 != NULL);

    Sprite_DeleteAndFreeResources(a0->unk_B4);
    SpriteSystem_FreeResourcesAndManager(r4, r6);
    SpriteSystem_Free(r4);
    a0->unk_B8 = FALSE;
}

#ifndef __MWERKS__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wsometimes-uninitialized"
#endif // __MWERKS__
void sub_020757AC(UnkStruct_02075A7C *a0) {
    GF_ASSERT(a0->unk_B8);
    GF_ASSERT(a0->unk_B4 != NULL);

    int r4;
    switch (a0->unk_8B) {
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

    ManagedSprite_SetPositionXY(a0->unk_B4, _020FFEC4[r4][0], _020FFEC4[r4][1]);
}
#ifndef __MWERKS__
#pragma clang diagnostic pop
#endif // __MWERKS__

void sub_02075804(UnkStruct_02075A7C *a0, Window *a1, MsgData *a2, int a3) {
    String *r4 = ReadMsgData_ExpandPlaceholders(a0->unk_0C, a0->unk_08, a3, a0->unk_5C);
    FillWindowPixelBuffer(a1, 0);
    AddTextPrinterParameterizedWithColor(a1, FONT_UNK_4, r4, 0, 0, TEXT_SPEED_INSTANT, MAKE_TEXT_COLOR(1, 2, 0), NULL);
    CopyWindowToVram(a1);
    String_Delete(r4);
}

void sub_0207584C(UnkStruct_02075A7C *a0, BOOL a1) {
    int r6 = msg_0197_01181; // Forget a move!
    int r4 = msg_0197_01182; // Keep old moves!

    GF_ASSERT(a0->unk_B8);
    if (!a1) {
        BufferMoveName(a0->unk_0C, 0, a0->unk_6C);
        r6 = msg_0197_01186; // Give up on %s!
        r4 = msg_0197_01187; // Don't give up on %s!
    }
    sub_02075804(a0, &a0->unk_8C[0], a0->unk_08, r6);
    sub_02075804(a0, &a0->unk_8C[1], a0->unk_08, r4);
    a0->unk_8A = 0;
    a0->unk_8B = 1;
    sub_020757AC(a0);
    ToggleBgLayer(GF_BG_LYR_SUB_1, GF_PLANE_TOGGLE_ON);
    ToggleBgLayer(GF_BG_LYR_SUB_2, GF_PLANE_TOGGLE_ON);
    ManagedSprite_SetDrawFlag(a0->unk_B4, TRUE);
}

BOOL sub_020758D0(UnkStruct_02075A7C *a0) {
    BOOL r4 = FALSE;
    int r6 = TouchscreenHitbox_FindRectAtTouchNew(_020FFECC);

    GF_ASSERT(a0->unk_B8);

    if (r6 != TOUCH_MENU_NO_INPUT) {
        PlaySE(SEQ_SE_DP_SELECT);
        switch (r6) {
        case 0:
            a0->unk_8B = YESNORESPONSE_YES;
            r4 = TRUE;
            break;
        case 1:
            a0->unk_8B = YESNORESPONSE_NO;
            r4 = TRUE;
            break;
        default:
            GF_ASSERT(FALSE);
            break;
        }
    } else {
        if (gSystem.newKeys & PAD_KEY_UP) {
            if (a0->unk_8B != YESNORESPONSE_YES) {
                a0->unk_8B = YESNORESPONSE_YES;
                sub_020757AC(a0);
                PlaySE(SEQ_SE_DP_SELECT);
            }
        } else if (gSystem.newKeys & PAD_KEY_DOWN) {
            if (a0->unk_8B != YESNORESPONSE_NO) {
                a0->unk_8B = YESNORESPONSE_NO;
                sub_020757AC(a0);
                PlaySE(SEQ_SE_DP_SELECT);
            }
        } else if (gSystem.newKeys & PAD_BUTTON_A) {
            if (a0->unk_8B == YESNORESPONSE_WAIT) {
                GF_ASSERT(FALSE);
                a0->unk_8B = YESNORESPONSE_NO;
            }
            r4 = TRUE;
        } else if (gSystem.newKeys & PAD_BUTTON_B) {
            a0->unk_8B = YESNORESPONSE_NO;
            r4 = TRUE;
        }
    }

    if (r4) {
        sub_020757AC(a0);
        ManagedSprite_SetAnim(a0->unk_B4, 3);
        PlaySE(SEQ_SE_DP_SELECT);
    }

    return r4;
}

BOOL sub_020759CC(UnkStruct_02075A7C *a0) {
    GF_ASSERT(a0->unk_B8);
    GF_ASSERT(ManagedSprite_GetActiveAnim(a0->unk_B4) == 3);
    return !ManagedSprite_IsAnimated(a0->unk_B4);
}

YesNoResponse sub_02075A04(UnkStruct_02075A7C *a0) {
    switch (a0->unk_8A) {
    case 0:
        if (sub_020758D0(a0)) {
            ++a0->unk_8A;
        }
        break;
    case 1:
        if (sub_020759CC(a0)) {
            GF_ASSERT(a0->unk_B8);
            GF_ASSERT(a0->unk_8B != YESNORESPONSE_WAIT);
            ToggleBgLayer(GF_BG_LYR_SUB_1, GF_PLANE_TOGGLE_OFF);
            ToggleBgLayer(GF_BG_LYR_SUB_2, GF_PLANE_TOGGLE_OFF);
            ManagedSprite_SetDrawFlag(a0->unk_B4, FALSE);
            return (YesNoResponse)a0->unk_8B;
        }
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return YESNORESPONSE_WAIT;
}
