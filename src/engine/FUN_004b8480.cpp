// FUN_004b8480 -- 0x004B8480 -- message handler of a routine class (vtable slot only: 0x0064EE94 = slot 13 of the vtable at 0x0064EE60): on message 0x401 forward two of this's fields to an
// engine object; always returns 0.
//
//   uint32_t __thiscall FUN_004b8480(void* this, uint32_t msg, uint32_t unused);          // RET 8; EAX = 0 (`xor eax,eax`, all of EAX) on every path; only the LOW WORD of `msg` is tested
//
//   if ((uint16_t)msg == 0x401) {
//       obj = [[g_pSysInterface + 0x18A0] + 0x18];                    // 0x006A8C64 is a pointer global, read unchecked; both pointer fields used unchecked
//       obj.vf46(this->[this->0x6E + 0x08], this->0x76);             // vtable +0xB8, TWO stack arguments (`push esi ; push ecx`, ECX = the first), result dead
//   }
//   return 0;
//
// Which class `obj` is is not known (vtables_raw.json has no class with a RET 8 in slot 46 of the receiver's family); the arity is taken from the two pushes and from the only vtable run in
// the image whose slots 3/14/46/47 match the same manager (0x0065C93C family: slot 46 = `xor al,al ; ret 8`, RET 8). The result is not used (EAX = 0 afterwards), so the callee-EAX
// rule does not apply. Global: 0x006A8C64 read once, only on the message path. Verified in the function lab (tests/lab/FUN_004b8480.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004b8480(void* self, void* /*edx*/, uint32_t msg, uint32_t /*unused*/) {
    if ((msg & 0xFFFFu) == 0x401u) {
        void* const obj = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
        const uint32_t a = h2::rd<uint32_t>(h2::rdp(self, 0x6E), 0x08);
        const uint32_t b = h2::rd<uint32_t>(self, 0x76);
        h2::vcall<uint32_t>(obj, 46, a, b);
    }
    return 0u;
}

} // namespace h2::impl
