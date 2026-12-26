// FUN_0044f4f0 -- 0x0044F4F0 -- zroom.cpp method (a cursor over a chain of records): when the cursor position this+4 reached the end mark this+8, reset this+4, then advance the record pointer this+0 along
// the +0xC chain until a record whose byte +8 is >= 2, and recompute this+4 / this+8 from it.
//
//   uint32_t __thiscall FUN_0044f4f0(void* this);   // plain RET, no stack argument (thiscall method without arguments)
//
//   a = [this+4];  if (a != [this+8]) return a;                    // EAX = the old [this+4]
//   p = [this];    [this+4] = 0;  if (p == 0) return a;
//   loop: p = [this];  if ((byte [p+8] & 1) == 0) return p;        // the DL=1 test; EAX = the record pointer
//         p = [p+0xC]; [this] = p; if (p == 0) return 0;
//         if (byte [p+8] < 2) goto loop;                            // `jc`: unsigned compare with 2
//   p = [this];  [this+4] = p + 0xC;  if (byte [p+8] & 1) [this+4] = p + 0x10;   // the 1-test of BL = byte [ [this]+8 ]
//   p = [this];  [this+8] = p + 4 * byte [p+8] + 0xC;  return that;            // EAX = the new [this+8]
//
// Every read of [this] (`mov eax,[ecx]` / `mov esi,[ecx]`) is a fresh load; EAX at each of the five RETs is derived above (all full writes: pointers, or `xor`-free loads). EBX/ESI are saved and restored by the original.
// Convention from the asm: ECX read first, plain RET, no stack argument. Alignment filler: none inside this size. The unsigned JC makes byte values 0..1 loop, 2..255 stop.
// Verified in the function lab (tests/lab/FUN_0044f4f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0044f4f0(void* self, void* /*edx*/) {
    const uint32_t a = h2::rd<uint32_t>(self, 4);
    if (a != h2::rd<uint32_t>(self, 8)) return a;
    const bool noRec = h2::rd<uint32_t>(self, 0) == 0u;
    h2::wr<uint32_t>(self, 4, 0u);
    if (noRec) return a;
    uint32_t p;
    for (;;) {
        p = h2::rd<uint32_t>(self, 0);
        if ((h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 8) & 1u) == 0u) return p;
        p = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0xC);
        h2::wr<uint32_t>(self, 0, p);
        if (p == 0u) return 0u;
        if (h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 8) >= 2u) break;
    }
    const uint32_t s = h2::rd<uint32_t>(self, 0);                                  // mov esi,[ecx]
    uint32_t e = p + 0xCu;
    h2::wr<uint32_t>(self, 4, e);
    if ((h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(s)), 8) & 1u) != 0u) {
        e += 4u;
        h2::wr<uint32_t>(self, 4, e);
    }
    const uint32_t q = h2::rd<uint32_t>(self, 0);                                  // mov eax,[ecx]
    const uint32_t r = q + 4u * h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(q)), 8) + 0xCu;
    h2::wr<uint32_t>(self, 8, r);
    return r;
}

} // namespace h2::impl
