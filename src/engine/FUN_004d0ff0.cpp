// FUN_004d0ff0 -- 0x004D0FF0 -- doors.cpp: save-to-stream method (sibling of FUN_004d1560): write the tag 0, the 12-byte value at this+0xC, the byte at this+0x30 (zero-extended), then the
// geometry reference of this+4 converted by the engine object ([g_pSysInterface+0x98], 0x00424300 = BasePtrToGeomRef), through the stream operators.
//
//   uint32_t __thiscall FUN_004d0ff0(void* this, void* stream);   // RET 4; EAX = (stream & 0xFFFFFF00) | 1: the last call (0x0042BDC0) returns the stream (`mov eax,esi ; ret 4`), `mov al,1` keeps bits 8..31
//
//   stream << 0 [0x0042BDC0, RET 4] ; stream << (this+0xC) [0x0042BEC0, RET 4] ; stream << (uint32)(uint8)this[0x30] [0x0042BE00, RET 4] ;
//   r = [[g_pSysInterface]+0x98].BasePtrToGeomRef(this[4]) [0x00424300, RET 4] ; stream << r [0x0042BDC0]
//
// Callee-EAX: the stream operators write EAX = ECX (the stream) on their only path (asm read: ... mov eax,esi / pop esi / ret 4); the mock returns its ECX likewise.
// Verified in the function lab (tests/lab/FUN_004d0ff0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d0ff0(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0042BDC0, stream, 0u);
    h2::callThis<uint32_t>(0x0042BEC0, stream, reinterpret_cast<uint8_t*>(self) + 0x0C);
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x30)));
    const uint32_t ref = h2::rd<uint32_t>(self, 4);
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424300, engine, ref);
    const uint32_t last = h2::callThis<uint32_t>(0x0042BDC0, stream, r);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
