// ZGROUP::vf164 -- 0x00441790 -- switch flag 0x40000000 of this->0x30 (through vf162) and exchange the two vectors of the object at this->0x8, adjusting the
// vectors of the linked nodes by the difference.
//
//   uint32_t __thiscall ZGROUP_vf164(ZGROUP* this, bool set);                                         // RET 4 (only the low byte of the argument is tested); RETURNS EAX, see below
//
// EAX AT THE RET: the early exits (flag already in the requested state) leave `this->0x30` (loaded at entry) in EAX and return it. On the full path the last
// write to EAX is `lea eax,[esp+0xc]`: EAX = the ADDRESS OF THE ORIGINAL'S OWN STACK LOCAL v (a dangling stack address, not comparable by value); here it is the
// address of this implementation's local v. A caller cannot use it for anything but junk.
//
// if (set) { if (this->0x30 & 0x40000000) return flags;  this.vf162(0x40000000, 0); }  else { if (!(this->0x30 & 0x40000000)) return flags;  this.vf162(0, 0x40000000); }
// o = this->0x8;  swap the raw dwords o->0x24[0..2] <-> o->0x30[0..2];
// v = o->0x24 - o->0x30  (3 floats, each float(double(a) - double(b)));                                // v is a 12-byte local; only its value is used
// for (n = this->0x50; n; n = n->0x60) n->0x24 -= v;                                                  // each component: float(double(n) - double(v))
// return &v;
// Verified in the function lab (tests/lab/ZGROUP_vf164.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGROUP_vf164(void* self, void* /*edx*/, bool set) {
    constexpr uint32_t kBit = 0x40000000u;
    const uint32_t flags = rd<uint32_t>(self, 0x30);
    if (set) {
        if ((flags & kBit) != 0) return flags;
        h2::vcall<void>(self, 162, kBit, 0u);
    } else {
        if ((flags & kBit) == 0) return flags;
        h2::vcall<void>(self, 162, 0u, kBit);
    }
    void* const o = rdp(self, 0x8);
    uint32_t saved[3];
    for (unsigned k = 0; k < 3; ++k) saved[k] = rd<uint32_t>(o, 0x30 + 4u * k);
    for (unsigned k = 0; k < 3; ++k) wr<uint32_t>(o, 0x30 + 4u * k, rd<uint32_t>(o, 0x24 + 4u * k));
    for (unsigned k = 0; k < 3; ++k) wr<uint32_t>(o, 0x24 + 4u * k, saved[k]);
    float v[3];
    for (unsigned k = 0; k < 3; ++k) v[k] = static_cast<float>(static_cast<double>(rd<float>(o, 0x24 + 4u * k)) - static_cast<double>(rd<float>(o, 0x30 + 4u * k)));
    for (void* n = rdp(self, 0x50); n != nullptr; n = rdp(n, 0x60))
        for (unsigned k = 0; k < 3; ++k) wr<float>(n, 0x24 + 4u * k, static_cast<float>(static_cast<double>(rd<float>(n, 0x24 + 4u * k)) - static_cast<double>(v[k])));
    float* volatile const addr = &v[0];                                        // (volatile: only to keep the compiler from warning about the dangling address)
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(addr));           // EAX = &local (see the header comment)
}

} // namespace h2::impl
