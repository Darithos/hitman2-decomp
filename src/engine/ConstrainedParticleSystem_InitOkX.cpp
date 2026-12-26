// ConstrainedParticleSystem::InitOkX -- 0x004DF450 -- for every particle copy the position triple at +0x0C..0x17 to +0x00..0x0B (0x34-byte records,
// array at this->+0x0F, signed count at this->+0x28).
//
//   uint32_t __thiscall ConstrainedParticleSystem::InitOkX(ConstrainedParticleSystem* this);   // RET (virtual slot of the class); RETURNS a pointer or the count (see EAX)
//
// The array pointer is read once, the count is read again after every particle (as in the original).
// EAX (callers may read it; HOOKED in the game, so exact):
//   count <= 0 : EAX = count (the original's first load `mov eax,[ecx+0x28]` is still in EAX at the early exit), i.e. 0 or a negative number as a uint32;
//   count  > 0 : EAX = the pointer `rec + 0x14` of the record AFTER the last one processed (the original keeps `lea eax,[edx+0x14]` and adds 0x34 per
//                particle in step with EDX), i.e. array + 0x34 * (number of loop iterations) + 0x14. The count is re-read each iteration, so a count
//                that changes inside the loop changes the number of iterations and hence this value.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_InitOkX.cpp, EAX compared in full). Hooked in the played set.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ConstrainedParticleSystem_InitOkX(void* self, void* /*edx*/) {
    const int32_t count = rd<int32_t>(self, 0x28);
    uint8_t* rec = static_cast<uint8_t*>(rdp(self, 0x0F));
    if (count <= 0) return static_cast<uint32_t>(count);
    int32_t i = 0;
    do {
        wr<uint32_t>(rec, 0x00, rd<uint32_t>(rec, 0x0C));
        wr<uint32_t>(rec, 0x04, rd<uint32_t>(rec, 0x10));
        wr<uint32_t>(rec, 0x08, rd<uint32_t>(rec, 0x14));
        rec += 0x34;
        ++i;
    } while (i < rd<int32_t>(self, 0x28));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec + 0x14));
}

} // namespace h2::impl
