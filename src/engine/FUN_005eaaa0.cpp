// FUN_005eaaa0 -- 0x005EAAA0 -- runtime_signature.cpp: push_back of one dword onto a growable dword array {data pointer this+0, capacity this+4, count this+8}; when the array is full
// (count >= capacity) the capacity is doubled: a new block of capacity*2*4 bytes is allocated (0x005D4FD0, cdecl, one stack argument), the old `capacity` dwords are copied over, the old block
// is freed (0x005F4400, cdecl, one stack argument) and this+4 = capacity*2. Returns the address of the stored element.
//
//   uint32_t* __thiscall FUN_005eaaa0(void* this, uint32_t value);    // RET 4; EAX = &data[count_after - 1] (`lea eax,[ecx+eax*4-4]`, full register)
//
//   if (count >= cap) {                                  // unsigned `jc` skips it when count < cap
//       old = data;  data = alloc(cap*2*4);
//       for (i = 0; i < [this+4]; ++i) [this+0][i] = old[i];        // [this+0] and [this+4] re-read every iteration
//       free(old);  [this+4] = cap*2;
//   }
//   [this+0][count] = value;  count = [this+8] + 1;  [this+8] = count;  return [this+0] + (count-1)*4 ;
//
// Padding inside the size: 005EAACD `lea ecx,[ecx]` (3 bytes) before the copy loop: pad 005EAAA0(3 bytes at 005EAACD, skipped). The copy loop starts with the `xor eax,eax` before it.
// Convention from the asm: ECX read first (`mov esi,ecx`), one stack argument, `ret 4`. No global. Size 107. No virtual call.
// Verified in the function lab (tests/lab/FUN_005eaaa0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
}

uint32_t __fastcall FUN_005eaaa0(void* self, void* /*edx*/, uint32_t value) {
    const uint32_t cap = h2::rd<uint32_t>(self, 4);
    if (!(h2::rd<uint32_t>(self, 8) < cap)) {
        const uint32_t twice = cap + cap;
        const uint32_t old = h2::rd<uint32_t>(self, 0);
        const uint32_t fresh = h2::callCdecl<uint32_t>(0x005D4FD0, twice * 4u);
        h2::wr<uint32_t>(self, 0, fresh);
        if (h2::rd<uint32_t>(self, 4) != 0) {
            uint32_t i = 0;
            do {
                const uint32_t dst = h2::rd<uint32_t>(self, 0);
                const uint32_t v = h2::rd<uint32_t>(P(old), 4u * i);
                h2::wr<uint32_t>(P(dst), 4u * i, v);
                ++i;
            } while (i < h2::rd<uint32_t>(self, 4));
        }
        h2::callCdecl<uint32_t>(0x005F4400, old);
        h2::wr<uint32_t>(self, 4, twice);
    }
    const uint32_t n = h2::rd<uint32_t>(self, 8);
    h2::wr<uint32_t>(P(h2::rd<uint32_t>(self, 0)), 4u * n, value);
    const uint32_t n2 = h2::rd<uint32_t>(self, 8) + 1u;
    const uint32_t data = h2::rd<uint32_t>(self, 0);
    h2::wr<uint32_t>(self, 8, n2);
    return data + n2 * 4u - 4u;
}

} // namespace h2::impl
