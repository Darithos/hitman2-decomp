// ZMoveOnSpline vtable slot 5 -- 0x005920B0 -- save-game writer: write the object's fields to a ZSaveGame stream (`stream << field` through operator<< helpers).
//
//   uint32_t __thiscall ZMoveOnSpline_vf005(ZMoveOnSpline* this, ZStream* out);       // RET 4; AL = 0 / 1; bits 8..31: see EAX below
//
// Every `<<` callee is __thiscall on the STREAM (ECX = out, EDI in the original) with ONE stack argument (RET 4) and returns the stream (`mov eax,esi`): all write the full EAX.
// Each field is read from `this` immediately before its call (so a callee that changes `this` is seen by the later reads).
//
//   if (!(0x0043F0B0(this, out) & 0xFF)) return <EAX of 0x0043F0B0>;     // base writer (RET 4); early `ret 4`: its WHOLE EAX
//   0x00596F40([this+0x5C] /*ECX, a pointer, not checked*/, out);       // sub-object writer (RET 4)
//   out << [0xC4] (0x42BDC0);
//   out.vf[0x10/4 = slot 4](this+0xC8, 4);                              // raw write of 4 bytes; vtable pointer [out] read ONCE before the call
//   out << [0xCC] (0x42BDC0);  out << (uint8_t)[0xD0] (0x42BE00);  out << (uint8_t)[0xD1] (0x42BE00);   // byte fields zero-extended (`xor edx,edx; mov dl,..`)
//   out << [0xD2] << [0xD6] << [0xDA] << [0xDE]   (0x42BDC0 x4)        // dword fields at odd (packed) offsets
//   out << [0xE2] (0x42BFF0);  out << [0xE6] (0x42BFF0);
//   out << [0xEA] (0x42BDC0);
//   0x005CA9D0(this+0xEE /*ECX*/, out);                                // sub-object writer (RET 4)
//   out << [0x103] (0x42C0B0);  out << (this+0x107) (0x42BE80);  out << (this+0x113) (0x42BEC0);
//   out << [0x137] << [0x13B] << [0x13F] << [0x143]   (0x42BDC0 x4);   out << (this+0x147) (0x42BEC0);
//   out << [0x16B] (0x42C0B0);  out << [0x16F] (0x42C0B0);
//   out << [0x173] << [0x177] << [0x17B] << [0x17F] << [0x183] << [0x187] << [0x18B] << [0x18F] << [0x193] << [0xC0]   (0x42BDC0 x10)
//   return (r & 0xFFFFFF00) | 1;                                       // `mov al,1` after the last call: bits 8..31 = the result of that last 0x42BDC0 (= `out`)
// EAX AT THE RET: early path: the whole EAX of 0x0043F0B0 (its own paths all write EAX before `mov al`/ret: 0x43BBF0 returns after `mov al,1`, so in the game this path needs
// a stream whose AL is 0... never; reproduced regardless). Normal path: result of the final 0x0042BDC0 with AL = 1. Callee-EAX audit: all `<<` helpers end in `mov eax,esi`;
// 0x43F0B0 / 0x43BBF0 write EAX before every return; nothing needs a preload thunk, no entry-EAX dependence.
// NOT CHECKED BY THE LAB (assumptions): every callee is mocked (all are small/medium writers calling virtuals of the stream and, for 0x42C0B0/0x596F40, the engine object at
// [0x006A8C64]+0x98); the lab mocks also scribble random dwords into this+0xC0..0x19C between calls to prove the read-after-call order; [this+0x5C] is passed through unchecked.
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMoveOnSpline_vf005(void* self, void* /*edx*/, void* out) {
    const uint32_t s = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
    const uint32_t base = h2::callThis<uint32_t>(0x0043F0B0, self, s);
    if ((base & 0xFFu) == 0) return base;

    auto fld = [&](uintptr_t off) { return h2::rd<uint32_t>(self, off); };
    auto fb = [&](uintptr_t off) { return static_cast<uint32_t>(h2::rd<uint8_t>(self, off)); };
    auto ptr = [&](uintptr_t off) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(static_cast<const uint8_t*>(self) + off)); };
    auto put = [&](uintptr_t fn, uint32_t v) { return h2::callThis<uint32_t>(fn, out, v); };

    h2::callThis<uint32_t>(0x00596F40, h2::rdp(self, 0x5C), s);
    put(0x0042BDC0, fld(0xC4));
    h2::vcall<uint32_t>(out, 4, ptr(0xC8), 4u);
    put(0x0042BDC0, fld(0xCC));
    put(0x0042BE00, fb(0xD0));
    put(0x0042BE00, fb(0xD1));
    put(0x0042BDC0, fld(0xD2));
    put(0x0042BDC0, fld(0xD6));
    put(0x0042BDC0, fld(0xDA));
    put(0x0042BDC0, fld(0xDE));
    put(0x0042BFF0, fld(0xE2));
    put(0x0042BFF0, fld(0xE6));
    put(0x0042BDC0, fld(0xEA));
    h2::callThis<uint32_t>(0x005CA9D0, static_cast<const uint8_t*>(self) + 0xEE, s);
    put(0x0042C0B0, fld(0x103));
    put(0x0042BE80, ptr(0x107));
    put(0x0042BEC0, ptr(0x113));
    put(0x0042BDC0, fld(0x137));
    put(0x0042BDC0, fld(0x13B));
    put(0x0042BDC0, fld(0x13F));
    put(0x0042BDC0, fld(0x143));
    put(0x0042BEC0, ptr(0x147));
    put(0x0042C0B0, fld(0x16B));
    put(0x0042C0B0, fld(0x16F));
    put(0x0042BDC0, fld(0x173));
    put(0x0042BDC0, fld(0x177));
    put(0x0042BDC0, fld(0x17B));
    put(0x0042BDC0, fld(0x17F));
    put(0x0042BDC0, fld(0x183));
    put(0x0042BDC0, fld(0x187));
    put(0x0042BDC0, fld(0x18B));
    put(0x0042BDC0, fld(0x18F));
    put(0x0042BDC0, fld(0x193));
    const uint32_t last = put(0x0042BDC0, fld(0xC0));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
