// ZActor::vf338 -- 0x00464900 -- vf193(1); if this->0x574 is set: fetch two vectors (vf33), adjust (vf362), fetch again (vf32) and keep one dword of the first
// vector in this->0x64F / 0x653 together with the float -1.0 at 0x657.
//
//   uint32_t __thiscall ZActor_vf338(ZActor* this);                                                   // RET; EAX: 0 on the early exit (the flag), else a[1] (the dword just stored)
//
// (It was `void` until 2026-10-11: the original leaves a full-dword value in EAX and ZActor_vf048 returns it, so a hooked void version handed that caller junk.)
// this.vf193(1);  if (!this->0x574) return 0;
// uint32_t a[3], b[9];  this.vf33(&b, &a);  this.vf362(&a, 1);  this.vf32(&b, &a);                    // a: 12-byte vector, b: 36-byte 3x3 matrix, locals of the original (only their addresses are passed)
// this->0x64F = a[1];  this->0x653 = a[1];  this->0x657 = -1.0f;
// Verified in the function lab (tests/lab/ZActor_vf338.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_vf338(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(self, 193, 1u);                                     // result overwritten: MOV EAX,[ESI+0x574] follows
    if (rd<uint32_t>(self, 0x574) == 0) return 0u;                          // EAX = the flag that was just loaded = 0
    // The original keeps both in one 48-byte frame: a at +0 (12 bytes), b at +0xC up to the frame's end. ZActor::vf33 copies a whole matrix (9 dwords)
    // into its first argument, so b MUST hold 36 bytes: with b[3] the real callee ran over the stack cookie (0xC0000409 when a door was opened).
    uint32_t frame[12];
    uint32_t* const a = &frame[0];
    uint32_t* const b = &frame[3];
    h2::vcall<void>(self, 33, b, a);
    h2::vcall<void>(self, 362, a, 1u);
    h2::vcall<void>(self, 32, b, a);
    const uint32_t v = a[1];
    wr<uint32_t>(self, 0x64F, v);
    wr<uint32_t>(self, 0x653, v);
    wr<float>(self, 0x657, -1.0f);
    return v;                                                               // MOV EDX,[a+4]; MOV EAX,EDX ... the stores do not touch EAX
}

} // namespace h2::impl
