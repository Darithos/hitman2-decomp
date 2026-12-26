// ZBloodStains constructor -- 0x0044DD40. Runs the base constructor 0x0044BFB0 with the three arguments, then sets the vtable, clears a 0x20-dword array and links six pointers
// into it (every one into this object), and sets three counters. Returns `this`.
//
//   ZBloodStains* __thiscall ZBloodStains_ctor(ZBloodStains* this, uint32_t a, uint32_t b, uint32_t c);      // RET 0xC; EAX = this (mov eax,esi) on the only path
//
//   0x0044BFB0(this, a, b, c)       __thiscall, RET 0xC (pushed c, b, a); its result is ignored (EAX is overwritten by `xor eax,eax`)
//   this[0x00] = 0x00645678                                    // ZBloodStains vftable
//   memset(this+0x58, 0, 0x80)                                 // `xor eax,eax; mov ecx,0x20; rep stosd` from this+0x58 (forward, no overlap with the stores below)
//   this[0x278] = 0
//   this[0x40] = this+0x58;  this[0x44] = this+0xD8;  this[0x48] = this+0xF8;  this[0x4C] = this+0x178;  this[0x50] = this+0x1F8;  this[0x54] = this+0x278
//   this[0x1C] = 0x20;  this[0x20] = 1;  this[0x18] = 0x18
//
// EAX AT THE RET: `mov eax,esi` = this, a full write on the only path: never the base constructor's EAX. No EH frame (the original has none; nothing to emulate).
// The base constructor 0x0044BFB0 is mocked in the lab (it is a long chain of its own); the mock dirties the object so the test proves the stores come AFTER the call.
// Unchecked by the lab: that the real base constructor keeps ESI/EDI (the original saves/restores EDI and holds `this` in ESI across the call: callee-saved registers are the callee's
// obligation under the MSVC ABI, an ordinary C++ call here relies on the same).
// Verified in the function lab (tests/lab/ZBloodStains_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZBloodStains_ctor(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c) {
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::callThis<uint32_t>(0x0044BFB0, self, a, b, c);
    wr<uint32_t>(self, 0x00, 0x00645678u);
    for (unsigned i = 0; i < 0x20u; ++i) wr<uint32_t>(self, 0x58u + 4u * i, 0u);
    wr<uint32_t>(self, 0x278, 0u);
    wr<uint32_t>(self, 0x40, base + 0x58u);
    wr<uint32_t>(self, 0x44, base + 0xD8u);
    wr<uint32_t>(self, 0x48, base + 0xF8u);
    wr<uint32_t>(self, 0x4C, base + 0x178u);
    wr<uint32_t>(self, 0x50, base + 0x1F8u);
    wr<uint32_t>(self, 0x54, base + 0x278u);
    wr<uint32_t>(self, 0x1C, 0x20u);
    wr<uint32_t>(self, 0x20, 1u);
    wr<uint32_t>(self, 0x18, 0x18u);
    return base;
}

} // namespace h2::impl
