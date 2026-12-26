// FUN_005dd130 -- 0x005DD130 -- scriptengine.cpp: erase of a range from a vector of 8-byte records. this+0 = data (records {pointer +0, kind byte +4}), this+8 = size. a1 -> first index, a2 -> count (both passed by pointer).
//
//   uint32_t __thiscall FUN_005dd130(void* this, uint32_t* a1 /*first*/, uint32_t* a2 /*count*/);   // ECX = this (`mov ebp,ecx`), RET 8
//
//   for (i = *a1; i < *a1 + *a2; ++i) { rec = data + i*8; if (rec.kind == 4) vcall(rec.ptr, slot 10 (+0x28), no stack argument); rec.kind = 0; }   // bound re-read after every record
//   memmove-forward( data + *a1*8, data + (*a1 + *a2)*8, (size - *a2 - *a1) * 8 bytes );                                                         // `rep movsd` + `rep movsb`
//   for (j = size - *a2; j < size; ++j) data[j].kind = 0;       // only when *a2 != 0 and no wrap: the first exit
//   size -= *a2;
//
// EAX at the RET: first exit (*a2 != 0, `cmp eax,ecx ; jnc` not taken) = size - count (the new size); second exit (*a2 == 0, or a wrapped difference) = *a2. The virtual call's result is dropped (the
// original reloads EAX from its stack slot afterwards). Receiver class of slot 10 unknown (`receiver unknown slot 10`): no stack argument, balanced by the original itself, so the slot pops 0 on every receiver the
// original can reach. The original's `rep movsd` / `rep movsb` copy forward; the destination is always below the source (or equal), so std::memmove gives the same bytes.
// Verified in the function lab (tests/lab/FUN_005dd130.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dd130(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const void* const pFirst = reinterpret_cast<const void*>(static_cast<uintptr_t>(a1));
    const void* const pCount = reinterpret_cast<const void*>(static_cast<uintptr_t>(a2));
    uint32_t i = h2::rd<uint32_t>(pFirst, 0);
    if (i < h2::rd<uint32_t>(pCount, 0) + i) {
        do {
            uint8_t* const rec = static_cast<uint8_t*>(h2::rdp(self, 0)) + static_cast<uintptr_t>(i) * 8;
            if (rec[4] == 4) h2::vcall<uint32_t>(h2::rdp(rec, 0), 10);
            rec[4] = 0;
            ++i;
        } while (i < h2::rd<uint32_t>(pFirst, 0) + h2::rd<uint32_t>(pCount, 0));
    }
    const uint32_t first = h2::rd<uint32_t>(pFirst, 0);
    const uint32_t cnt = h2::rd<uint32_t>(pCount, 0);
    const uint32_t size = h2::rd<uint32_t>(self, 8);
    uint8_t* const data = static_cast<uint8_t*>(h2::rdp(self, 0));
    std::memmove(data + static_cast<uintptr_t>(first) * 8, data + static_cast<uintptr_t>(cnt + first) * 8, static_cast<size_t>((size - cnt - first) << 3));
    const uint32_t size2 = h2::rd<uint32_t>(self, 8);
    const uint32_t cnt2 = h2::rd<uint32_t>(pCount, 0);
    uint32_t j = size2 - cnt2;
    if (j < size2) {
        uint32_t sz = size2;
        do {
            h2::wr<uint8_t>(h2::rdp(self, 0), static_cast<uintptr_t>(j) * 8 + 4, 0);
            sz = h2::rd<uint32_t>(self, 8);
            ++j;
        } while (j < sz);
        const uint32_t newSize = sz - h2::rd<uint32_t>(pCount, 0);
        h2::wr<uint32_t>(self, 8, newSize);
        return newSize;
    }
    const uint32_t c = h2::rd<uint32_t>(pCount, 0);
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) - c);
    return c;
}

} // namespace h2::impl
