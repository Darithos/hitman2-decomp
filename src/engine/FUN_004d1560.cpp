// FUN_004d1560 -- 0x004D1560 -- doors.cpp: save-to-stream method (counterpart of the load FUN_004d1040 family): write the tag 1, the 12-byte value at this+0xC, the 12-byte value at this+0x30,
// then the geometry reference of this+4 converted by the engine object ([g_pSysInterface+0x98], 0x00424300 = BasePtrToGeomRef), through the stream operators.
//
//   uint32_t __thiscall FUN_004d1560(void* this, void* stream);   // RET 4; EAX = (stream & 0xFFFFFF00) | 1: the last call (0x0042BDC0) returns the stream (`mov eax,esi ; ret 4`), `mov al,1` keeps bits 8..31
//
//   stream << 1 [0x0042BDC0, RET 4] ; stream << (this+0xC) [0x0042BEC0, RET 4] ; stream << (this+0x30) [0x0042BE80, RET 4] ;
//   r = [[g_pSysInterface]+0x98].BasePtrToGeomRef(this[4]) [0x00424300: `mov ecx,[ecx+4]; jmp 0x00428370`, RET 4, full EAX on its paths read] ; stream << r [0x0042BDC0]
//
// Callee-EAX: the stream operators write EAX = ECX (the stream) on their only path (asm read: push esi / ... / mov eax,esi / pop esi / ret 4), so the final EAX is derived from the stream
// pointer; the mock returns its ECX likewise.
// Verified in the function lab (tests/lab/FUN_004d1560.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d1560(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0042BDC0, stream, 1u);
    h2::callThis<uint32_t>(0x0042BEC0, stream, reinterpret_cast<uint8_t*>(self) + 0x0C);
    h2::callThis<uint32_t>(0x0042BE80, stream, reinterpret_cast<uint8_t*>(self) + 0x30);
    const uint32_t ref = h2::rd<uint32_t>(self, 4);
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424300, engine, ref);
    const uint32_t last = h2::callThis<uint32_t>(0x0042BDC0, stream, r);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
