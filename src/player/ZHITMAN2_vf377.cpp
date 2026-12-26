// ZHITMAN2 vtable slot 377 -- 0x0051FAD0 -- forward to 0x0045DB50; when the byte at (this->0x1256)+0x478 was non-zero before and changed during that call, call
// this.vf291(0, 0,0,0,-1); then pass the distance between two vectors and the third argument to 0x0051F6E0.
//
//   uint32_t __thiscall ZHITMAN2_vf377(ZHITMAN2* this, uint32_t a1, const float* a2, const float* a3, const float* a4);   // RET 16; EAX = the 0x0051F6E0 result
//
// bl = *(uint8_t*)(this->0x1256 + 0x478);
// callThis(0x0045DB50, this, a1, a2, a3, a4);                       // __thiscall, RET 16, result discarded
// if (bl != 0 && bl != *(uint8_t*)(this->0x1256 + 0x478))           // both reads go through this->0x1256 again (the callee may change either)
//     this.vf291(0, 0, 0, 0, 0xFFFFFFFF);                           // vtable slot 291 (disp 0x48C): the original pushes the record {0,0,0,-1} and then 0 -> (0, 0,0,0,-1); result discarded
// float d = distance(a2, a4);                                       // 0x005C1E00: __fastcall (ECX = a2, EDX = a4), RET (no stack args), float in ST0; the caller's stack argument stays pushed
// return callThis(0x0051F6E0, this, bits(d), a3);                   // __thiscall, RET 8: FSTP float [esp] gives the first dword, the pushed a3 the second
//
// a2/a3/a4 are only passed on (0x005C1E00 and 0x0051F6E0 read the vectors they point to, not this function). The float is stored with FSTP m32 (the compiler's float temporary).
// EAX is the last call's (0x0051F6E0) result. Verified in the function lab (tests/lab/ZHITMAN2_vf377.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHITMAN2_vf377(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    const uint8_t bl = rd<uint8_t>(rdp(self, 0x1256), 0x478);
    h2::callThis<uint32_t>(0x0045DB50, self, a1, a2, a3, a4);
    if (bl != 0 && bl != rd<uint8_t>(rdp(self, 0x1256), 0x478))
        h2::vcall<uint32_t>(self, 291, 0u, 0u, 0u, 0u, 0xFFFFFFFFu);
    typedef float(__fastcall * DistFn)(uint32_t, uint32_t);
    const float d = reinterpret_cast<DistFn>(h2::resolveCall(0x005C1E00))(a2, a4);
    uint32_t bits;
    std::memcpy(&bits, &d, sizeof bits);
    return h2::callThis<uint32_t>(0x0051F6E0, self, bits, a3);
}

} // namespace h2::impl
