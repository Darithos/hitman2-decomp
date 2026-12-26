// FUN_005b0200 -- 0x005B0200 -- reftab.cpp: scalar deleting destructor of a reftab-family class (vtable 0x0065F244 is stored into [this]). The buffer at this+4 is released
// UNCONDITIONALLY (no null test), the sub-object at this+8 (if non-null) is destroyed through its slot 0 (scalar deleting destructor, one stack argument 1, popped by the callee),
// and when the low bit of a1 is set `this` itself is released. Release: allocator = *(*(0x006643CC)) (0x006643CC is an .rdata constant holding the ADDRESS 0x006A8C58 of the
// allocator-pointer global; its value is read through it, one read per release), non-null: alloc.vf3(p) (call [vtable+0xC], one stack argument popped by the callee), else the CRT free
// 0x005A0D12(p) (plain RET, cdecl: `add esp,4`). Returns this (mov eax,esi on every path).
//
//   uint32_t __thiscall FUN_005b0200(void* this, uint32_t a1);   // RET 4; EAX = this
//
// Slot 0 of the sub-object and slot 3 of the allocator: receiver classes unknown (`receiver unknown slot 0` / `slot 3`); the original is balanced only if each pops exactly its one
// pushed dword (the epilogue reads [esp+8] after them), so rule (m) is not applied. 0x006643CC is read through h2::g (.rdata), 0x006A8C58 through h2::g too (pointer fixture).
// Verified in the function lab (tests/lab/FUN_005b0200.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
void FUN_005b0200_Release(uint32_t p) {
    void* const alloc = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::g<uint32_t>(h2::g<uint32_t>(0x006643CC))));
    if (alloc != nullptr) h2::vcall<uint32_t>(alloc, 3, p);
    else h2::callCdecl<uint32_t>(0x005A0D12, p);
}
} // namespace

uint32_t __fastcall FUN_005b0200(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t buf = h2::rd<uint32_t>(self, 4);
    h2::wr<uint32_t>(self, 0, 0x0065F244u);
    FUN_005b0200_Release(buf);
    void* const sub = h2::rdp(self, 8);
    if (sub != nullptr) h2::vcall<uint32_t>(sub, 0, 1u);
    if ((a1 & 1u) != 0) FUN_005b0200_Release(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
