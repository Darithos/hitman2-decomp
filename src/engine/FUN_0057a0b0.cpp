// FUN_0057a0b0 -- 0x0057A0B0 -- scriptfactory.cpp: save (serialize) an object to a save-game stream: the base part first, then its fields through the stream's
// operator<< family.
//
//   uint32_t __thiscall FUN_0057a0b0(void* this, void* a1, uint32_t a2);   // RET 8; ECX = this; EAX = the result of the LAST 0x0042BDC0 call (the stream)
//
//   0x005DE790(this, a1, a2) (base save, thiscall, RET 8);
//   s = [a1+0x15] (the stream);  sys = [0x006A8C64] (g_pSysInterface, read twice);
//   r1 = 0x00424310([sys+0x98], [this+0x7D]); r2 = 0x00424310([sys+0x98], [this+0x81]);      // thiscall, 1 arg, RET 4 (tail jmp 0x004283E0, writes EAX)
//   s << byte [this+0xC] << byte [this+0xD]  (0x0042BE00) << this+0xE << this+0x1A (0x0042BE80) << this+0x26 << this+0x4A (0x0042BEC0);
//   s << [this+0x6E] << [this+0x72]  (0x0042BDC0);  s << byte [this+0x76] << byte [this+0x77] << byte [this+0x78] (0x0042BE00);
//   s << [this+0x79]; s << r1; s << r2;  s << [this+0x85] << [this+0x89];  s << [this+0xA9] << [this+0xAD];  return s << [this+0xB1] << [this+0xB5] << [this+0xB9];
//
// Written as C++. Every operator<< (0x0042BE00 / BE80 / BEC0 / BDC0) is a direct __thiscall with ONE stack argument and RET 4 that returns its ECX (the stream) in
// all of EAX; a chain `a << x << y` feeds each result into the next call's ECX. The original pushes all arguments of a chain before its first call (MSVC's
// chained-call shape: the first call pops the LAST push): every push is consumed, in order, by the next call of its own chain, and no push survives to a later
// chain or the epilogue (these direct callees have a fixed RET 4), so the calls are written one by one with the same arguments and receivers; the callees take
// the address of their own argument slot only to read the value back. The byte fields are zero-extended to a dword as the original does (`xor ; mov al`).
// Verified in the function lab (tests/lab/FUN_0057a0b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0057a0b0(void* self, void* /*edx*/, void* a1, uint32_t a2) {
    auto P = [](uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); };
    auto B = [&](uint32_t off) { return static_cast<uint32_t>(h2::rd<uint8_t>(self, off)); };
    auto D = [&](uint32_t off) { return h2::rd<uint32_t>(self, off); };
    auto A = [&](uint32_t off) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + off; };
    h2::callThis<uint32_t>(0x005DE790, self, a1, a2);
    const uint32_t f7d = D(0x7D);
    void* const s = P(h2::rd<uint32_t>(a1, 0x15));
    const uint32_t r1 = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), f7d);
    const uint32_t r2 = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), D(0x81));
    uint32_t r;
    r = h2::callThis<uint32_t>(0x0042BE00, s, B(0xC));
    r = h2::callThis<uint32_t>(0x0042BE00, P(r), B(0xD));
    r = h2::callThis<uint32_t>(0x0042BE80, P(r), A(0xE));
    r = h2::callThis<uint32_t>(0x0042BE80, P(r), A(0x1A));
    r = h2::callThis<uint32_t>(0x0042BEC0, P(r), A(0x26));
    h2::callThis<uint32_t>(0x0042BEC0, P(r), A(0x4A));
    r = h2::callThis<uint32_t>(0x0042BDC0, s, D(0x6E));
    h2::callThis<uint32_t>(0x0042BDC0, P(r), D(0x72));
    r = h2::callThis<uint32_t>(0x0042BE00, s, B(0x76));
    r = h2::callThis<uint32_t>(0x0042BE00, P(r), B(0x77));
    h2::callThis<uint32_t>(0x0042BE00, P(r), B(0x78));
    h2::callThis<uint32_t>(0x0042BDC0, s, D(0x79));
    h2::callThis<uint32_t>(0x0042BDC0, s, r1);
    h2::callThis<uint32_t>(0x0042BDC0, s, r2);
    r = h2::callThis<uint32_t>(0x0042BDC0, s, D(0x85));
    h2::callThis<uint32_t>(0x0042BDC0, P(r), D(0x89));
    r = h2::callThis<uint32_t>(0x0042BDC0, s, D(0xA9));
    h2::callThis<uint32_t>(0x0042BDC0, P(r), D(0xAD));
    r = h2::callThis<uint32_t>(0x0042BDC0, s, D(0xB1));
    r = h2::callThis<uint32_t>(0x0042BDC0, P(r), D(0xB5));
    return h2::callThis<uint32_t>(0x0042BDC0, P(r), D(0xB9));
}

} // namespace h2::impl
