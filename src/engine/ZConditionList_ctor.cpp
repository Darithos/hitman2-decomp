// ZConditionList_ctor -- 0x0046B220 -- constructor: run the base constructor (0x00444DA0), allocate a 12-byte header (and, when that worked, its 0x190-byte buffer), install the vtable
// and clear the condition-list fields.
//
//   ZConditionList* __thiscall ZConditionList_ctor(ZConditionList* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 12; EAX = this
//
// callThis(0x00444DA0, this, a1, a2, a3);                                    // base constructor (RET 12), result dead
// hdr = cdecl 0x004DFA10(0xC);                                               // the allocator: __cdecl, one stack argument (add esp,4)
// if (hdr) { hdr[+4] = 0x64;  hdr[+8] = 0;  hdr[+0] = cdecl 0x004DFA10(0x190); }     // the two field stores come BEFORE the second allocation, the buffer pointer after it
// else hdr = 0;
// this[0x24] = hdr;  this[0x28] = hdr;  [0x3A]=0  [0x52]=0  [0x42]=0  [0]=vtable 0x00647E50  [0x46]=0  [0x4A]=0  [0x4E]=0  [0x5A]=0  [0x5E]=0  [0x2C]=0  [0x30]=0  [0x34]=0  byte[0x38]=0  [0x62]=-1
// return this;                                                               // `mov eax,esi` before the epilogue: every path writes EAX = this
//
// Callee-EAX: the allocator's results are stored as is (0x004DFA10 loads/writes EAX itself on both of its paths: `mov eax,[ecx]; call [eax+4]` / `and eax,0x1FFFFFFF; jmp malloc`, the
// same finding as in ZCameraOverlay_vf082); the base constructor's result is dead. The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZConditionList_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZConditionList_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00444DA0, self, a1, a2, a3);
    uint32_t hdr = h2::callCdecl<uint32_t>(0x004DFA10, 0xCu);
    if (hdr != 0u) {
        void* const h = reinterpret_cast<void*>(static_cast<uintptr_t>(hdr));
        wr<uint32_t>(h, 0x4, 0x64u);
        wr<uint32_t>(h, 0x8, 0u);
        const uint32_t buf = h2::callCdecl<uint32_t>(0x004DFA10, 0x190u);
        wr<uint32_t>(h, 0x0, buf);
    } else {
        hdr = 0u;
    }
    wr<uint32_t>(self, 0x24, hdr);
    wr<uint32_t>(self, 0x28, hdr);
    wr<uint32_t>(self, 0x3A, 0u);
    wr<uint32_t>(self, 0x52, 0u);
    wr<uint32_t>(self, 0x42, 0u);
    wr<uint32_t>(self, 0x00, 0x00647E50u);
    wr<uint32_t>(self, 0x46, 0u);
    wr<uint32_t>(self, 0x4A, 0u);
    wr<uint32_t>(self, 0x4E, 0u);
    wr<uint32_t>(self, 0x5A, 0u);
    wr<uint32_t>(self, 0x5E, 0u);
    wr<uint32_t>(self, 0x2C, 0u);
    wr<uint32_t>(self, 0x30, 0u);
    wr<uint32_t>(self, 0x34, 0u);
    wr<uint8_t>(self, 0x38, 0);
    wr<uint32_t>(self, 0x62, 0xFFFFFFFFu);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
