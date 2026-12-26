// ZItem vtable slot 182 -- 0x00476CF0 -- compute the two transform blocks of this item (or of the item's owner) and hand them, with `a1` and the item's geometry reference, to 0x00441320.
//
//   uint32_t __thiscall ZItem_vf182(ZItem* this, uint32_t a1);            // RET 4; EAX = the result of 0x00441320, or 0 when a1 == 0
//
// frame (0x30 bytes, the original's `sub esp,0x30`):  P1 = frame, P2 = frame + 0xC; both are handed to game code, the callees may write the whole region (P2 + 0x24 is the end of the frame)
// if (a1 == 0) return 0;                                                       (`xor eax,eax` before the test)
// if (this->vf180() != 0) {                                                    (slot 0x2D0, plain RET, no argument: GeomRefToPtr of this->0x64 or 0; called TWICE, the second result is used)
//     o = this->vf180();  v = o->vf9();                                        (slot 0x24 of the returned object: plain RET)
//     edi = 0x005BF190(*(uint32_t*)(v + 8) /*ECX*/);                           (__thiscall, no stack arguments)
// } else edi = this;
// 0x004739E0(this /*ECX*/, P2, P1);                                            (RET 8: the original pushes P1 then P2)
// edi->vf38(P2, P1);                                                           (slot 0x98 of the vtable of edi, RET 8; the vtable is read after the 0x004739E0 call)
// r180 = this->vf180();                                                        (a third time, again plain RET; the `push 0` before it stays on the stack: it is the LAST argument of 0x00441320)
// r424 = 0x00424310([g_pSysInterface]->0x98, r180);                            (GeomPtrToRef, RET 4; the global is read here)
// return 0x00441320(edi /*ECX*/, P2, P1, a1, 0, r424, 0);                      (RET 0x18 = six arguments: the pushes made for it start with the `push 0` before the slot-180 call)
//
// EAX AUDIT: slot 180 resolves to 0x00474190 in the whole ZItem hierarchy (`mov eax,[ecx+0x64]; test; jz ret` -> EAX = 0, else the 0x00424330 result: full EAX on both paths); slot 9 of the
//   returned object (2 targets over every class, neither leaky) and 0x005BF190 (full EAX on every path) are used as pointers; 0x004739E0 / slot 38 results are ignored; 0x00441320
//   writes EAX on every path and its result is the function's: plain returns are the original's. The early exit is `xor eax,eax`.
// R2: P1 / P2 point into a 0x30-byte local like the original's frame.
// Global read: 0x006A8C64 (g_pSysInterface, pointer, once, unchecked, just before 0x00424310).
// Verified in the function lab (tests/lab/ZItem_vf182.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

uint32_t __fastcall ZItem_vf182(void* self, void* /*edx*/, uint32_t a1) {
    alignas(4) uint8_t frame[0x30];
    uint8_t* const p1 = frame;
    uint8_t* const p2 = frame + 0xC;
    if (a1 == 0u) return 0u;
    const void* edi;
    if (h2::vcall<uint32_t>(self, 180) != 0u) {
        const void* const o = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 180)));
        const void* const v = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(o, 9)));
        const uint32_t w = h2::callThis<uint32_t>(0x005BF190, h2::rdp(v, 8));
        edi = reinterpret_cast<const void*>(static_cast<uintptr_t>(w));
    } else {
        edi = self;
    }
    h2::callThis<uint32_t>(0x004739E0, self, static_cast<void*>(p2), static_cast<void*>(p1));
    h2::vcall<uint32_t>(edi, 38, static_cast<void*>(p2), static_cast<void*>(p1));
    const uint32_t r180 = h2::vcall<uint32_t>(self, 180);
    const uint32_t r424 = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), r180);
    return h2::callThis<uint32_t>(0x00441320, edi, static_cast<void*>(p2), static_cast<void*>(p1), a1, 0u, r424, 0u);
}

} // namespace h2::impl
