// ZItemTemplateAmmo_ctor -- 0x004784C0 -- constructor: run the base constructor 0x004729F0 with the three stack arguments, install the vtable 0x00649D18, clear/initialise a block of
// fields and allocate two zero-filled arrays (0x50 bytes at this+0x98 with capacity 0x14 at this+0x9C, 0x14 bytes at this+0xA4 with capacity 5 at this+0xA8). EAX = this.
//
//   ZItemTemplateAmmo* __thiscall ZItemTemplateAmmo_ctor(ZItemTemplateAmmo* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ESI = ECX at entry)
//
// callThis(0x004729F0, this, a1, a2, a3)                       base ctor (RET 12), result ignored
// [+0]=0x649D18; [+0x84]=[+0x88]=[+0x8C]=[+0x90]=[+0x94]=0; [+0x80]=1; [+0xA0]=0; [+0x9C]=0x14
// p = cdecl 0x004DFA10(0x50); [+0x98]=p; memset(p,0, [+0x9C]*4)   ([+0x9C] is RE-READ from memory after the call, as the original does; rep stosd/stosb)
// [+0xAC]=0; [+0xA8]=5
// q = cdecl 0x004DFA10(0x14); [+0xA4]=q; memset(q,0, [+0xA8]*4)   ([+0xA8] re-read)
// The MSVC 6 exception frame of the original (push -1 / handler 0x62DDE8 / fs:[0]) is not reproduced (not observable unless an exception propagates).
// The allocator result is used unchecked (a null result would crash the original as well).
// Verified in the function lab (tests/lab/ZItemTemplateAmmo_ctor.cpp).
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplateAmmo_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004729F0, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0x00, 0x00649D18u);
    h2::wr<uint32_t>(self, 0x84, 0u);
    h2::wr<uint32_t>(self, 0x88, 0u);
    h2::wr<uint32_t>(self, 0x8C, 0u);
    h2::wr<uint32_t>(self, 0x90, 0u);
    h2::wr<uint32_t>(self, 0x94, 0u);
    h2::wr<uint32_t>(self, 0x80, 1u);
    h2::wr<uint32_t>(self, 0xA0, 0u);
    h2::wr<uint32_t>(self, 0x9C, 0x14u);
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x50u);
    const uint32_t n1 = h2::rd<uint32_t>(self, 0x9C) << 2;
    h2::wr<uint32_t>(self, 0x98, p);
    std::memset(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0, n1);
    h2::wr<uint32_t>(self, 0xAC, 0u);
    h2::wr<uint32_t>(self, 0xA8, 5u);
    const uint32_t q = h2::callCdecl<uint32_t>(0x004DFA10, 0x14u);
    const uint32_t n2 = h2::rd<uint32_t>(self, 0xA8) << 2;
    h2::wr<uint32_t>(self, 0xA4, q);
    std::memset(reinterpret_cast<void*>(static_cast<uintptr_t>(q)), 0, n2);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
