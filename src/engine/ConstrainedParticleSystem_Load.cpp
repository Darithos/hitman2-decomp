// ConstrainedParticleSystem::Load -- 0x004DF350 -- read the particle state from a load stream: three counted arrays (counterpart of ConstrainedParticleSystem::Save, 0x004DF260).
//
//   uint32_t __thiscall ConstrainedParticleSystem_Load(ConstrainedParticleSystem* this, ZLoadGame* load);   // RET 4; AL = 1, bits 8..31 = see below (it was `bool`)
//
//   RI(p) = 0x0042BDE0(load, p)     ZLoadGame::operator>>(int*),   __thiscall, 1 stack arg (a POINTER; writes 4 bytes), RET 4
//   RF(p) = 0x0042BEA0(load, p)     ZLoadGame::operator>>(float*), __thiscall, 1 stack arg (a POINTER; writes 12 bytes), RET 4
// 1. RI(this+0x28);  [count AND array pointer are read AFTER the call]  c1 = *(this+0x28);  p = *(this+0x0F);
//      if (c1 > 0) { i = 0; do { RF(p+0x0C); RF(p); RF(p+0x18); RF(p+0x24); c = *(this+0x28); p += 0x34; ++i; } while (i < c); }        (the bound is re-read after the calls)
// 2. RI(this+0x2C);  c = *(this+0x2C);  q = *(this+0x13);
//      if (c > 0) { i = 0; do { RI(q+8); RI(q); RI(q+4); c = *(this+0x2C); q += 0x0C; ++i; } while (i < c); }
// 3. RI(this+0x30);  r = *(this+0x17);  c = *(this+0x30);
//      if (c > 0) { i = 0; do { RI(r+8); RI(r); RI(r+4); c = *(this+0x30); r += 0x0C; ++i; } while (i < c); }
// return true;
// (The loops are rotated like the original: the loop-1 and loop-2 counters live in a stack slot / the loop bound is compared after `inc`; the semantics are the same `do/while (i < c)`.)
//
// EAX AT THE RET: the original ends `pop ebp ; mov al,1 ; pop ebx ; ret 4` -- only AL is written. Bits 8..31 are the EAX of the last instruction that wrote EAX before it: the
// section-3 count load (`mov eax,[ebp]` right after the section-3 array pointer when c <= 0, or the reload at the end of the last iteration), i.e. EAX = (c3 & 0xFFFFFF00) | 1 with
// c3 = the LAST value read from this+0x30. No call result is involved (the reload follows the last call), so no thunk is needed. Returned as uint32_t, not bool.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_Load.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ConstrainedParticleSystem_Load(void* self, void* /*edx*/, void* load) {
    auto self8 = [&](uint32_t off) { return static_cast<uint8_t*>(self) + off; };
    auto RI = [&](uint32_t p) { h2::callThis<uint32_t>(0x0042BDE0, load, p); };
    auto RF = [&](uint32_t p) { h2::callThis<uint32_t>(0x0042BEA0, load, p); };
    auto addr = [](const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); };

    // section 1: particles (0x34 bytes each)
    RI(addr(self8(0x28)));
    int32_t c = rd<int32_t>(self, 0x28);                         // cmp dword ptr [ebp],0   (after the call)
    uint32_t p = rd<uint32_t>(self, 0x0F);                       // mov edi,[ebx+0xf]
    if (c > 0) {
        int32_t i = 0;
        do {
            RF(p + 0x0Cu);
            RF(p);
            RF(p + 0x18u);
            RF(p + 0x24u);
            c = rd<int32_t>(self, 0x28);                         // mov ecx,[ebp]
            p += 0x34u;
            ++i;
        } while (i < c);
    }
    // section 2: 12-byte records, three dwords read in the order +8, +0, +4
    RI(addr(self8(0x2C)));
    c = rd<int32_t>(self, 0x2C);
    p = rd<uint32_t>(self, 0x13);
    if (c > 0) {
        int32_t i = 0;
        do {
            RI(p + 0x08u);
            RI(p);
            RI(p + 0x04u);
            c = rd<int32_t>(self, 0x2C);
            p += 0x0Cu;
            ++i;
        } while (i < c);
    }
    // section 3: 12-byte records, same shape
    RI(addr(self8(0x30)));
    p = rd<uint32_t>(self, 0x17);                                // mov edi,[ebx+0x17]
    c = rd<int32_t>(self, 0x30);                                 // mov eax,[ebp]
    if (c > 0) {
        int32_t i = 0;
        do {
            RI(p + 0x08u);
            RI(p);
            RI(p + 0x04u);
            c = rd<int32_t>(self, 0x30);
            p += 0x0Cu;
            ++i;
        } while (i < c);
    }
    return (static_cast<uint32_t>(c) & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
