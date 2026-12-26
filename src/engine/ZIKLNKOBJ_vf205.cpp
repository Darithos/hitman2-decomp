// ZIKLNKOBJ::vf205 -- 0x00471690 -- look up five names through vf206 and keep the results in the (unaligned) fields this+0x109 .. +0x119.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf205(ZIKLNKOBJ* this);                                             // RET; RETURNS the result of the last vf206 call (the value stored at +0x119; callers use it)
//
// this->0x109 = this.vf206("0x00686B1C");  this->0x10D = this.vf206("0x00686B08");  this->0x111 = this.vf206("0x00686AF4");
// this->0x115 = this.vf206("0x00686AE0");  this->0x119 = this.vf206("0x00686ACC");                     // each result is stored before the next call, like the original
// (the arguments are addresses of constant strings in the exe.) Verified in the function lab (tests/lab/ZIKLNKOBJ_vf205.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf205(void* self, void* /*edx*/) {
    static const uintptr_t kNames[5] = {0x00686B1Cu, 0x00686B08u, 0x00686AF4u, 0x00686AE0u, 0x00686ACCu};
    static const unsigned kFields[5] = {0x109u, 0x10Du, 0x111u, 0x115u, 0x119u};
    uint32_t r = 0;
    for (int i = 0; i < 5; ++i) {
        r = h2::vcall<uint32_t>(self, 206, reinterpret_cast<const void*>(kNames[i]));
        wr<uint32_t>(self, kFields[i], r);
    }
    return r;                                                                                        // the original returns with the last call's EAX still in place
}

} // namespace h2::impl
