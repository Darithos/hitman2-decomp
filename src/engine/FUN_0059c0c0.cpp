// FUN_0059c0c0 -- 0x0059C0C0 -- timeslicing.h: build four small query objects on the stack (a box from a triple of 16-bit cell indices, and three 2-value objects from the same two arguments) and hand them to 0x0059B8E0.
//
//   uint32_t __thiscall FUN_0059c0c0(void* this, uint32_t a1, const uint16_t* a2, uint32_t a3);   // RET 0xC; EAX = the result of 0x0059B8E0 (the last call, returned in full)
//
//   w = {a2[0], a2[1], a2[2]} (zero-extended words);  Q = {w0, w1, w2};  P = {w0+1, w1+1, w2+1};                    // two 12-byte dword triples in the original's frame
//   R = 0x0059C020(R, Q, P)            // __thiscall, 2 stack args (pointers to Q, P), RET 8: constructs a 0x1C-byte object at R (vtable 0x0065E8C4, Q, P)
//   S = 0x0059C2E0(S, a1, a3)          // __thiscall, 2 stack args (values), RET 8: 12-byte object (vtable 0x0065E8C8, a1, a3)
//   T = 0x0059C360(T, a1, a3)          // same, vtable 0x0065E8CC
//   U = 0x0059C3F0(U, a1, a3)          // same, vtable 0x0065E8D0
//   return 0x0059B8E0(this, R, S, T, U, 1);                // __thiscall, 5 stack args, RET 0x14
//
// Frame (the original's `sub esp,0x58`, offsets from the frame base F): P at F+0x00, Q at F+0x0C, U at F+0x18, T at F+0x24, S at F+0x30, R at F+0x3C (0x1C bytes up to the return address): the same
// 0x58-byte frame is reproduced as a local array (R2). a2 is read before a1 / a3 are touched (they are only passed along). The ctor-like callees are mocked in the lab and write their whole object.
// Callee-EAX: 0x0059B8E0 (a thunk to 0x0059B3E0, itself returning EAX = the sum / 0 / the value of 0x0059B230 on every path) writes all of EAX, so the plain call result is returned.
// Verified in the function lab (tests/lab/FUN_0059c0c0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059c0c0(void* self, void* /*edx*/, uint32_t a1, const void* a2, uint32_t a3) {
    alignas(4) uint8_t frame[0x58];
    const uint32_t w0 = h2::rd<uint16_t>(a2, 0);
    const uint32_t w1 = h2::rd<uint16_t>(a2, 2);
    const uint32_t w2 = h2::rd<uint16_t>(a2, 4);
    uint8_t* const P = frame + 0x00;
    uint8_t* const Q = frame + 0x0C;
    uint8_t* const U = frame + 0x18;
    uint8_t* const T = frame + 0x24;
    uint8_t* const S = frame + 0x30;
    uint8_t* const R = frame + 0x3C;
    h2::wr<uint32_t>(Q, 0, w0);
    h2::wr<uint32_t>(Q, 4, w1);
    h2::wr<uint32_t>(Q, 8, w2);
    h2::wr<uint32_t>(P, 0, w0 + 1u);
    h2::wr<uint32_t>(P, 4, w1 + 1u);
    h2::wr<uint32_t>(P, 8, w2 + 1u);
    auto A = [](const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); };
    h2::callThis<uint32_t>(0x0059C020, R, A(Q), A(P));
    h2::callThis<uint32_t>(0x0059C2E0, S, a1, a3);
    h2::callThis<uint32_t>(0x0059C360, T, a1, a3);
    h2::callThis<uint32_t>(0x0059C3F0, U, a1, a3);
    return h2::callThis<uint32_t>(0x0059B8E0, self, A(R), A(S), A(T), A(U), 1u);
}

} // namespace h2::impl
