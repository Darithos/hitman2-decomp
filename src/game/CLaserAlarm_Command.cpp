// CLaserAlarm::Command -- 0x004FCC50 -- vtable slot of CLaserAlarm (0x00655B9C): when the command id equals the alarm's id, destroy the linked box object with its vf127(1).
//
//   uint32_t __thiscall CLaserAlarm_Command(void* this, uint32_t a1 /*command id, low WORD compared*/, void* a2 /*unused*/);   // RET 8; EAX = 0 on every path (`xor eax,eax`, all of EAX)
//
//   if ((uint16_t)a1 == (uint16_t)[this+0x72]) { box = [this+0x6E]; if (box != 0) box->vf127(1); }    // `cmp ax,[ecx+0x72] ; jnz end ; test ecx ; jz end ; push 1 ; call [edx+0x1fc]`
//   return 0;
//
// Slot 127 (+0x1FC) is the scalar-deleting-destructor entry of the ZBoxPrimitive family (0x0044BC80 / 0x00455130 / 0x0046AE10: `test byte [esp+8],1 ... ret 4`): ONE stack argument, RET 4.
// Its result is dead (EAX is zeroed afterwards), so no EAX preload. a2 is never read. No direct caller (vtable slot only).
// Verified in the function lab (tests/lab/CLaserAlarm_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CLaserAlarm_Command(void* self, void* /*edx*/, uint32_t a1, uint32_t /*a2*/) {
    if (static_cast<uint16_t>(a1) == h2::rd<uint16_t>(self, 0x72)) {
        void* const box = h2::rdp(self, 0x6E);
        if (box != nullptr) h2::vcall<uint32_t>(box, 127, 1u);
    }
    return 0u;
}

} // namespace h2::impl
