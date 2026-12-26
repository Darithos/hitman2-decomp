// ZParticleBox constructor -- 0x0044A040 -- runs the base-class constructor 0x00455100 (ZSTDOBJ_ctor) with the same three arguments, then installs the vtable 0x00644748 and initialises its fields.
//
//   ZParticleBox* __thiscall ZParticleBox_ctor(ZParticleBox* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this
//
// 1. callThis(0x00455100, this, a1, a2, a3)      (base ctor, __thiscall, 3 stack args, RET 12; its result is ignored)
// 2. dword stores, ALL after the base call, in this order (none overlap):
//      +0 = 0x00644748 (vtable);  +0x3C = +0x40 = +0x44 = +0x48 = +0x50 = 0;  +0x4C = 0xBF800000 (-1.0f);
//      +0x20 = +0x24 = +0x28 = 0x42C80000 (100.0f);  +0x38 = +0x2C = +0x58 = +0x54 = 0;  +0x1C = 0xBF800000 (-1.0f)
// 3. EAX = this (ESI = ECX at entry; `mov eax, esi` is the last write to EAX; the earlier `xor eax,eax` is only the zero source for the stores)
// Verified in the function lab (tests/lab/ZParticleBox_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZParticleBox_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    wr<uint32_t>(self, 0x0, 0x00644748u);
    wr<uint32_t>(self, 0x3C, 0u);
    wr<uint32_t>(self, 0x40, 0u);
    wr<uint32_t>(self, 0x44, 0u);
    wr<uint32_t>(self, 0x48, 0u);
    wr<uint32_t>(self, 0x50, 0u);
    wr<uint32_t>(self, 0x4C, 0xBF800000u);
    wr<uint32_t>(self, 0x20, 0x42C80000u);
    wr<uint32_t>(self, 0x24, 0x42C80000u);
    wr<uint32_t>(self, 0x28, 0x42C80000u);
    wr<uint32_t>(self, 0x38, 0u);
    wr<uint32_t>(self, 0x2C, 0u);
    wr<uint32_t>(self, 0x58, 0u);
    wr<uint32_t>(self, 0x54, 0u);
    wr<uint32_t>(self, 0x1C, 0xBF800000u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
