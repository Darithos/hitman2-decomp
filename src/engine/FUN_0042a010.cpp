// FUN_0042a010 -- 0x0042A010 -- geombuffer.cpp: walk a packed array of dwords starting at [this+0x1D] + 0x10 (count [this+0x19] dwords from [this+0x1D]) and hand every record to
// 0x0042A070 (a node list) and 0x0042A0C0 (dwords up to one whose low bit is set).
//
//   uint32_t __thiscall FUN_0042a010(void* this, uint32_t x);   // RET 4; EAX = the array END address ([this+0x1D] + 4 * [this+0x19]) as last computed, all 32 bits
//
//   p = [this+0x1D] + 0x10;  end = [this+0x1D] + 4*[this+0x19];
//   if (!(p < end)) return [this+0x1D];                       // `jnc` straight to the pops: EAX = `mov eax,[edi+0x1d]`
//   do {
//       0x0042A070(this, [p], x);  p += 4;                    // __thiscall (ECX = this), RET 8: (node, x)
//       do { v = [p]; 0x0042A0C0(p, v, x); p += 4; } while (!(v & 1));    // __stdcall, RET 12 (ECX loaded by the original, never read by the callee); only the LOW BYTE `bl` of v is tested
//   } while (p < ([this+0x1D] + 4*[this+0x19]));              // both fields re-read after the inner loop
//   return that end address;                                   // EAX = `lea eax,[edx+ecx*4]` of the last test (a full write: callee results never survive)
//
// Alignment filler INSIDE the size (rule h): `lea ebx,[ebx]` at 0x0042A02A (6 bytes, executed once before the loop) and `mov edi,edi` at 0x0042A03E (2 bytes, executed after every 0x0042A070
// call): pad 0x0042A02A(6 bytes, executed in the original, not reproduced) and 0x0042A03E(2 bytes, executed in the original, not reproduced). Verified in the function lab
// (tests/lab/FUN_0042a010.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0042a010(void* self, void* /*edx*/, uint32_t x) {
    const uint32_t base = h2::rd<uint32_t>(self, 0x1D);
    const uint32_t cnt = h2::rd<uint32_t>(self, 0x19);
    uint32_t p = base + 0x10u;
    if (!(p < base + cnt * 4u)) return base;
    for (;;) {
        h2::callThis<uint32_t>(0x0042A070, self, h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0), x);
        p += 4u;
        uint32_t v;
        do {
            v = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0);
            h2::callStd<uint32_t>(0x0042A0C0, p, v, x);
            p += 4u;
        } while (!(static_cast<uint8_t>(v) & 1u));
        const uint32_t cnt2 = h2::rd<uint32_t>(self, 0x19);
        const uint32_t base2 = h2::rd<uint32_t>(self, 0x1D);
        const uint32_t end = base2 + cnt2 * 4u;
        if (!(p < end)) return end;
    }
}

} // namespace h2::impl
