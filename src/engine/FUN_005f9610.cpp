// FUN_005f9610 -- 0x005F9610 -- allocate an entry from the handle pool, store `data` in it and link it after entry `prev` of a chain.
//
//   uint32_t __thiscall FUN_005f9610(void* this, uint32_t prev, uint32_t data);   // RET 8 (callers 0x005F975D `push edx ; push esi ; mov ecx,edi ; call`, and the thunk 0x005EF490
//                                                                                  // `add ecx,0x852 ; jmp`); EAX = idx when prev is 0 / 0x80000000, else prev (all of EAX)
//   idx = 0x005F95D0(this);                          // __thiscall, no stack argument; returns the index of the entry it took off the free list (ECX = this survives the call)
//   entry(idx).data = data;                          // [this + idx*8 + 8]
//   if (prev == 0x80000000 || prev == 0) { entry(idx).next = 0x80000000; return idx; }     // start of a chain
//   p = &entry(prev).next;                           // [this + prev*8 + 0xC]
//   entry(idx).next = *p;  *p = idx;                 // insert idx directly after prev
//   return prev;                                     // `mov eax,edx`
//
// Both stack arguments are read BEFORE the pushes of ESI/EDI, so [esp+4] = prev and [esp+8] = data. ESI/EDI are saved. The callee 0x005F95D0 writes all of EAX (the index).
// Verified in the function lab (tests/lab/FUN_005f9610.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f9610(void* self, void* /*edx*/, uint32_t prev, uint32_t data) {
    const uint32_t idx = h2::callThis<uint32_t>(0x005F95D0, self);
    h2::wr<uint32_t>(self, static_cast<uintptr_t>(idx) * 8 + 8, data);
    if (prev == 0x80000000u || prev == 0u) {
        h2::wr<uint32_t>(self, static_cast<uintptr_t>(idx) * 8 + 0xC, 0x80000000u);
        return idx;
    }
    const uintptr_t p = static_cast<uintptr_t>(prev) * 8 + 0xC;
    const uint32_t old = h2::rd<uint32_t>(self, p);
    h2::wr<uint32_t>(self, static_cast<uintptr_t>(idx) * 8 + 0xC, old);
    h2::wr<uint32_t>(self, p, idx);
    return prev;
}

} // namespace h2::impl
