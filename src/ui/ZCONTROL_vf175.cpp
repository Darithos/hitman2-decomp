// ZCONTROL::vf175 -- 0x004BF5B0 -- when this->0x70 == 0x20: clear bit 1 of this->0x6C and call vf180(1).
//
//   uint32_t __thiscall ZCONTROL_vf175(ZCONTROL* this);                                               // RET; callers read EAX (see below)
//
// if (this->0x70 == 0x20) { this->0x6C &= ~2;  return this.vf180(1); }
// return <caller's EAX on entry>;
// EAX at return (eax_task.md audit):
//   this->0x70 == 0x20 : the result of the vf180 call (the original passes it straight through);
//   otherwise          : EAX is never written, so it is the CALLER's EAX on entry -> `entryEax` (the hook stub copies the caller's EAX into EDX for the
//                        functions whose second parameter is named `entryEax`).
// Verified in the function lab (tests/lab/ZCONTROL_vf175.cpp), EAX compared on both paths. Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCONTROL_vf175(void* self, uint32_t entryEax) {
    if (rd<uint32_t>(self, 0x70) != 0x20u) return entryEax;
    wr<uint32_t>(self, 0x6C, rd<uint32_t>(self, 0x6C) & 0xFFFFFFFDu);
    return h2::vcall<uint32_t>(self, 180, 1u);
}

} // namespace h2::impl
