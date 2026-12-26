// ConstrainedParticleSystem::Save -- 0x004DF260 -- write the particle state to a save stream: three counted arrays (all fields are packed dwords at odd offsets).
//
//   uint32_t __thiscall ConstrainedParticleSystem_Save(ConstrainedParticleSystem* this, ZSaveGame* save);   // RET 4; AL = 1, bits 8..31 = see below (it was `bool`)
//
//   I(v) = 0x0042BDC0(save, v)      ZSaveGame::operator<<(int),    __thiscall, 1 stack arg (the VALUE), RET 4
//   F(p) = 0x0042BE80(save, p)      ZSaveGame::operator<<(float*), __thiscall, 1 stack arg (a POINTER to 12 bytes), RET 4
// 1. I(*(this+0x28));  n1 = *(this+0x28);  p = *(this+0x0F);   if (n1 > 0) { i = 0; do { F(p+0x0C); F(p); F(p+0x18); F(p+0x24); n1 = *(this+0x28); p += 0x34; ++i; } while (i < n1); }
// 2. I(*(this+0x2C));  n2 = *(this+0x2C);  q = *(this+0x13);   if (n2 > 0) { i = 0; do { I(*(q+8)); I(*(q)); I(*(q+4)); n2 = *(this+0x2C); q += 0x0C; ++i; } while (i < n2); }
// 3. I(*(this+0x30));  n3 = *(this+0x30);  r = *(this+0x17);   if (n3 > 0) { i = 0; do { I(*(r+8)); I(*(r)); I(*(r+4)); n3 = *(this+0x30); r += 0x0C; ++i; } while (i < n3); }
// return true;
// Every count is RE-READ from `this` after the calls of an iteration (it is the loop bound), the array pointers are read once per section, the by-value dwords *(q+..) are
// read right before their own call (so each call sees memory as the previous callee left it).
//
// EAX AT THE RET: the original ends `pop ebp ; mov al,1 ; pop ebx ; ret 4` -- only AL is written. Bits 8..31 are the EAX of the last instruction that wrote EAX before it: the
// section-3 count load (`mov eax,[edi+0x30]` before the test when n3 <= 0, or the reload at the end of the last iteration), i.e. EAX = (n3 & 0xFFFFFF00) | 1 with n3 = the LAST
// value read from this+0x30. No call result is involved (the reload follows the last call), so no thunk is needed. Returned as uint32_t, not bool.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_Save.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ConstrainedParticleSystem_Save(void* self, void* /*edx*/, void* save) {
    auto I = [&](uint32_t v) { h2::callThis<uint32_t>(0x0042BDC0, save, v); };
    auto F = [&](uint32_t p) { h2::callThis<uint32_t>(0x0042BE80, save, p); };
    auto at = [](uint32_t p) -> const void* { return reinterpret_cast<const void*>(static_cast<uintptr_t>(p)); };

    // section 1: particles (0x34 bytes each)
    I(rd<uint32_t>(self, 0x28));
    int32_t n = rd<int32_t>(self, 0x28);                       // mov eax,[edi+0x28]
    uint32_t p = rd<uint32_t>(self, 0x0F);                     // mov ebx,[edi+0xf]
    if (n > 0) {
        int32_t i = 0;
        do {
            F(p + 0x0Cu);
            F(p);
            F(p + 0x18u);
            F(p + 0x24u);
            n = rd<int32_t>(self, 0x28);
            p += 0x34u;
            ++i;
        } while (i < n);
    }
    // section 2: 12-byte records, three dwords written in the order +8, +0, +4
    I(rd<uint32_t>(self, 0x2C));
    n = rd<int32_t>(self, 0x2C);
    p = rd<uint32_t>(self, 0x13);
    if (n > 0) {
        int32_t i = 0;
        do {
            I(rd<uint32_t>(at(p), 8));
            I(rd<uint32_t>(at(p), 0));
            I(rd<uint32_t>(at(p), 4));
            n = rd<int32_t>(self, 0x2C);
            p += 0x0Cu;
            ++i;
        } while (i < n);
    }
    // section 3: 12-byte records, same shape
    I(rd<uint32_t>(self, 0x30));
    n = rd<int32_t>(self, 0x30);
    p = rd<uint32_t>(self, 0x17);
    if (n > 0) {
        int32_t i = 0;
        do {
            I(rd<uint32_t>(at(p), 8));
            I(rd<uint32_t>(at(p), 0));
            I(rd<uint32_t>(at(p), 4));
            n = rd<int32_t>(self, 0x30);
            p += 0x0Cu;
            ++i;
        } while (i < n);
    }
    return (static_cast<uint32_t>(n) & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
