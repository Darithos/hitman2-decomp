// ZBoid::vf207 -- 0x004F7190 -- query a sub-object (vf33), re-set it with three values (vf32) and keep the resulting vector in this+0x137 / +0x13B / +0x13F.
//
//   uint32_t __thiscall ZBoid_vf207(ZBoid* this, uint32_t a1, uint32_t a2, uint32_t a3);               // RET 0xC; EAX = A[0] as left by vf32 (callers use it)
//
// h = this->0x12B (unaligned pointer);  uint32_t A[3], B[9];                                           // 12- and 36-byte locals of the original; only their addresses are passed
// h.vf33(&B, &A);  A = {a1, a2, a3};  h = this->0x12B;  h.vf32(&B, &A);
// this->0x137 = A[0];  this->0x13B = A[1];  this->0x13F = A[2];                                        // A as left by vf32
// EAX: the original loads A[0] into EAX (then A[1] into ECX, A[2] into EDX) for those three stores and returns, so it returns A[0] after vf32
// (not a stack argument, as the audit hint suggested: it is the local A[0] after the call). Compared by value in the lab.
// Verified in the function lab (tests/lab/ZBoid_vf207.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBoid_vf207(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint32_t A[3];
    uint32_t B[9];
    h2::vcall<void>(rdp(self, 0x12B), 33, &B[0], &A[0]);
    A[0] = a1;
    A[1] = a2;
    A[2] = a3;
    h2::vcall<void>(rdp(self, 0x12B), 32, &B[0], &A[0]);
    const uint32_t r = A[0];
    wr<uint32_t>(self, 0x137, r);
    wr<uint32_t>(self, 0x13B, A[1]);
    wr<uint32_t>(self, 0x13F, A[2]);
    return r;
}

} // namespace h2::impl
