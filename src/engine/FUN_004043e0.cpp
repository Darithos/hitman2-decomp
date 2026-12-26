// FUN_004043e0 -- 0x004043E0 (110 bytes) -- configreader.cpp: a virtual method (slots of the tables 0x0063B5B0 and 0x0063B630, the .data dwords 0x0063B5E0
// and 0x0063B660; no direct caller): walks the collection embedded at this+0x84 with a 12-byte iterator on the stack and, for each element e, frees
// [e+0xAF] when it is set (0x004029D0) and calls 0x00403D70 on e.
//
//   uint32_t __thiscall FUN_004043e0(void* this);                // plain RET, no stack argument
//
//   C = this+0x84;  if (C == 0) return EAX unchanged;            // never true for a real object (this would be 0xFFFFFF7C): entryEax kept for that path
//   C->vf18(&it);  e = C->vf21(&it);                             // slot 18 (+0x48) = first, slot 21 (+0x54) = current; one stack argument each
//   while (e) { if ([e+0xAF]) 0x004029D0([e+0xAF]);  0x00403D70(e);  C->vf17(&it);  e = C->vf21(&it); }   // slot 17 (+0x44) = next
//   return 0;                                                     // EAX = the last vf21 result, 0
//
// Convention from the bytes: `lea esi,[ecx+0x84]` (ECX = this, read before written), no stack argument read, plain RET (a thiscall method without arguments).
// Callees: 0x004029D0 cdecl (plain RET, the caller does `add esp,4`; it loads ECX itself from 0x006A8C58: free through the memory manager);
// 0x00403D70 = `jmp 0x005B28D0` with ECX = e and no stack argument (the next `lea eax,[esp+8]` addresses the same iterator: it pops nothing).
// Pop counts of slots 18 / 17 / 21, frame evidence per site: after each call the code takes `lea eax,[esp+8]` again as the address of the same iterator and
// the epilogue ends with `add esp,0xC`: each call pops its one pushed dword. The iterator is 12 bytes (the original's `sub esp,0xC`): ours is 12 bytes too.
// The 3-byte `lea ecx,[ecx]` alignment pad at 0x0040440D (executed once, before the loop) has no counterpart here.
// No globals read. No SEH frame, no x87.
// Verified in the function lab (tests/lab/FUN_004043e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004043e0(void* self, uint32_t entryEax) {
    const uintptr_t ca = reinterpret_cast<uintptr_t>(self) + 0x84u;
    if (ca == 0) return entryEax;
    void* coll = reinterpret_cast<void*>(ca);
    uint32_t it[3];
    h2::vcall<void>(coll, 18, static_cast<void*>(it));
    void* e = h2::vcall<void*>(coll, 21, static_cast<void*>(it));
    while (e != nullptr) {
        const uint32_t p = h2::rd<uint32_t>(e, 0xAF);
        if (p != 0) h2::callCdecl<void>(0x004029D0, p);
        h2::callThis<void>(0x00403D70, e);
        h2::vcall<void>(coll, 17, static_cast<void*>(it));
        e = h2::vcall<void*>(coll, 21, static_cast<void*>(it));
    }
    return 0u;
}

} // namespace h2::impl
