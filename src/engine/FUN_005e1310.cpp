// FUN_005e1310 -- 0x005E1310 -- opaquetype_string.cpp: reset a growable array of 8-byte entries {dword value, byte type at +4} and re-allocate it with the capacity read through a pointer
// argument. Entries are 8 bytes at [this+0]; capacity at this+4, count at this+8.
//
//   uint32_t __thiscall FUN_005e1310(void* this, const uint32_t* pCapacity);   // RET 4; EAX = the new block (0x005D4FD0's result: also stored at this+0) or 0 when the allocation failed
//
//   while (count != 0) {                      // unsigned `jbe` / `ja`; the count and the base are re-read every iteration
//       --count; e = base + count*8; this+8 = count;
//       if (byte[e+4] == 4) vcall(*(void**)e, slot 10);          // call [vt+0x28], no argument, ECX = [e]: releases the held object
//       byte[e+4] = 0;
//       count = this+8;
//   }
//   free(this+0);                             // 0x005F4400, cdecl, one stack argument, plain RET
//   this+8 = 0;  cap = *pCapacity;  this+4 = cap;
//   p = alloc(cap * 8);                       // 0x005D4FD0, cdecl, one stack argument (the original pushes the size, calls, then `add esp,8` for both calls' arguments)
//   if (p == 0) { this+0 = 0; return 0; }
//   if ((int)(cap - 1) >= 0) for (i = 0; i < cap; ++i) { [p + i*8] = 0 ; byte [p + i*8 + 4] = 0 ; }        // signed test on cap-1 (`jl`), then `cap` iterations
//   this+0 = p; return p;
//
// Slot 10 of the object at [e]: receiver class unknown (opaque-type value holder), the wide set lists [0,1,2,3,7]; the call pops nothing here (no argument pushed) and the result is ignored.
// Convention from the asm: ECX read first (`mov esi,ecx`), one stack argument, `ret 4`; no direct caller checked. No global. Size 127.
// Verified in the function lab (tests/lab/FUN_005e1310.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
}

uint32_t __fastcall FUN_005e1310(void* self, void* /*edx*/, const uint32_t* pCapacity) {
    uint32_t count = h2::rd<uint32_t>(self, 8);
    if (count != 0) {
        do {
            const uint32_t base = h2::rd<uint32_t>(self, 0);
            --count;
            const uint32_t e = base + count * 8u;
            h2::wr<uint32_t>(self, 8, count);
            if (h2::rd<uint8_t>(P(e), 4) == 4) h2::vcall<void>(h2::rdp(P(e), 0), 10);
            h2::wr<uint8_t>(P(e), 4, 0);
            count = h2::rd<uint32_t>(self, 8);
        } while (count != 0);
    }
    h2::callCdecl<uint32_t>(0x005F4400, h2::rd<uint32_t>(self, 0));
    h2::wr<uint32_t>(self, 8, 0);
    const uint32_t cap = *pCapacity;
    h2::wr<uint32_t>(self, 4, cap);
    const uint32_t p = h2::callCdecl<uint32_t>(0x005D4FD0, cap * 8u);
    if (p == 0) {
        h2::wr<uint32_t>(self, 0, 0);
        return 0u;
    }
    if (static_cast<int32_t>(cap - 1u) >= 0) {
        uint32_t q = p;
        for (uint32_t n = cap; n != 0; --n) {
            h2::wr<uint32_t>(P(q), 0, 0);
            h2::wr<uint8_t>(P(q), 4, 0);
            q += 8;
        }
    }
    h2::wr<uint32_t>(self, 0, p);
    return p;
}

} // namespace h2::impl
