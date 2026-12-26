// FUN_005b0130 -- 0x005B0130 -- reftab.cpp: constructor of a reference table of a2 slots, each initialised to the bit mask 1 << a1.
//   [this] = 0x0065F244 (vtable);  [this+0x14] = a1;  [this+0x10] = a2 - 1;
//   obj = (A ? A->vf1(0x1C) (+4, 1 arg) : 0x005A0D7B(0x1C) (cdecl, 1 arg, no mask))   with A = *[0x006643CC] (the .rdata dword holds the address 0x006A8C58 of the allocator-object global);
//   if (obj) { [obj] = 0x0063B530;  [obj+0x10] = [obj+0xC] = 0x80;  [obj+0x14] = [obj+4] = [obj+8] = 0;  [obj+0x18] = 1 }  [this+8] = obj (0 when the allocation failed);
//   arr = (A re-read ? A->vf1(a2*4) : 0x005A0D7B((a2*4) & 0x1FFFFFFF));   [this+4] = arr;
//   for (i = 1; a2 != 0 && i <= a2; ++i) arr[i-1] = 1 << ([this+0x14] & 31);   (the shift count is re-read from [this+0x14] each time: `mov ecx,[esi+0x14] ; shl edx,cl`)
//   [this+0xC] = 0;  byte [this+0x18] = 1;  return this
//
//   uint32_t __thiscall FUN_005b0130(void* this, uint32_t a1, uint32_t a2);   // RET 8
//   EAX = this (full, `mov eax,esi`). A null result of the second allocation with a2 != 0 would fault in the original (page-0 store): not driven. receiver unknown slot 1 (the allocator class is not identified).
//   Globals: 0x006A8C58 via the .rdata dword 0x006643CC (read twice). pad 0x005B01C9(7 bytes `lea esp,[esp]`) skipped in C++. No EDX use across the calls (C++).
// Verified in the function lab (tests/lab/FUN_005b0130.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* allocator() { return h2::rdp(h2::gp(0x006643CC), 0); }
}

uint32_t __fastcall FUN_005b0130(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::wr<uint32_t>(self, 0, 0x0065F244u);
    h2::wr<uint32_t>(self, 0x14, a1);
    h2::wr<uint32_t>(self, 0x10, a2 - 1u);
    uint32_t obj;
    {
        void* const a = allocator();
        if (a != nullptr) obj = h2::vcall<uint32_t>(a, 1, 0x1Cu);
        else obj = h2::callCdecl<uint32_t>(0x005A0D7B, 0x1Cu);
    }
    if (obj != 0) {
        void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(obj));
        h2::wr<uint32_t>(o, 0, 0x0063B530u);
        h2::wr<uint32_t>(o, 0x10, 0x80u);
        h2::wr<uint32_t>(o, 0x14, 0u);
        h2::wr<uint32_t>(o, 0x18, 1u);
        h2::wr<uint32_t>(o, 0x0C, 0x80u);
        h2::wr<uint32_t>(o, 0x04, 0u);
        h2::wr<uint32_t>(o, 0x08, 0u);
    }
    h2::wr<uint32_t>(self, 0x08, obj);
    uint32_t arr;
    {
        void* const a = allocator();
        if (a != nullptr) arr = h2::vcall<uint32_t>(a, 1, a2 * 4u);
        else arr = h2::callCdecl<uint32_t>(0x005A0D7B, (a2 * 4u) & 0x1FFFFFFFu);
    }
    h2::wr<uint32_t>(self, 0x04, arr);
    if (a2 != 0) {
        uint32_t i = 0;
        do {
            const uint32_t mask = 1u << (h2::rd<uint32_t>(self, 0x14) & 31u);
            ++i;
            h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0x04))), 4 * (i - 1), mask);
        } while (i != a2);
    }
    h2::wr<uint32_t>(self, 0x0C, 0u);
    h2::wr<uint8_t>(self, 0x18, 1);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
