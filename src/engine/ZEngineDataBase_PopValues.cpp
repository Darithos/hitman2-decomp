// ZEngineDataBase::PopValues -- 0x00422F80 -- leave the current scene: notify the engine objects and restore every saved value of the NewScene record a1 into this and into the system interface.
//
//   uint32_t __thiscall ZEngineDataBase_PopValues(ZEngineDataBase* this, NewScene* a1);       // RET 4; EAX = a1[0x1138/4] (the last value loaded into EAX: the dword at a1+0x1138)
//
//   this[0x5D0F]--;  (unaligned dword RMW)
//   sys.vf4();  0x00420070(this);                                                     // sys = [0x006A8C64] (re-read before every use below, like the original)
//   if (sys[0x189C]) .vf6();  if ([0x006A8C7C]) .vf6();  if (sys[0x18A0]) .vf6();      // slot 6 (+0x18), no args
//   sys.vf3();  0x00422E20(this);  [0x006A8C60].vf39();                                // +0x0C, thiscall, +0x9C   (the third global pointer is NOT null-checked)
//   this[0x40] = a1[0x1148]; this[0x1C47] = a1[0x1144]; this[0xAD8] = a1[0x84]; this[0xBB3] = a1[0x1150]; this[0xAE8] = a1[0x1154]; this[4] = a1[0x114C];      // byte offsets
//   if (sys[0x170C]) { if (a1[0x110] == 0) { m = 0x004DFA10(0x2C); a1[0x110] = m ? 0x005AF5A0(m, 8, 0) : 0; }  sys[0x170C].vf30(a1[0x110]); }       // +0x78, 1 arg; sys re-read
//   else if (a1[0x110]) a1[0x110].vf0(1);                                              // +0, 1 arg (deleting destructor)
//   copy 0x20 dwords a1+0x8C -> this+0x44;  0x402 dwords a1+0x11C -> this+0xC37;  this[0x1C3F] = a1[0x1124];                    // rep movsd, forward
//   if (a1[0x80]) [0x006A8C60][4] = a1[0x80];
//   if (&sys[0x38] != &a1[0x112C]) sys[0x38] = a1[0x112C];  if (&sys[0x3C] != &a1[0x1130]) sys[0x3C] = a1[0x1130];  sys.vf59();       // +0xEC; sys re-read after each store
//   if (&sys[0x28] != &a1[0x1134]) sys[0x28] = a1[0x1134];
//   eax = a1[0x1138]; sys[0x1704] = eax; this[0xC4] = a1[0x1158];  return eax;
//
// Callee-EAX: the virtual calls' results are unused (every later path overwrites EAX); 0x005AF5A0 writes EAX = this on every path. The SEH frame is not reproduced.
// UNCHECKED by the lab: the RET counts of the virtual slots (assumed to pop exactly the pushed arguments) and the thiscall shape of 0x00422E20 / 0x00420070 (no stack args, from .calls.txt).
// Globals read: 0x006A8C64, 0x006A8C60, 0x006A8C7C (pointers). Verified in the function lab (tests/lab/ZEngineDataBase_PopValues.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline void CopyDwords(void* dst, uintptr_t doff, const void* src, uintptr_t soff, uint32_t n) {     // rep movsd (forward, dword by dword)
    for (uint32_t k = 0; k < n; ++k) h2::wr<uint32_t>(dst, doff + 4u * k, h2::rd<uint32_t>(src, soff + 4u * k));
}
} // namespace

uint32_t __fastcall ZEngineDataBase_PopValues(void* self, void* /*edx*/, void* a1) {
    h2::wr<uint32_t>(self, 0x5D0F, h2::rd<uint32_t>(self, 0x5D0F) - 1u);
    h2::vcall<uint32_t>(h2::gp(0x006A8C64), 4);
    h2::callThis<uint32_t>(0x00420070, self);
    if (void* const o = h2::rdp(h2::gp(0x006A8C64), 0x189C)) h2::vcall<uint32_t>(o, 6);
    if (void* const o = h2::gp(0x006A8C7C)) h2::vcall<uint32_t>(o, 6);
    if (void* const o = h2::rdp(h2::gp(0x006A8C64), 0x18A0)) h2::vcall<uint32_t>(o, 6);
    h2::vcall<uint32_t>(h2::gp(0x006A8C64), 3);
    h2::callThis<uint32_t>(0x00422E20, self);
    h2::vcall<uint32_t>(h2::gp(0x006A8C60), 39);
    h2::wr<uint32_t>(self, 0x40, h2::rd<uint32_t>(a1, 0x1148));
    h2::wr<uint32_t>(self, 0x1C47, h2::rd<uint32_t>(a1, 0x1144));
    h2::wr<uint32_t>(self, 0xAD8, h2::rd<uint32_t>(a1, 0x84));
    h2::wr<uint32_t>(self, 0xBB3, h2::rd<uint32_t>(a1, 0x1150));
    h2::wr<uint32_t>(self, 0xAE8, h2::rd<uint32_t>(a1, 0x1154));
    h2::wr<uint32_t>(self, 4, h2::rd<uint32_t>(a1, 0x114C));
    if (h2::rdp(h2::gp(0x006A8C64), 0x170C) != nullptr) {
        if (h2::rd<uint32_t>(a1, 0x110) == 0) {
            const uint32_t m = h2::callCdecl<uint32_t>(0x004DFA10, 0x2Cu);
            uint32_t r = 0;
            if (m != 0) r = h2::callThis<uint32_t>(0x005AF5A0, P(m), 8u, 0u);
            h2::wr<uint32_t>(a1, 0x110, r);
        }
        void* const o = h2::rdp(h2::gp(0x006A8C64), 0x170C);
        h2::vcall<uint32_t>(o, 30, h2::rd<uint32_t>(a1, 0x110));
    } else if (void* const o = h2::rdp(a1, 0x110)) {
        h2::vcall<uint32_t>(o, 0, 1u);
    }
    CopyDwords(self, 0x44, a1, 0x8C, 0x20);
    CopyDwords(self, 0xC37, a1, 0x11C, 0x402);
    h2::wr<uint32_t>(self, 0x1C3F, h2::rd<uint32_t>(a1, 0x1124));
    if (const uint32_t v = h2::rd<uint32_t>(a1, 0x80)) h2::wr<uint32_t>(h2::gp(0x006A8C60), 4, v);
    {
        uint8_t* sys = static_cast<uint8_t*>(h2::gp(0x006A8C64));
        if (sys + 0x38 != static_cast<uint8_t*>(a1) + 0x112C) {
            h2::wr<uint32_t>(sys, 0x38, h2::rd<uint32_t>(a1, 0x112C));
            sys = static_cast<uint8_t*>(h2::gp(0x006A8C64));
        }
        if (sys + 0x3C != static_cast<uint8_t*>(a1) + 0x1130) {
            h2::wr<uint32_t>(sys, 0x3C, h2::rd<uint32_t>(a1, 0x1130));
            sys = static_cast<uint8_t*>(h2::gp(0x006A8C64));
        }
        h2::vcall<uint32_t>(sys, 59);
    }
    {
        uint8_t* const sys = static_cast<uint8_t*>(h2::gp(0x006A8C64));
        if (sys + 0x28 != static_cast<uint8_t*>(a1) + 0x1134) h2::wr<uint32_t>(sys, 0x28, h2::rd<uint32_t>(a1, 0x1134));
    }
    const uint32_t eax = h2::rd<uint32_t>(a1, 0x1138);
    h2::wr<uint32_t>(h2::gp(0x006A8C64), 0x1704, eax);
    h2::wr<uint32_t>(self, 0xC4, h2::rd<uint32_t>(a1, 0x1158));
    return eax;
}

} // namespace h2::impl
