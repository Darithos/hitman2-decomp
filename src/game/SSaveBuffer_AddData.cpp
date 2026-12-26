// SSaveBuffer_AddData -- 0x0042AAD0 -- savegame.cpp: append `b` bytes at `a` to a chunked save buffer: create the first chunk on demand, copy through the chunk object [this] (0x0042AB20) and
// advance the running size [this+8] / the high-water mark [this+4].
//
//   uint32_t __thiscall SSaveBuffer_AddData(void* this, uint32_t a, uint32_t b);   // RET 8; EAX = the new [this+8] (`mov eax,edx`, all 32 bits)
//
//   if ([this] == 0) {
//       c = 0x0042AC70([this+0xC], 0x1390);              // __thiscall (ECX = [this+0xC]), RET 4: allocate a chunk; EAX written on every path
//       [this] = c;
//       0x0042C120(ECX = c, EDX = [this+0xC]);           // TRUE REGISTER CONVENTION (ECX and EDX are inputs: `push edx ; call 0x00472250` inside), plain RET; result unused
//   }
//   0x0042AB20(ECX = [this], [this+8], a, b);            // __thiscall, RET 12: three stack arguments (pushed b, a, [this+8]); result unused
//   n = [this+8] + b;  [this+8] = n;  if ([this+4] < n) [this+4] = n;      // unsigned compare (`jnc` skips the store when [this+4] >= n)
//   return n;
//
// No virtual call, no global. Verified in the function lab (tests/lab/SSaveBuffer_AddData.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall SSaveBuffer_AddData(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    if (h2::rd<uint32_t>(self, 0) == 0u) {
        void* const owner = h2::rdp(self, 0xC);
        const uint32_t c = h2::callThis<uint32_t>(0x0042AC70, owner, 0x1390u);
        const uint32_t edx = h2::rd<uint32_t>(self, 0xC);
        h2::wr<uint32_t>(self, 0, c);
        typedef uint32_t(__fastcall * RegFn)(void*, uint32_t);                      // ECX = chunk, EDX = [this+0xC]
        reinterpret_cast<RegFn>(h2::resolveCall(0x0042C120))(reinterpret_cast<void*>(static_cast<uintptr_t>(c)), edx);
    }
    h2::callThis<uint32_t>(0x0042AB20, h2::rdp(self, 0), h2::rd<uint32_t>(self, 8), a, b);
    const uint32_t cur = h2::rd<uint32_t>(self, 8);
    const uint32_t high = h2::rd<uint32_t>(self, 4);
    const uint32_t n = cur + b;
    h2::wr<uint32_t>(self, 8, n);
    if (high < n) h2::wr<uint32_t>(self, 4, n);
    return n;
}

} // namespace h2::impl
