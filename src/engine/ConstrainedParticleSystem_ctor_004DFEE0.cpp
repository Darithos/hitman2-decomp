// ConstrainedParticleSystem constructor (3-argument overload) -- 0x004DFEE0 -- install the vtable, clear/initialise the fields and register the console commands (0x004E3D40).
//
//   ConstrainedParticleSystem* __thiscall ConstrainedParticleSystem_ctor_004DFEE0(ConstrainedParticleSystem* this, int a1, int a2, bool a3);   // RET 12; EAX = this
//   (the three stack arguments are NOT read by the original; they are only popped by RET 12)
//
// Stores, in the original's order (all values are 0 unless stated; byte stores are 1 byte, the others 4 bytes at their odd offsets):
//   [0x00]=0x00653A4C  [0x61]=0xBF800000 (-1.0f)  [0x59]  byte[0x08]  byte[0x09]  byte[0x0E]  [0x0A]  [0x5D]  [0x04]  [0x0F]  [0x13]  [0x17]  [0x34]  [0x30]  [0x2C]  [0x28]
//   byte[0x50]  byte[0x1B]=1  [0x1C]  [0x20]  [0x24]
// then callThis(0x004E3D40, this)   (ConstrainedParticleSystem_CreateConsoleCommand: a plain RET function, no stack arguments, its result is ignored), return this.
// EAX AT THE RET: `mov eax,esi` after the call -- the object pointer.
// The MSVC 6 exception frame of the original (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_ctor_004DFEE0.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ConstrainedParticleSystem_ctor_004DFEE0(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    wr<uint32_t>(self, 0x00, 0x00653A4Cu);
    wr<uint32_t>(self, 0x61, 0xBF800000u);
    wr<uint32_t>(self, 0x59, 0u);
    wr<uint8_t>(self, 0x08, 0);
    wr<uint8_t>(self, 0x09, 0);
    wr<uint8_t>(self, 0x0E, 0);
    wr<uint32_t>(self, 0x0A, 0u);
    wr<uint32_t>(self, 0x5D, 0u);
    wr<uint32_t>(self, 0x04, 0u);
    wr<uint32_t>(self, 0x0F, 0u);
    wr<uint32_t>(self, 0x13, 0u);
    wr<uint32_t>(self, 0x17, 0u);
    wr<uint32_t>(self, 0x34, 0u);
    wr<uint32_t>(self, 0x30, 0u);
    wr<uint32_t>(self, 0x2C, 0u);
    wr<uint32_t>(self, 0x28, 0u);
    wr<uint8_t>(self, 0x50, 0);
    wr<uint8_t>(self, 0x1B, 1);
    wr<uint32_t>(self, 0x1C, 0u);
    wr<uint32_t>(self, 0x20, 0u);
    wr<uint32_t>(self, 0x24, 0u);
    h2::callThis<uint32_t>(0x004E3D40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
