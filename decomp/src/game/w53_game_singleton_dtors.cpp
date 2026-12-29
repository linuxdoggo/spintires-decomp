#include "game/w53_game_singleton_dtors.h"

// Game.dll Wave 53: non-deleting destructors of SINGLETON_OBJECT<T> bases.
// Each clears the class's static singleton slot after restoring the base vptr.

extern "C" {
void** __cdecl GetSlot_10007880();
void** __cdecl GetSlot_10012770();
void** __cdecl GetSlot_10013c40();
void** __cdecl GetSlot_10018550();
void** __cdecl GetSlot_1001b080();
void** __cdecl GetSlot_1001b0b0();
void** __cdecl GetSlot_10013e90();
void** __cdecl GetSlot_10022410();
void** __cdecl GetSlot_10013e10();
void** __cdecl GetSlot_1001b0a0();
void** __cdecl GetSlot_10034ac0();
void** __cdecl GetSlot_10049cc0();
void** __cdecl GetSlot_10053940();
void** __cdecl GetSlot_100538e0();
}

// FUNCTION: Game.dll 0x100119a0 ??1?$SingletonObject@$1?GetSlot_10007880@@YAPAPAXXZ@wave53@@UAE@XZ size=18
// RELOC: 0x02 DIR32 ??_7?$SingletonObject@$1?GetSlot_10007880@@YAPAPAXXZ@wave53@@6B@
// RELOC: 0x07 REL32 _GetSlot_10007880
template class wave53::SingletonObject<GetSlot_10007880>;

// FUNCTION: Game.dll 0x10012510 ??1?$SingletonObject@$1?GetSlot_10012770@@YAPAPAXXZ@wave53@@UAE@XZ size=18
// RELOC: 0x02 DIR32 ??_7?$SingletonObject@$1?GetSlot_10012770@@YAPAPAXXZ@wave53@@6B@
// RELOC: 0x07 REL32 _GetSlot_10012770
template class wave53::SingletonObject<GetSlot_10012770>;

// FUNCTION: Game.dll 0x10013b40 ??1?$SingletonObject@$1?GetSlot_10013c40@@YAPAPAXXZ@wave53@@UAE@XZ size=18
// RELOC: 0x02 DIR32 ??_7?$SingletonObject@$1?GetSlot_10013c40@@YAPAPAXXZ@wave53@@6B@
// RELOC: 0x07 REL32 _GetSlot_10013c40
template class wave53::SingletonObject<GetSlot_10013c40>;

// FUNCTION: Game.dll 0x10018420 ??1?$SingletonObject@$1?GetSlot_10018550@@YAPAPAXXZ@wave53@@UAE@XZ size=18
// RELOC: 0x02 DIR32 ??_7?$SingletonObject@$1?GetSlot_10018550@@YAPAPAXXZ@wave53@@6B@
// RELOC: 0x07 REL32 _GetSlot_10018550
template class wave53::SingletonObject<GetSlot_10018550>;

// FUNCTION: Game.dll 0x1001aff0 ??1?$SingletonObject@$1?GetSlot_1001b080@@YAPAPAXXZ@wave53@@UAE@XZ size=18
// RELOC: 0x02 DIR32 ??_7?$SingletonObject@$1?GetSlot_1001b080@@YAPAPAXXZ@wave53@@6B@
// RELOC: 0x07 REL32 _GetSlot_1001b080
template class wave53::SingletonObject<GetSlot_1001b080>;

// FUNCTION: Game.dll 0x1001d0b0 ??1?$SingletonObject@$1?GetSlot_1001b0b0@@YAPAPAXXZ@wave53@@UAE@XZ size=18
// RELOC: 0x02 DIR32 ??_7?$SingletonObject@$1?GetSlot_1001b0b0@@YAPAPAXXZ@wave53@@6B@
// RELOC: 0x07 REL32 _GetSlot_1001b0b0
template class wave53::SingletonObject<GetSlot_1001b0b0>;

// FUNCTION: Game.dll 0x10022160 ??1?$SingletonObject@$1?GetSlot_10013e90@@YAPAPAXXZ@wave53@@UAE@XZ size=18
// RELOC: 0x02 DIR32 ??_7?$SingletonObject@$1?GetSlot_10013e90@@YAPAPAXXZ@wave53@@6B@
// RELOC: 0x07 REL32 _GetSlot_10013e90
template class wave53::SingletonObject<GetSlot_10013e90>;

// FUNCTION: Game.dll 0x100259f0 ??1?$SingletonObject@$1?GetSlot_10022410@@YAPAPAXXZ@wave53@@UAE@XZ size=18
// RELOC: 0x02 DIR32 ??_7?$SingletonObject@$1?GetSlot_10022410@@YAPAPAXXZ@wave53@@6B@
// RELOC: 0x07 REL32 _GetSlot_10022410
template class wave53::SingletonObject<GetSlot_10022410>;

// FUNCTION: Game.dll 0x1002dd50 ??1?$SingletonObject@$1?GetSlot_10013e10@@YAPAPAXXZ@wave53@@UAE@XZ size=18
// RELOC: 0x02 DIR32 ??_7?$SingletonObject@$1?GetSlot_10013e10@@YAPAPAXXZ@wave53@@6B@
// RELOC: 0x07 REL32 _GetSlot_10013e10
template class wave53::SingletonObject<GetSlot_10013e10>;

// FUNCTION: Game.dll 0x10033150 ??1?$SingletonObject@$1?GetSlot_1001b0a0@@YAPAPAXXZ@wave53@@UAE@XZ size=18
// RELOC: 0x02 DIR32 ??_7?$SingletonObject@$1?GetSlot_1001b0a0@@YAPAPAXXZ@wave53@@6B@
// RELOC: 0x07 REL32 _GetSlot_1001b0a0
template class wave53::SingletonObject<GetSlot_1001b0a0>;

// FUNCTION: Game.dll 0x10034800 ??1?$SingletonObject@$1?GetSlot_10034ac0@@YAPAPAXXZ@wave53@@UAE@XZ size=18
// RELOC: 0x02 DIR32 ??_7?$SingletonObject@$1?GetSlot_10034ac0@@YAPAPAXXZ@wave53@@6B@
// RELOC: 0x07 REL32 _GetSlot_10034ac0
template class wave53::SingletonObject<GetSlot_10034ac0>;

// FUNCTION: Game.dll 0x10048e50 ??1?$SingletonObject@$1?GetSlot_10049cc0@@YAPAPAXXZ@wave53@@UAE@XZ size=18
// RELOC: 0x02 DIR32 ??_7?$SingletonObject@$1?GetSlot_10049cc0@@YAPAPAXXZ@wave53@@6B@
// RELOC: 0x07 REL32 _GetSlot_10049cc0
template class wave53::SingletonObject<GetSlot_10049cc0>;

// FUNCTION: Game.dll 0x10085750 ??1?$SingletonObject@$1?GetSlot_10053940@@YAPAPAXXZ@wave53@@UAE@XZ size=18
// RELOC: 0x02 DIR32 ??_7?$SingletonObject@$1?GetSlot_10053940@@YAPAPAXXZ@wave53@@6B@
// RELOC: 0x07 REL32 _GetSlot_10053940
template class wave53::SingletonObject<GetSlot_10053940>;

// FUNCTION: Game.dll 0x100b30d0 ??1?$SingletonObject@$1?GetSlot_100538e0@@YAPAPAXXZ@wave53@@UAE@XZ size=18
// RELOC: 0x02 DIR32 ??_7?$SingletonObject@$1?GetSlot_100538e0@@YAPAPAXXZ@wave53@@6B@
// RELOC: 0x07 REL32 _GetSlot_100538e0
template class wave53::SingletonObject<GetSlot_100538e0>;
