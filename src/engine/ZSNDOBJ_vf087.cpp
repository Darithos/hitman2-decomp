// ZSNDOBJ vtable slot 87 -- 0x00454E70 -- message handler: forward the message, then react to three message ids (one fixed, two held in globals).
//
//   uint32_t __thiscall ZSNDOBJ_vf087(ZSNDOBJ* this, uint32_t msg, uint32_t param);     // RET 8; EAX is ALWAYS 0 (xor eax,eax before every RET)
//
// 0x0043E7D0(msg, param);                                    // __stdcall, RET 8 (the ZGEOM base handler); result ignored
// id = (uint16_t)msg;                                        // only the low word of the argument is compared (cmp di,...)
// if (id == 0x802)            { if (this) this.vf127(1); }                       // vtable +0x1FC, 1 stack arg; a null `this` is tolerated here only
// else if (id == [0x006AB546]) this.vf10(1);                                     // vtable +0x28
// else if (id == [0x006AB544]) this.vf10(0);
// return 0;
// Globals read (WORDS): 0x006AB544 and 0x006AB546, declared in the lab test as one 4-byte fixture.
// Verified in the function lab (tests/lab/ZSNDOBJ_vf087.cpp). Not hooked into the game.
// 2026-11-18: 0x0043E7D0 is __thiscall. The original leaves ECX = this for it (never written before the call) and the callee uses it (0x0043E7D0 hands ECX on to 0x0043E820, which reads [ecx+0x10];
// 0x004704A0 hands it on to 0x0047C440). Read before as __stdcall without a receiver, with a mock that never looked at ECX (tools/audit_this_calls.py). Comments below that say
// `__stdcall` / `no ECX` for this callee are the old reading.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSNDOBJ_vf087(void* self, void* /*edx*/, uint32_t msg, uint32_t param) {
    h2::callThis<uint32_t>(0x0043E7D0, self, msg, param);
    const uint16_t id = static_cast<uint16_t>(msg);
    if (id == 0x802) {
        if (self) h2::vcall<void>(self, 127, 1u);
    } else if (id == h2::g<uint16_t>(0x006AB546)) {
        h2::vcall<void>(self, 10, 1u);
    } else if (id == h2::g<uint16_t>(0x006AB544)) {
        h2::vcall<void>(self, 10, 0u);
    }
    return 0;
}

} // namespace h2::impl
