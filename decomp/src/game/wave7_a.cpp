#include "game/wave7_a.h"

#include <stdarg.h>

extern "C" {
__declspec(dllimport) int __cdecl vsprintf_s(char* buffer, unsigned int sizeOfBuffer,
                                             const char* format, va_list argptr);
__declspec(dllimport) void __stdcall OutputDebugStringA(const char* lpOutputString);
}

namespace wave7_a {

// FUNCTION: Game.dll 0x10008210 ?lrotate@RbNode0F@wave7_a@@QAEXPAU?$RbTree@URbNode0F@wave7_a@@@2@@Z size=76
void RbNode0F::lrotate(RbTree<RbNode0F>* tree) {
    RbLeftRotate(this, tree);
}

// FUNCTION: Game.dll 0x100082a0 ?rrotate@RbNode0F@wave7_a@@QAEXPAU?$RbTree@URbNode0F@wave7_a@@@2@@Z size=80
void RbNode0F::rrotate(RbTree<RbNode0F>* tree) {
    RbRightRotate(this, tree);
}

// FUNCTION: Game.dll 0x100087d0 ?lrotate@RbNode11@wave7_a@@QAEXPAU?$RbTree@URbNode11@wave7_a@@@2@@Z size=76
void RbNode11::lrotate(RbTree<RbNode11>* tree) {
    RbLeftRotate(this, tree);
}

// FUNCTION: Game.dll 0x10008f70 ?lrotate@RbNode1D@wave7_a@@QAEXPAU?$RbTree@URbNode1D@wave7_a@@@2@@Z size=76
void RbNode1D::lrotate(RbTree<RbNode1D>* tree) {
    RbLeftRotate(this, tree);
}

// FUNCTION: Game.dll 0x10008fc0 ?rrotate@RbNode1D@wave7_a@@QAEXPAU?$RbTree@URbNode1D@wave7_a@@@2@@Z size=80
void RbNode1D::rrotate(RbTree<RbNode1D>* tree) {
    RbRightRotate(this, tree);
}

// FUNCTION: Game.dll 0x100094c0 ?dec@RbIter0F@wave7_a@@QAEXXZ size=106
// (Real end is 0x10009529 retl before int3 padding at 0x1000952a; functions.tsv stopped at 104.)
void RbIter0F::dec() {
    RbDec(this);
}

// FUNCTION: Game.dll 0x10009530 ?dec@RbIter1D@wave7_a@@QAEXXZ size=106
// (Real end is 0x10009599 retl before int3 padding at 0x1000959a; functions.tsv stopped at 104.)
void RbIter1D::dec() {
    RbDec(this);
}

// FUNCTION: Game.dll 0x100095a0 ?inc_iter_1D@wave7_a@@YIXHPAURbIter1D@1@@Z size=88
// (Real end is 0x100095f7 retl before int3 padding at 0x100095f8; functions.tsv stopped at 87.)
void __fastcall inc_iter_1D(int, RbIter1D* it) {
    RbInc(it);
}

// FUNCTION: Game.dll 0x10009620 ?inc_iter_0F@wave7_a@@YIXHPAURbIter0F@1@@Z size=88
// (Real end is 0x10009677 retl before int3 padding at 0x10009678; functions.tsv stopped at 87.)
void __fastcall inc_iter_0F(int, RbIter0F* it) {
    RbInc(it);
}

// FUNCTION: Game.dll 0x100150e0 ?set_two_fields@wave7_a@@YGXPAUFieldSetterTarget@1@II@Z size=21
void __stdcall set_two_fields(FieldSetterTarget* obj, u32 a, u32 b) {
    obj->m_field5C = a;
    obj->m_field60 = b;
}

// FUNCTION: Game.dll 0x10009770 ??0WaveException@wave7_a@@QAE@ABU01@@Z size=26
// RELOC: 0x0a DIR32 __imp_??0exception@std@@QAE@ABV01@@Z
// RELOC: 0x10 DIR32 ?g_vtbl_100fab04@wave7_a@@3PAXA
WaveException::WaveException(const WaveException& other) : std::exception(other) {
    m_vtbl = &g_vtbl_100fab04;
}

// FUNCTION: Game.dll 0x1000ada0 ?debug_output@wave7_a@@YAXPBDZZ size=55
// RELOC: 0x2c DIR32 __imp__OutputDebugStringA@4
void __cdecl debug_output(const char* format, ...) {
    char buffer[0xfd8];
    va_list args;
    va_start(args, format);
    vsprintf_s(buffer, 0xfd8, format, args);
    OutputDebugStringA(buffer);
}

} // namespace wave7_a
