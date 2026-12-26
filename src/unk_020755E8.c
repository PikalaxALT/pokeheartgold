#include "unk_020755E8.h"

ManagedSprite *sub_020755E8(SpriteSystem *spriteSystem, SpriteManager *spriteManager, s16 x, s16 y, u8 animation);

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
