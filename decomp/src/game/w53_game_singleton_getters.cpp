#include "decomp_macros.h"

// Game.dll Wave 53: singleton accessor helpers that recover the enclosing
// dialog object from the SINGLETON_OBJECT base subobject at +0x28.

struct DialogBase {
    unsigned char m_pad00[0x28];
};
DECOMP_SIZE_ASSERT(DialogBase, 0x28);

struct SingletonBase {
    virtual ~SingletonBase();
};
DECOMP_SIZE_ASSERT(SingletonBase, 0x04);

struct DIALOG_ACHIEVEMENTS : DialogBase, SingletonBase {};
struct DIALOG_PLAY : DialogBase, SingletonBase {};
struct DIALOG_SETTINGS : DialogBase, SingletonBase {};
struct DIALOG_CONTROLS : DialogBase, SingletonBase {};

extern "C" {
void** __cdecl GetSlot_10007880();
void** __cdecl GetSlot_10013e10();
void** __cdecl GetSlot_1001b0a0();
void** __cdecl GetSlot_10018550();
}

// FUNCTION: Game.dll 0x10006c60 _FUN_10006c60 size=18
// RELOC: 0x01 REL32 _GetSlot_10007880
extern "C" DIALOG_ACHIEVEMENTS* __cdecl FUN_10006c60() {
    char* p = reinterpret_cast<char*>(*GetSlot_10007880());
    return p ? reinterpret_cast<DIALOG_ACHIEVEMENTS*>(p - 0x28) : 0;
}

// FUNCTION: Game.dll 0x10013df0 _FUN_10013df0 size=18
// RELOC: 0x01 REL32 _GetSlot_10013e10
extern "C" DIALOG_PLAY* __cdecl FUN_10013df0() {
    char* p = reinterpret_cast<char*>(*GetSlot_10013e10());
    return p ? reinterpret_cast<DIALOG_PLAY*>(p - 0x28) : 0;
}

// FUNCTION: Game.dll 0x1001b010 _FUN_1001b010 size=18
// RELOC: 0x01 REL32 _GetSlot_1001b0a0
extern "C" DIALOG_SETTINGS* __cdecl FUN_1001b010() {
    char* p = reinterpret_cast<char*>(*GetSlot_1001b0a0());
    return p ? reinterpret_cast<DIALOG_SETTINGS*>(p - 0x28) : 0;
}

// FUNCTION: Game.dll 0x1001b030 _FUN_1001b030 size=18
// RELOC: 0x01 REL32 _GetSlot_10018550
extern "C" DIALOG_CONTROLS* __cdecl FUN_1001b030() {
    char* p = reinterpret_cast<char*>(*GetSlot_10018550());
    return p ? reinterpret_cast<DIALOG_CONTROLS*>(p - 0x28) : 0;
}
