// ZSlider vtable slot 212 -- 0x004C37B0 -- walk the embedded sprite-holder list at +0xC8 and hand every element's resolved object the string `s` (or the part after a leading '%').
//
//   uint32_t __thiscall ZSlider_vf212(ZSlider* this, const char* s);            // RET 4; EAX = the last list-iterator result, or the caller's EAX when this+0xC8 wraps to 0
//
// L = this + 0xC8;  if (L == 0) return entryEax;               // `lea edi,[ecx+0xc8] ; test edi,edi ; jz`: only for this == 0xFFFFFF38 (no memory access, EAX untouched: the second parameter is the caller's EAX)
// uint32_t cookie[3];                                          // the original's 12-byte local (`sub esp,0xC`), the iterator state shared by the calls below
// L.vf18(cookie);                                              // slot 0x48/4, 1 arg (ZWINOBJSPRITEHOLDER_vf018: rewinds)
// e = L.vf20(cookie);                                          // slot 0x50/4: next element or 0 (005AE2D0: writes ALL of EAX, `xor`-free: 0 or [elem])
// if (cookie[0] == 0) return e;                                // `mov ecx,[esp+4] ; test ecx,ecx ; jz` (the FIRST cookie dword, not e)
// do {
//     R = 0x00424330([0x006A8C64]->0x98, e);                   // GeomRefToPtr (__thiscall, 1 arg, RET 4); the global is a pointer, read UNCHECKED, re-read in every iteration
//     if (R != 0 && (R.vf115(0x20002D) & 0xFF) != 0) {         // slot 0x1CC/4; AL tested
//         if (s[0] == '%') R.vf149(s + 1);                     // slot 0x254/4
//         else             R.vf150(&global_0x006A537C, s);     // slot 0x258/4, args pushed as (s, 0x006A537C): the address of the global string at 0x006A537C and s
//     } else
//         L.vf17(cookie);                                      // slot 0x44/4 (remove the current element)
//     e = L.vf20(cookie);
// } while (cookie[0] != 0);
// return e;                                                    // EAX = the last vf20 result (every path out of the loop leaves it in EAX; the calls in between do not matter)
//
// EAX AT THE RET: the last L.vf20 result. L is the embedded ZWINOBJSPRITEHOLDER (vtable 0x0063B530, set by ZSlider's ctor through 0x005ADE50): vf20 = 0x005AE2D0 writes all of EAX on every
// path (0, or the dword at the element), so a plain vcall is exact. `e` (the vf20 result, in EAX at the loop top) is the argument of 0x00424330. 0x00424330's result goes into ESI and is
// never returned. Global read: 0x006A8C64 (pointer, once per iteration); 0x006A537C is passed by ADDRESS only (h2::gaddr).
// Verified in the function lab (tests/lab/ZSlider_vf212.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSlider_vf212(void* self, uint32_t entryEax, const uint8_t* s) {
    const uint32_t listAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0xC8u;
    if (listAddr == 0u) return entryEax;
    void* const list = reinterpret_cast<void*>(static_cast<uintptr_t>(listAddr));
    uint32_t cookie[3];
    cookie[0] = cookie[1] = cookie[2] = 0;
    h2::vcall<uint32_t>(list, 18, &cookie[0]);
    uint32_t e = h2::vcall<uint32_t>(list, 20, &cookie[0]);
    if (cookie[0] == 0u) return e;
    do {
        const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        void* const r = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, helper, e)));
        bool handled = false;
        if (r != nullptr) {
            const uint32_t ok = h2::vcall<uint32_t>(r, 115, 0x20002Du);
            if ((ok & 0xFFu) != 0u) {
                handled = true;
                if (s[0] == 0x25u) h2::vcall<uint32_t>(r, 149, s + 1);
                else               h2::vcall<uint32_t>(r, 150, h2::gaddr(0x006A537C), s);
            }
        }
        if (!handled) h2::vcall<uint32_t>(list, 17, &cookie[0]);
        e = h2::vcall<uint32_t>(list, 20, &cookie[0]);
    } while (cookie[0] != 0u);
    return e;
}

} // namespace h2::impl
