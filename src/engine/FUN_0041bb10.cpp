// FUN_0041bb10 -- 0x0041BB10 -- enginedatabase.cpp: append a record (a1, a2) to a fixed-capacity array of 20-byte records (this+4, count at this+0xA0C, capacity this+0xA08) and link it
// into the ordered list headed at this+0xA04.
//
//   uint32_t __thiscall FUN_0041bb10(void* this, uint32_t a1, uint32_t a2);   // RET 8; ECX read; EAX = the new record (this + 4 + count*20) or 0 when the array is full
//
//   if (count >= capacity (unsigned)) return 0;
//   rec = this + 4 + count*20 ; rec[+4] = a2 ; rec[+8] = 0 ; rec[+0] = a1 ; ++count;
//   for (n = [this+0xA04]; n && [n+8] == 0 && !((int)a2 < (int)[n+4]); n = [n+0x10]) {}         // find the insertion neighbour (signed compare)
//   0x0041BC20(this, n, rec);                                  // __thiscall, RET 8 (insert `rec` before/after n), result unused; EAX = rec afterwards
//
// The original compares `&rec[+8]` with the address of its own stack argument a2 (`lea eax,[esi+8] ; lea edi,[esp+0x10] ; cmp eax,edi ; jz`) and skips the store of 0 on equality: an array element
// living in the callee's own argument slot is impossible for a heap object, so that case is not reproduced (nor driven: the jz is never taken; the instruction after it is executed on the normal path).
// Verified in the function lab (tests/lab/FUN_0041bb10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0041bb10(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t cnt = h2::rd<uint32_t>(self, 0xA0C);
    if (cnt >= h2::rd<uint32_t>(self, 0xA08)) return 0u;
    uint8_t* const rec = static_cast<uint8_t*>(self) + 4u + cnt * 20u;
    h2::wr<uint32_t>(rec, 4, a2);
    h2::wr<uint32_t>(rec, 8, 0u);
    h2::wr<uint32_t>(rec, 0, a1);
    h2::wr<uint32_t>(self, 0xA0C, h2::rd<uint32_t>(self, 0xA0C) + 1u);
    void* n = h2::rdp(self, 0xA04);
    while (n != nullptr) {
        if (h2::rd<uint32_t>(n, 8) != 0u) break;
        if (static_cast<int32_t>(a2) < h2::rd<int32_t>(n, 4)) break;
        n = h2::rdp(n, 0x10);
    }
    h2::callThis<uint32_t>(0x0041BC20, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(n)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec)));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec));
}

} // namespace h2::impl
