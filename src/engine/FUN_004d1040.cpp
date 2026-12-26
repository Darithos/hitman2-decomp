// FUN_004d1040 -- 0x004D1040 -- doors.cpp: load-from-stream method: read a 12-byte value into this+0xC, a 12-byte value into this+0x30 (the stream operator>> 0x0042BEE0 / 0x0042BE20),
// read a 4-byte geometry reference (0x0042BDE0, out pointer = a local dword), resolve it through the engine object ([g_pSysInterface+0x98], 0x00424320 = GeomRefToBasePtr) and store the
// result at this+4.
//
//   uint32_t __thiscall FUN_004d1040(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the 0x00424320 result (it is also stored at this+4; `mov al,1` keeps bits 8..31)
//
//   stream >> (this+0xC) [0x0042BEE0, RET 4] ; stream >> (this+0x30) [0x0042BE20, RET 4] ; stream >> &ref [0x0042BDE0, RET 4; the local is the argument slot, 4 bytes] ;
//   this[4] = [[g_pSysInterface]+0x98].GeomRefToBasePtr(ref) [0x00424320: `mov ecx,[ecx+4]; jmp 0x00428400`, RET 4, full EAX on every path (xor eax,eax / mov eax / add eax,esi)]
//
// The stream operators return `this` (the stream) in EAX on their only path (0x0042BEE0 / BE20 / BDE0 read: `mov eax,esi ; pop esi ; ret 4`); their results are ignored here.
// Verified in the function lab (tests/lab/FUN_004d1040.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d1040(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0042BEE0, stream, reinterpret_cast<uint8_t*>(self) + 0x0C);
    h2::callThis<uint32_t>(0x0042BE20, stream, reinterpret_cast<uint8_t*>(self) + 0x30);
    uint32_t ref;
    h2::callThis<uint32_t>(0x0042BDE0, stream, &ref);
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424320, engine, ref);
    h2::wr<uint32_t>(self, 4, r);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
