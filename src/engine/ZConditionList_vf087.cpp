// ZConditionList vtable slot 87 -- 0x0046CD60 -- message handler: when the message id (low 16 bits of arg 1) equals the id registered for one fixed message name, answer it by
// reading the condition list into a temporary list object and storing its first field through arg 2; any other message is forwarded to the base handler 0x0043E7D0.
//
//   uint32_t __thiscall ZConditionList_vf087(ZConditionList* this, uint32_t msgId, uint32_t* out);       // RET 8; EAX = 0 on EVERY path
//
// sys = [0x006A8C64];                                                      // g_pSysInterface (pointer global), read ONCE, first thing, unchecked
// id = callThis(0x004206E0, [sys + 0x98], &0x006869D4, 0, &0x00686994, 0x351);   // RegisterZMsg(name, 0, file, line): RET 16; the two pointers are ADDRESSES of .data strings
// if ((uint16_t)msgId == (uint16_t)id) {                                    // `cmp cx,ax`: only the low words
//     this.vf140();                                                        // vtable +0x230, __thiscall, no stack args, result dead
//     char tmp[0x18];                                                      // the original's `sub esp,0x18` frame slot: a list object, +0 vtable 0x00648118, +4/+8/+0xC = 0, byte +0x14 = 0, the rest uninit
//     callThis(0x0046D2A0, this, &tmp);                                    // RET 4: fills the object (the whole 0x18 bytes are the callee's room)
//     *out = *(uint32_t*)(tmp + 4);                                        // a2 is dereferenced only on this path
//     callThis(0x005DE610, &tmp);                                          // the list object's destructor (RET 0), result dead
// } else callThis(0x0043E7D0, this, msgId, out);                           // RET 8: (a1, a2)
// return 0;                                                                // `xor eax,eax` after both paths
//
// Callee-EAX: nothing to preserve: the function ends in `xor eax,eax`, and only AX of 0x004206E0 is compared (both its returns write AX). R2: tmp is 0x18 bytes, the original's whole
// `sub esp,0x18` region. The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZConditionList_vf087.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall ZConditionList_vf087(void* self, void* /*edx*/, uint32_t msgId, uint32_t out) {
    const void* const sys = h2::gp(0x006A8C64);
    const void* const eng = h2::rdp(sys, 0x98);
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, eng, A(h2::gaddr(0x006869D4)), 0u, A(h2::gaddr(0x00686994)), 0x351u);
    if (static_cast<uint16_t>(msgId) == static_cast<uint16_t>(id)) {
        h2::vcall<uint32_t>(self, 0x230u / 4u);
        alignas(4) uint8_t tmp[0x18];
        wr<uint32_t>(tmp, 0x4, 0u);
        wr<uint32_t>(tmp, 0x8, 0u);
        wr<uint32_t>(tmp, 0xC, 0u);
        wr<uint8_t>(tmp, 0x14, 0);
        wr<uint32_t>(tmp, 0x0, 0x00648118u);
        h2::callThis<uint32_t>(0x0046D2A0, self, A(tmp));
        const uint32_t v = rd<uint32_t>(tmp, 0x4);
        wr<uint32_t>(P(out), 0, v);
        h2::callThis<uint32_t>(0x005DE610, tmp);
    } else {
        h2::callThis<uint32_t>(0x0043E7D0, self, msgId, out);
    }
    return 0u;
}

} // namespace h2::impl
