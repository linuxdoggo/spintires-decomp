#include "game/game_helpers.h"

// ---------------------------------------------------------------------------
// /Oy range (0x10070000..0x1008cfff)
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x100742c0 _FlaggedFloat_SetMaxIfZero@4 size=39
extern "C" void __stdcall FlaggedFloat_SetMaxIfZero(game_helpers::FlaggedFloatOwner* obj) {
    game_helpers::FlaggedFloatInner* sub = obj->m_sub;
    if (sub != 0 && sub->m_flag == 0) {
        obj->m_value = 3.0000000054977558e+38f;
    }
}

// FUNCTION: Game.dll 0x10074300 _FlaggedFloat_SetOneIfNonZero@4 size=39
extern "C" void __stdcall FlaggedFloat_SetOneIfNonZero(game_helpers::FlaggedFloatOwner* obj) {
    game_helpers::FlaggedFloatInner* sub = obj->m_sub;
    if (sub != 0 && sub->m_flag != 0) {
        obj->m_value = 1.0f;
    }
}

// FUNCTION: Game.dll 0x1007c330 ?rrotate@RbNode15@game_helpers@@QAEXPAU?$RbTree@URbNode15@game_helpers@@@2@@Z size=80
void game_helpers::RbNode15::rrotate(RbTree<RbNode15>* tree) {
    RbRightRotate(this, tree);
}

// FUNCTION: Game.dll 0x1007c430 ?dec@RbIter15@game_helpers@@QAEXXZ size=106
// (Real end is 0x1007c499 retl before int3 padding at 0x1007c49a; functions.tsv stopped at 104.)
void game_helpers::RbIter15::dec() {
    RbDec(this);
}

// FUNCTION: Game.dll 0x10080ed0 ?lrotate@RbNode29@game_helpers@@QAEXPAU?$RbTree@URbNode29@game_helpers@@@2@@Z size=76
void game_helpers::RbNode29::lrotate(RbTree<RbNode29>* tree) {
    RbLeftRotate(this, tree);
}

// FUNCTION: Game.dll 0x10080f20 ?rrotate@RbNode29@game_helpers@@QAEXPAU?$RbTree@URbNode29@game_helpers@@@2@@Z size=80
void game_helpers::RbNode29::rrotate(RbTree<RbNode29>* tree) {
    RbRightRotate(this, tree);
}

// FUNCTION: Game.dll 0x10081580 ?dec@RbIter29@game_helpers@@QAEXXZ size=106
// (Real end is 0x100815e9 retl before int3 padding at 0x100815ea; functions.tsv stopped at 104.)
void game_helpers::RbIter29::dec() {
    RbDec(this);
}

// FUNCTION: Game.dll 0x10082190 _Flag_SetTrue@12 size=10
extern "C" void __stdcall Flag_SetTrue(bool* outFlag, int, int) {
    *outFlag = true;
}

// FUNCTION: Game.dll 0x10085fd0 @OrbitCamera_OnMouseMove@12 size=131
extern "C" void __fastcall OrbitCamera_OnMouseMove(int y, int x, game_helpers::OrbitCameraState* cam) {
    if (!cam->m_bDragging) {
        return;
    }
    const float kSens = 0.004f;
    const float kMinPitch = -1.0471975803375244f;
    const float kMaxPitch = 1.0471975803375244f;
    cam->m_yaw += static_cast<float>(x - cam->m_lastX) * kSens;
    float pitch = cam->m_pitch + static_cast<float>(y - cam->m_lastY) * kSens;
    if (pitch > kMinPitch) {
        if (pitch > kMaxPitch) {
            pitch = kMaxPitch;
        }
    } else {
        pitch = kMinPitch;
    }
    cam->m_pitch = pitch;
    cam->m_lastX = x;
    cam->m_lastY = y;
}

// FUNCTION: Game.dll 0x1008dce0 ?dec@RbIter2D@game_helpers@@QAEXXZ size=106
// (Real end is 0x1008dd49 retl before int3 padding at 0x1008dd4a; functions.tsv stopped at 104.)
void game_helpers::RbIter2D::dec() {
    RbDec(this);
}

// ---------------------------------------------------------------------------
// /Oy- range (0x1008d000..0x1009ffff)
// ---------------------------------------------------------------------------
#pragma optimize("y", off)

// FUNCTION: Game.dll 0x1008b380 _PriorityKey_Greater size=27
extern "C" bool __cdecl PriorityKey_Greater(const game_helpers::PriorityKeyItem* a, const game_helpers::PriorityKeyItem* b) {
    return a->m_key > b->m_key;
}

// FUNCTION: Game.dll 0x1008d660 ?lrotate@RbNode2D@game_helpers@@QAEXPAU?$RbTree@URbNode2D@game_helpers@@@2@@Z size=81
void game_helpers::RbNode2D::lrotate(RbTree<RbNode2D>* tree) {
    RbLeftRotate(this, tree);
}

// FUNCTION: Game.dll 0x1008d6e0 ?rrotate@RbNode2D@game_helpers@@QAEXPAU?$RbTree@URbNode2D@game_helpers@@@2@@Z size=85
void game_helpers::RbNode2D::rrotate(RbTree<RbNode2D>* tree) {
    RbRightRotate(this, tree);
}

// FUNCTION: Game.dll 0x1008d740 ?lrotate@RbNode35@game_helpers@@QAEXPAU?$RbTree@URbNode35@game_helpers@@@2@@Z size=81
void game_helpers::RbNode35::lrotate(RbTree<RbNode35>* tree) {
    RbLeftRotate(this, tree);
}

// FUNCTION: Game.dll 0x1008d7a0 ?rrotate@RbNode35@game_helpers@@QAEXPAU?$RbTree@URbNode35@game_helpers@@@2@@Z size=85
void game_helpers::RbNode35::rrotate(RbTree<RbNode35>* tree) {
    RbRightRotate(this, tree);
}

// FUNCTION: Game.dll 0x1009ce00 ?isInsideFrustum@HelperVec3@game_helpers@@QBE_NPBUHelperPlane@2@@Z size=97
bool game_helpers::HelperVec3::isInsideFrustum(const HelperPlane* planes) const {
    for (u32 i = 0; i < 6; ++i) {
        if (planes[i].a * x + planes[i].b * y + planes[i].c * z + planes[i].d > 0.0f) {
            return false;
        }
    }
    return true;
}

#pragma optimize("y", on)

// FUNCTION: Game.dll 0x1009bfe0 ??1HkBaseVtableReset@game_helpers@@UAE@XZ size=7
// RELOC: 0x02 DIR32 ??_7HkBaseVtableReset@game_helpers@@6B@
game_helpers::HkBaseVtableReset::~HkBaseVtableReset() {
}

// FUNCTION: Game.dll 0x1009dc70 ??1RefObjVtableReset@game_helpers@@UAE@XZ size=7
// RELOC: 0x02 DIR32 ??_7RefObjVtableReset@game_helpers@@6B@
game_helpers::RefObjVtableReset::~RefObjVtableReset() {
}
