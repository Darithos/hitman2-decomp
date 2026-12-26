// ZBloodSpray vtable slot 4 -- 0x0042CF40 -- for every entry of the spray array: look the entry's reference up in the engine object and call a virtual method on the result.
//
//   uint32_t __thiscall ZBloodSpray_vf004(ZBloodSpray* this, uint32_t flag);       // RET 4; only the LOW BYTE of the argument is tested (`mov al,[esp+4]`); EAX = the last count read from this->0x1C
//
// n = this->0x1C;                                     // EAX stays loaded; the `test al,al` flags are those of the argument byte
// for (i = 0; i < n (unsigned); ) {
//     e   = this->0x20[i];                            // array of entry pointers
//     obj = 0x00424330([0x006A8C64]->0x98 /*ECX*/, e->0x10);        // __thiscall, 1 stack arg (RET 4), result = an object pointer or 0
//     if (obj)  flag ? obj.vf158(this->0x8, e->0xC)                  // vtable +0x278, 2 stack args
//                    : obj.vf157(this->0x8, e->0xC, 0, 0);           // vtable +0x274, 4 stack args
//     n = this->0x1C; ++i;                            // the count is re-read every iteration
// }
// return n;                                           // EAX = the last re-read of this->0x1C (the original's EAX at `ret 4`; 0 when the first test fails)
// Callee-EAX: 0x00424330 (`mov ecx,[ecx+4]; jmp 0x00428470`) writes the full EAX on all paths and its result is only tested/used as ECX; the results of vf157/vf158 are ignored and overwritten by the
// count reload, so no call result reaches the return value.
// Global read: 0x006A8C64 (pointer, read once per iteration). Verified in the function lab (tests/lab/ZBloodSpray_vf004.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBloodSpray_vf004(void* self, void* /*edx*/, uint32_t flag) {
    const bool on = (flag & 0xFFu) != 0;
    uint32_t n = h2::rd<uint32_t>(self, 0x1C);
    if (n == 0) return n;
    uint32_t i = 0;
    do {
        void* const e = h2::rdp(h2::rdp(self, 0x20), i * 4u);
        const uint32_t ref = h2::rd<uint32_t>(e, 0x10);
        void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        void* const obj = h2::callThis<void*>(0x00424330, eng, ref);
        if (obj != nullptr) {
            const uint32_t b = h2::rd<uint32_t>(e, 0xC);
            const uint32_t a = h2::rd<uint32_t>(self, 0x8);
            if (on) h2::vcall<uint32_t>(obj, 158, a, b);
            else    h2::vcall<uint32_t>(obj, 157, a, b, 0u, 0u);
        }
        n = h2::rd<uint32_t>(self, 0x1C);
        ++i;
    } while (i < n);
    return n;
}

} // namespace h2::impl
