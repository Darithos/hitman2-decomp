
// FUN_005add20 -- 0x005ADD20 -- timeslicing.h: scalar deleting destructor of a class with a buffer pointer at this+4 (vtable 0x0065EF70 is stored into [this] first). If this+4 is non-null the
// buffer is released: allocator = *(*(0x006643CC)) (0x006643CC is an .rdata constant holding the ADDRESS 0x006A8C58 of the allocator-pointer global; its value is read through it), and when the
// allocator object is non-null alloc->vf3(buffer) (call [vtable+0xC], one stack argument, the callee pops it), else the CRT free 0x005A0D12(buffer) (plain RET, cdecl: `add esp,4`).
// When the low bit of a1 is set `this` itself is released the same way (the allocator pointer is re-read). Returns this.
//
//   uint32_t __thiscall FUN_005add20(void* this, uint32_t a1);   // RET 4; EAX = this (mov eax,esi on every path)
//
// Globals: 0x006643CC (.rdata constant, read through h2::g) and the .data pointer it names, 0x006A8C58 (read through h2::g, one read per release, declared by the test as a pointer
// fixture; the static globals scan does not list it because the address is only reachable through the constant). Slot 3 = 0xC/4 on the ALLOCATOR object: the original is balanced only
// if the slot pops exactly one dword (`test byte [esp+8],1` reads the stack after it), the push is popped by that call: rule (m) not applied; allocator class not named (receiver unknown slot 3).
// Verified in the function lab (tests/lab/FUN_005add20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
void FUN_005add20_Release(uint32_t p) {
    void* const alloc = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::g<uint32_t>(h2::g<uint32_t>(0x006643CC))));
    if (alloc != nullptr) h2::vcall<uint32_t>(alloc, 3, p);
    else h2::callCdecl<uint32_t>(0x005A0D12, p);
}
} // namespace

uint32_t __fastcall FUN_005add20(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t buf = h2::rd<uint32_t>(self, 4);
    h2::wr<uint32_t>(self, 0, 0x0065EF70u);
    if (buf != 0) FUN_005add20_Release(buf);
    if ((a1 & 1u) != 0) FUN_005add20_Release(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
