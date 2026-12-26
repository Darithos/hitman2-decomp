// ZTreeGroup vtable slot 170 -- 0x00455800 -- set the "shown" flag (byte at +0x5C): tell the owner's two registries about this group, then walk the child list at +0x7B.
//
//   uint32_t __thiscall ZTreeGroup_vf170(ZTreeGroup* this, uint8_t flag);                  // RET 4; EAX = see below; second parameter is the caller's entry EAX
//
// bl = (uint8_t)flag;  if (this->+0x5C == bl) return <caller's EAX>;                       // the original never writes EAX on this path
// if (this.vf9() != 0) {                                                                   // owner (slot 0x24 / 4 = 9, called again for each use)
//     A = callThis(0x005BDAC0, this.vf9()->+8);   if (A) { bl ? A.vf182(this->+8) : A.vf181(this->+8); }
//     B = callThis(0x005BDA60, this.vf9()->+8);
//     if (B) {                                                                             // bl != 0: B.vf172(this), callThis(0x00455B00, B, child[i])
//         bl ? B.vf172(this) : B.vf171(this);                                              // bl == 0: B.vf171(this), callThis(0x00455A10, B, child[i])
//         list = this->+0x7B (unaligned dword, RE-READ after every call);  if (list && *(uint16_t*)list != 0) i = 0, do { call(B, list[1 + i]); list = this->+0x7B; ++i; } while (i != *(uint16_t*)list);
//     }
// }
// this->+0x5C = bl;                                                                         // every path except the early return
// EAX at the RET (the function never sets it explicitly; it is whatever the last executed instruction left):
//   this->+0x5C == bl on entry : the caller's EAX unchanged                                (-> entryEax)
//   vf9() == 0                 : 0;   B == 0 : 0;   this->+0x7B == 0 : 0
//   list non-null, count 0     : the list pointer;   a loop ran : the LAST re-read of this->+0x7B (the list pointer)
// Verified in the function lab (tests/lab/ZTreeGroup_vf170.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTreeGroup_vf170(void* self, uint32_t entryEax, uint32_t flag) {
    const uint8_t bl = static_cast<uint8_t>(flag);
    if (rd<uint8_t>(self, 0x5C) == bl) return entryEax;
    uint32_t eax = h2::vcall<uint32_t>(self, 9);
    if (eax != 0) {
        void* const owner1 = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 9)));
        const uint32_t a = h2::callThis<uint32_t>(0x005BDAC0, rdp(owner1, 8));
        if (a != 0) {
            const uint32_t arg = rd<uint32_t>(self, 8);
            if (bl != 0) h2::vcall<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(a)), 182, arg);
            else         h2::vcall<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(a)), 181, arg);
        }
        void* const owner2 = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 9)));
        const uint32_t b = h2::callThis<uint32_t>(0x005BDA60, rdp(owner2, 8));
        eax = b;
        if (b != 0) {
            void* const bp = reinterpret_cast<void*>(static_cast<uintptr_t>(b));
            if (bl != 0) h2::vcall<uint32_t>(bp, 172, self);
            else         h2::vcall<uint32_t>(bp, 171, self);
            eax = rd<uint32_t>(self, 0x7B);
            if (eax != 0 && rd<uint16_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(eax)), 0) != 0) {
                uint32_t i = 0;
                uint32_t count;
                do {
                    const uint32_t elem = rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(eax)), 4 + i * 4);
                    if (bl != 0) h2::callThis<uint32_t>(0x00455B00, bp, elem);
                    else         h2::callThis<uint32_t>(0x00455A10, bp, elem);
                    eax = rd<uint32_t>(self, 0x7B);                               // re-read after the call
                    count = rd<uint16_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(eax)), 0);
                    ++i;
                } while (i != count);
            }
        }
    }
    wr<uint8_t>(self, 0x5C, bl);
    return eax;
}

} // namespace h2::impl
