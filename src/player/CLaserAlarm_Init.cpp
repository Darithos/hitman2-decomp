// CLaserAlarm::Init -- 0x004FCC30 -- vtable slot of CLaserAlarm (0x00655BE8): read one word from the DBREAD stream into the member at +0x72.
//
//   uint32_t __thiscall CLaserAlarm_Init(void* this, void* a1 /*ZBoxPrimitive, unused*/, void* a2 /*DBREAD&*/);   // RET 8; EAX = the result of the stream read, ALL of it
//
//   r = 0x005C1530(a2);                       // DBREAD::operator unsigned short: __thiscall on the stream (ECX = a2, `mov ecx,[esp+0xc]`), no stack argument (RET 0)
//   [this+0x72] = (uint16_t)r;  return r;     // `mov word ptr [esi+0x72],ax`; EAX is the callee's, untouched
//
// Callee-EAX (R1): 0x005C1530 ends every path with `mov ax,dx` but starts with `xor eax,eax` (tools/audit_callee_eax.py: not leaky): bits 16..31 are the callee's own, never the caller's.
// a1 is never read. No direct caller (vtable slot only).
// Verified in the function lab (tests/lab/CLaserAlarm_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CLaserAlarm_Init(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t a2) {
    const uint32_t r = h2::callThis<uint32_t>(0x005C1530, reinterpret_cast<void*>(static_cast<uintptr_t>(a2)));
    h2::wr<uint16_t>(self, 0x72, static_cast<uint16_t>(r));
    return r;
}

} // namespace h2::impl
