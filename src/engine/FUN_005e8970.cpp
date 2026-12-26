// FUN_005e8970 -- 0x005E8970 -- scriptvm.cpp: for a script-VM object `this` and a pair (a1 = the owning/instance object, a2 = the target object), run the two member-initialisation tables of `this`
// (first this's parent chain, recursively, then the tables).
//
//   uint32_t __thiscall FUN_005e8970(VM* this, Inst* a1, Obj* a2);   // RET 8; ECX = this (`mov edi,ecx`)
//
//   if (this->[+0x98] != 0) 0x005E8970(this->[+0x98], a1, a2)            (recursion on the parent VM, result ignored)
//   for T in { this->[+0x80], this->[+0x7C] }:                           (two tables; the offset is re-read from the object for each of the two 0x005E8CA0 calls)
//       d  = 0x005E8CA0(this, T)    (__thiscall RET 4: [this+0x94] + T, the table's address);   n = d[0] (entry count);   e = 0x005E8CA0(this, this->T) + 4  (the entries, 6 bytes each: dword offset, word id)
//       for each entry (n times):
//           vt = a2->vtable                                              (read BEFORE the next call, used after it)
//           r  = 0x005E9390(this, entry.id & 0xFFFF)                     (__thiscall RET 4)
//           vt[0](a2, r)                                                 (virtual slot 0 of a2's class through the saved vtable pointer, one stack argument; receiver class unknown)
//           obj = *(a1->[+0x8C] + entry.offset)  ;  obj->vf15(a2)         (+0x3C, one stack argument; receiver class unknown)
//           0x005DEC70(a2, *(a1->[+0x8C] + entry.offset))                (__thiscall RET 4; the pointer is read again from memory)
//   EAX AT THE RET: after the second table: 0 when its loop ran (the loop ends when the counter, in EAX, reaches 0), else the entry address (0x005E8CA0's result + 4); written on every path in full.
//
// Verified in the function lab (tests/lab/FUN_005e8970.cpp). Not hooked into the game. Receiver unknown for slots 0 (a2) and 15 (the entry's object); the lab mocks pop one stack dword each.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t RunTable(void* self, void* a1, void* a2, unsigned tabOff) {
    const uint32_t first = h2::callThis<uint32_t>(0x005E8CA0, self, h2::rd<uint32_t>(self, tabOff));
    const uint32_t count = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(first)), 0);
    const uint32_t second = h2::callThis<uint32_t>(0x005E8CA0, self, h2::rd<uint32_t>(self, tabOff));
    uint32_t entry = second + 4;
    if (count == 0) return entry;                                     // jbe: nothing to do, EAX = the entry address
    for (uint32_t i = 0; i < count; ++i, entry += 6) {
        const uint32_t vt = h2::rd<uint32_t>(a2, 0);                  // `mov eax,[esi]`: saved before the 0x005E9390 call
        const uint32_t id = h2::rd<uint16_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(entry)), 4);
        const uint32_t r = h2::callThis<uint32_t>(0x005E9390, self, id);
        reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t)>(static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0)))(a2, r);
        const uint32_t off = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(entry)), 0);
        void* const obj = h2::rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(a1, 0x8C) + off)), 0);
        h2::vcall<uint32_t>(obj, 15, a2);                             // +0x3C
        const uint32_t off2 = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(entry)), 0);
        const uint32_t val = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(a1, 0x8C) + off2)), 0);
        h2::callThis<uint32_t>(0x005DEC70, a2, val);
    }
    return 0;                                                         // the counter reached 0 in EAX
}
} // namespace

uint32_t __fastcall FUN_005e8970(void* self, void* /*edx*/, void* a1, void* a2) {
    void* const parent = h2::rdp(self, 0x98);
    if (parent != nullptr) h2::callThis<uint32_t>(0x005E8970, parent, a1, a2);
    RunTable(self, a1, a2, 0x80);
    return RunTable(self, a1, a2, 0x7C);
}

} // namespace h2::impl
