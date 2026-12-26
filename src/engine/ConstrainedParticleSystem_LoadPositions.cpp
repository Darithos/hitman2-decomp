// ConstrainedParticleSystem::LoadPositions -- 0x004DF200 -- read four float triples of every particle from a load stream (0x34-byte records, array pointer at this+0x0F, count at this+0x28).
//
//   uint32_t __thiscall ConstrainedParticleSystem_LoadPositions(ConstrainedParticleSystem* this, ZLoadGame* load);   // RET 4; AL = 1, bits 8..31 = see below (it was `bool`)
//
// n = *(int*)(this+0x28);  p = *(uint32_t*)(this+0x0F);                         (packed dword at the odd offset 0x0F)
// if (n > 0) { i = 0; do {
//     0x0042BEA0(load, p+0x0C); 0x0042BEA0(load, p); 0x0042BEA0(load, p+0x18); 0x0042BEA0(load, p+0x24);     (ZLoadGame::operator>>(float*), __thiscall, 1 stack arg, RET 4; writes 12 bytes each)
//     n = *(int*)(this+0x28);  p += 0x34;  ++i;                                  (the count is RE-READ after the four calls: it is the loop bound)
// } while (i < n); }
// return true;
//
// EAX AT THE RET: the original ends `pop ebp ; mov al,1 ; pop ebx ; ret 4` -- only AL is written. Bits 8..31 are the EAX of the last instruction that wrote EAX before it: the
// count load (`mov eax,[ebp+0x28]` at the entry when n <= 0, or the reload at the end of the last iteration), i.e. EAX = (n & 0xFFFFFF00) | 1 with n = the LAST value read from
// this+0x28. No call result is involved (the reload follows the last call), so no thunk is needed. Returned as uint32_t, not bool.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_LoadPositions.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ConstrainedParticleSystem_LoadPositions(void* self, void* /*edx*/, void* load) {
    int32_t n = rd<int32_t>(self, 0x28);                                         // mov eax,[ebp+0x28]
    uint32_t p = rd<uint32_t>(self, 0x0F);                                       // mov esi,[ebp+0xf]
    if (n > 0) {
        int32_t i = 0;
        do {
            h2::callThis<uint32_t>(0x0042BEA0, load, p + 0x0Cu);
            h2::callThis<uint32_t>(0x0042BEA0, load, p);
            h2::callThis<uint32_t>(0x0042BEA0, load, p + 0x18u);
            h2::callThis<uint32_t>(0x0042BEA0, load, p + 0x24u);
            n = rd<int32_t>(self, 0x28);                                         // mov eax,[ebp+0x28]
            p += 0x34u;
            ++i;
        } while (i < n);
    }
    return (static_cast<uint32_t>(n) & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
