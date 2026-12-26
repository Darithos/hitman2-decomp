// FUN_005f6360 -- 0x005F6360 (sound.cpp) -- release everything the sound object holds: every element of the list at this+0x1212 (its
// sub-list at +0x160 freed and deleted, its embedded list at +8 freed, then the element itself), every entry of the list at this+0x12BE,
// and the buffer at this+0x136E; then clear the fields +0x136A, +0x136E, +0x120A, +0x11E9, +0x11ED.
//
//   uint32_t __thiscall FUN_005f6360(void* this);   // plain RET, no stack args; EAX = 0 when this+0x136E was null, else the result
//                                                    // of the last 0x005F4400 call (that callee loads EAX first, so it defines it)
//
// Callees: 0x005F5000 (__thiscall this, no args), 0x005F6510 (__thiscall element, no args), 0x005F4400 (__cdecl free(p), plain RET,
// reads no ECX). The lists are iterated through a 12-byte frame iterator: slot 18 (+0x48) Begin(&it), slot 20 (+0x50) Next(&it) returns
// the current value and ends the walk by zeroing it.dword0 (rule (z)), slot 17 (+0x44) Remove(&it); the sub-list is deleted through
// slot 0 (+0x00) with 1 (scalar deleting destructor). Each pops 1 dword (one push per call site, no stack correction). The sub-list
// pointer (element+0x160) is re-read before every call on it, as in the original. Receivers are unknown (no stored vtable here).
//
// Verified in the function lab (tests/lab/FUN_005f6360.cpp), full EAX compared.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t FUN_005f6360_Free(uint32_t p) { return h2::callCdecl<uint32_t>(0x005F4400, p); }
} // namespace

uint32_t __fastcall FUN_005f6360(void* self, void* /*edx*/) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    alignas(4) uint8_t it1[12];
    alignas(4) uint8_t it2[12];
    alignas(4) uint8_t it3[12];
    h2::callThis<uint32_t>(0x005F5000, self);

    uint8_t* list = s + 0x1212;
    h2::vcall<uint32_t>(list, 18, static_cast<void*>(it1));
    uint8_t* e = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(list, 20, static_cast<void*>(it1))));
    while (h2::rd<uint32_t>(it1, 0) != 0) {
        if (h2::rdp(e, 0x160)) {
            h2::vcall<uint32_t>(h2::rdp(e, 0x160), 18, static_cast<void*>(it2));
            uint32_t v = h2::vcall<uint32_t>(h2::rdp(e, 0x160), 20, static_cast<void*>(it2));
            while (h2::rd<uint32_t>(it2, 0) != 0) {
                FUN_005f6360_Free(v);
                v = h2::vcall<uint32_t>(h2::rdp(e, 0x160), 20, static_cast<void*>(it2));
            }
        }
        if (void* sub = h2::rdp(e, 0x160)) h2::vcall<uint32_t>(sub, 0, 1u);

        uint8_t* l2 = e + 8;
        h2::vcall<uint32_t>(l2, 18, static_cast<void*>(it3));
        uint32_t v = h2::vcall<uint32_t>(l2, 20, static_cast<void*>(it3));
        while (h2::rd<uint32_t>(it3, 0) != 0) {
            FUN_005f6360_Free(v);
            v = h2::vcall<uint32_t>(l2, 20, static_cast<void*>(it3));
        }

        h2::vcall<uint32_t>(list, 17, static_cast<void*>(it1));
        h2::callThis<uint32_t>(0x005F6510, e);
        FUN_005f6360_Free(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(e)));
        e = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(list, 20, static_cast<void*>(it1))));
    }

    uint8_t* l3 = s + 0x12BE;
    h2::vcall<uint32_t>(l3, 18, static_cast<void*>(it2));
    uint32_t v = h2::vcall<uint32_t>(l3, 20, static_cast<void*>(it2));
    while (h2::rd<uint32_t>(it2, 0) != 0) {
        FUN_005f6360_Free(v);
        h2::vcall<uint32_t>(l3, 17, static_cast<void*>(it2));
        v = h2::vcall<uint32_t>(l3, 20, static_cast<void*>(it2));
    }

    uint32_t eax = h2::rd<uint32_t>(s, 0x136E);
    h2::wr<uint32_t>(s, 0x136A, 0u);
    if (eax) eax = FUN_005f6360_Free(eax);
    h2::wr<uint32_t>(s, 0x136E, 0u);
    h2::wr<uint32_t>(s, 0x120A, 0u);
    h2::wr<uint32_t>(s, 0x11E9, 0u);
    h2::wr<uint32_t>(s, 0x11ED, 0u);
    return eax;
}

} // namespace h2::impl
