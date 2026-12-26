// FUN_00528bb0 -- 0x00528BB0 -- Save method of the control helper classes (vtable slots 0x00659634 / 0x00659654 / 0x00659674 / 0x006596A0, data-only callers): write the geometry reference of the
// member [this+4] and the dword [this+0x14] to the save stream.
//
//   uint32_t __thiscall FUN_00528bb0(void* this, void* stream);     // RET 4; EAX = (r2 & 0xFFFFFF00) | 1, r2 = the result of the last stream call (`mov al,1` replaces only AL)
//
//   engine = [g_pSysInterface(0x006A8C64)] + 0x98;            // `mov ecx,[0x6A8C64] ; mov ecx,[ecx+0x98]`
//   ref = engine->GeomPtrToRef(this->[4]);                    // 0x00424310: __thiscall, one stack argument, RET 4 (tail jump into 0x004283E0, RET 4); result written to the stream
//   stream << ref;                                            // 0x0042BDC0 (ZSaveGame::operator<<(int)): __thiscall, one stack argument, RET 4; returns the stream in EAX (`mov eax,esi`)
//   stream << this->[0x14];                                   // second 0x0042BDC0 call; the member is re-read AFTER the first stream call
//   return (r2 & 0xFFFFFF00) | 1;
//
// Callee-EAX: 0x00424310 -> 0x004283E0 / 0x00428370 write all of EAX on every path (xor eax,eax / mov eax,ebx ...), its result is only data; 0x0042BDC0 ends `mov eax,esi`. The stream argument
// is the caller's pointer (any value; only passed on).
// Verified in the function lab (tests/lab/FUN_00528bb0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00528bb0(void* self, void* /*edx*/, void* stream) {
    const uint32_t geom = h2::rd<uint32_t>(self, 4);
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, engine, geom);
    h2::callThis<uint32_t>(0x0042BDC0, stream, ref);
    const uint32_t v = h2::rd<uint32_t>(self, 0x14);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDC0, stream, v);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
