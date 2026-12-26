// ZHM2SniperCamera constructor -- 0x004F3340 -- ZCAMERA base constructor, field defaults, the Sniper vtable and a pointer to a global stored at +0x0C, a default 16-byte vec4
// {0,0,1.0,1.0} handed to ZCAMERA vf136.
//
//   ZHM2SniperCamera* __thiscall ZHM2SniperCamera_ctor(ZHM2SniperCamera* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12; EAX = this
//
//   callThis(0x0042FED0, this, a1, a2, a3);                      // ZCAMERA base constructor (RET 12, result ignored)
//   [0x1BA] = 0;  [0x1BE] = 0;  [0x1C7] = 0 (unaligned dword);
//   [0x00] = 0x006548C8;  [0x0C] = 0x006AEF7C (the ADDRESS of a global, stored as a value);       // both BEFORE the call below
//   float v[4] = {0, 0, 1.0f, 1.0f};  callThis(0x00430BA0, this, v);   // ZCAMERA vf136 (RET 4); v is a 16-byte local (the original has exactly 16 bytes of room before its SEH record)
//   [0x44] |= 0x90000 (read AFTER the call: it may change the field);  [0x1E0] = [0x1E4] = [0x1E8] = [0x1F0] = 0;  byte [0x1C2] = 0;  byte [0x224] = 0;  [0x2C] = 5;
//   return this;
// EAX AT THE RET: `mov eax,esi` -- the object pointer (single ret, no jump into the tail). Callee-EAX: no callee result reaches EAX.
// Globals: none accessed; 0x006AEF7C is only stored as an address (h2::gaddr).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZHM2SniperCamera_ctor.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZHM2SniperCamera_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0042FED0, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0x1BA, 0u);
    h2::wr<uint32_t>(self, 0x1BE, 0u);
    h2::wr<uint32_t>(self, 0x1C7, 0u);
    h2::wr<uint32_t>(self, 0x00, 0x006548C8u);
    h2::wr<uint32_t>(self, 0x0C, A(h2::gaddr(0x006AEF7C)));
    uint32_t v[4] = {0u, 0u, 0x3F800000u, 0x3F800000u};
    h2::callThis<uint32_t>(0x00430BA0, self, static_cast<const void*>(v));
    const uint32_t flags = h2::rd<uint32_t>(self, 0x44);
    h2::wr<uint32_t>(self, 0x44, flags | 0x90000u);
    h2::wr<uint32_t>(self, 0x1E0, 0u);
    h2::wr<uint32_t>(self, 0x1E4, 0u);
    h2::wr<uint32_t>(self, 0x1E8, 0u);
    h2::wr<uint32_t>(self, 0x1F0, 0u);
    h2::wr<uint8_t>(self, 0x1C2, 0u);
    h2::wr<uint8_t>(self, 0x224, 0u);
    h2::wr<uint32_t>(self, 0x2C, 5u);
    return A(self);
}

} // namespace h2::impl
