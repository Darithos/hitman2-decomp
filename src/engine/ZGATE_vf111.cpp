// ZGATE vtable slot 111 -- 0x0043A7B0 -- call the base ZGEOM_vf111 (0x0043C870, which dispatches this->vf19(src)), then copy 12 dwords (48 bytes) from src+0x19 to this+0x19.
//
//   uint32_t __thiscall ZGATE_vf111(ZGATE* this, ZGATE* src);     // RET 4; EAX = the result of the 0x0043C870 call (the copy leaves EAX alone)
//
// r = callThis(0x0043C870, this, src);  forward `rep movsd` (ecx = 12) src+0x19 -> this+0x19 (explicit dword loop: an overlapping src/this smears exactly as the string op does);  return r.
// 0x0043C870 is `mov eax,[ecx]; jmp [eax+0x4c]` (slot 19 = ZGEOM_vf019 0x0043BEA0 / ZWINOBJSPRITEHOLDER_vf019 0x005AE2A0, both RET 4): checked with tools/audit_callee_eax.py, none leaves the entry EAX in the result.
// Verified in the function lab (tests/lab/ZGATE_vf111.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGATE_vf111(void* self, void* /*edx*/, void* src) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043C870, self, src);
    const uint8_t* s = static_cast<const uint8_t*>(src) + 0x19;
    uint8_t* d = static_cast<uint8_t*>(self) + 0x19;
    for (uint32_t n = 12; n != 0; --n) {                       // rep movsd, DF clear: one dword at a time, forward
        const uint32_t v = *reinterpret_cast<const volatile uint32_t*>(s);
        *reinterpret_cast<volatile uint32_t*>(d) = v;
        s += 4;
        d += 4;
    }
    return r;
}

} // namespace h2::impl
