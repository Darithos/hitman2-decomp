// FUN_005b76c0 -- 0x005B76C0 -- iozip.cpp: scalar-deleting-destructor shape: set the vtable 0x0065F530, release the buffers this+0x0C (only when non-null) and this+0x04, and `this` itself when bit 0 of the flag is set.
//
//   uint32_t __thiscall FUN_005b76c0(void* this, uint32_t flags);    // RET 4; EAX = this (`mov eax,esi`, on both returns)
//
//   p = this->0xC;  this->0 = 0x0065F530;
//   if (p != 0) Release(p);
//   Release(this->4);                                   (read after the first release; unconditional)
//   if (flags & 1) Release(this);
//   return this;
//   Release(p): a = *(*(0x006643CC)) (0x006643CC = .rdata constant 0x006A8C58, the allocator-pointer global g_pAlloc); a != 0 -> a->vf3(p) (`call [vtable+0xC]`, one stack argument, RET 4);
//               a == 0 -> 0x005A0D12(p) (__cdecl, one stack argument, `add esp,4`). The allocator is re-read from the global before EVERY release.
// Allocator slot 3 pops 1 argument for the allocator class (receiver = g_pAlloc object); 0x005A0D12 is operator delete (plain RET, caller pops).
// Verified in the function lab (tests/lab/FUN_005b76c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
void FUN_005b76c0_Release(uint32_t p) {
    void* const alloc = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::g<uint32_t>(h2::g<uint32_t>(0x006643CC))));
    if (alloc != nullptr) h2::vcall<uint32_t>(alloc, 3, p);
    else h2::callCdecl<uint32_t>(0x005A0D12, p);
}
} // namespace

uint32_t __fastcall FUN_005b76c0(void* self, void* /*edx*/, uint32_t flags) {
    const uint32_t buf0C = h2::rd<uint32_t>(self, 0x0C);
    h2::wr<uint32_t>(self, 0, 0x0065F530u);
    if (buf0C != 0u) FUN_005b76c0_Release(buf0C);
    FUN_005b76c0_Release(h2::rd<uint32_t>(self, 0x04));
    if ((flags & 1u) != 0u) FUN_005b76c0_Release(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
