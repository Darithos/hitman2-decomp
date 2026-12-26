// FUN_005f0cb0 -- 0x005F0CB0 (sound.cpp) -- write records into the command buffer whose cursor is the dword at this+0x48AB, then run
// three virtual methods of this and close the buffer with a 0x10000 word.
//
//   uint32_t __thiscall FUN_005f0cb0(void* this, uint32_t a1, void* listB, void* listA);   // RET 12; EAX = the final cursor (this+0x48AB)
//
//   1. for listA, then listB (each skipped when null): it.Begin (slot 18, +0x48, pops 1: &it) ; v = it.Next (slot 20, +0x50, pops 1: &it);
//      while (it.dword0 != 0) { record {4, 0xC, v} at the cursor ; cursor += record[+4] ; v = Next(&it) }
//      (`it` is the original's 12-byte frame local at [esp+0xC]; the loop ends only through the Next callee's write to it, rule (z)).
//   2. p = this+0x4A00; if p and (p+0x19)->slot 5 (+0x14, no args) != 0: record {0x32, n*4+0xC, slot5()} with n = slot5(), followed by
//      the values of p+0x19's Begin/Next walk (one dword each), then cursor += record[+4].
//   3. this->slot 86 (+0x158) () ; this->slot 87 (+0x15C) (a1) ; this->slot 89 (+0x164) () ; *cursor = 0x10000 ; return cursor.
// Every slot number is an offset from the vtable pointer read at the receiver's dword 0; no constructor of these receivers is known here,
// so the pop counts are read from the call sites (one push per call, no stack correction after it) and the receivers are unknown.
// EAX at the RET is `mov eax,[esi+0x48AB]` (a load, not a callee result).
//
// Verified in the function lab (tests/lab/FUN_005f0cb0.cpp), full EAX compared.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
void FUN_005f0cb0_Emit(void* self, void* list, uint8_t* it) {
    if (!list) return;
    h2::vcall<uint32_t>(list, 18, static_cast<void*>(it));
    uint32_t v = h2::vcall<uint32_t>(list, 20, static_cast<void*>(it));
    while (h2::rd<uint32_t>(it, 0) != 0) {
        uint8_t* cur = static_cast<uint8_t*>(h2::rdp(self, 0x48AB));
        h2::wr<uint32_t>(cur, 8, v);
        h2::wr<uint32_t>(cur, 4, 0xCu);
        h2::wr<uint32_t>(cur, 0, 4u);
        uint8_t* c2 = static_cast<uint8_t*>(h2::rdp(self, 0x48AB));
        h2::wr<uint32_t>(self, 0x48AB, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(c2)) + h2::rd<uint32_t>(c2, 4));
        v = h2::vcall<uint32_t>(list, 20, static_cast<void*>(it));
    }
}
} // namespace

uint32_t __fastcall FUN_005f0cb0(void* self, void* /*edx*/, uint32_t a1, void* listB, void* listA) {
    alignas(4) uint8_t it[12];
    FUN_005f0cb0_Emit(self, listA, it);
    FUN_005f0cb0_Emit(self, listB, it);

    uint8_t* p = static_cast<uint8_t*>(h2::rdp(self, 0x4A00));
    if (p && h2::vcall<uint32_t>(p + 0x19, 5) != 0) {
        uint8_t* sub = static_cast<uint8_t*>(h2::rdp(self, 0x4A00)) + 0x19;
        uint8_t* cur = static_cast<uint8_t*>(h2::rdp(self, 0x48AB));
        h2::wr<uint32_t>(cur, 0, 0x32u);
        const uint32_t n = h2::vcall<uint32_t>(sub, 5);
        h2::wr<uint32_t>(cur, 4, n * 4u + 0xCu);
        uint8_t* c2 = static_cast<uint8_t*>(h2::rdp(self, 0x48AB));
        const uint32_t first = h2::vcall<uint32_t>(sub, 5);
        h2::wr<uint32_t>(c2, 8, first);
        uint8_t* dst = c2 + 0xC;
        h2::vcall<uint32_t>(sub, 18, static_cast<void*>(it));
        uint32_t v = h2::vcall<uint32_t>(sub, 20, static_cast<void*>(it));
        while (h2::rd<uint32_t>(it, 0) != 0) {
            h2::wr<uint32_t>(dst, 0, v);
            dst += 4;
            v = h2::vcall<uint32_t>(sub, 20, static_cast<void*>(it));
        }
        uint8_t* c3 = static_cast<uint8_t*>(h2::rdp(self, 0x48AB));
        h2::wr<uint32_t>(self, 0x48AB, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(c3)) + h2::rd<uint32_t>(c3, 4));
    }

    h2::vcall<uint32_t>(self, 86);
    h2::vcall<uint32_t>(self, 87, a1);
    h2::vcall<uint32_t>(self, 89);
    uint8_t* end = static_cast<uint8_t*>(h2::rdp(self, 0x48AB));
    h2::wr<uint32_t>(end, 0, 0x10000u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(end));
}

} // namespace h2::impl
