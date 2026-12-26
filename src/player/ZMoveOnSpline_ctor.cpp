// ZMoveOnSpline constructor -- 0x00591E50 -- construct a ZMoveOnSpline in place (base ctor, defaults, six localised ids, three allocated helper objects).
//
//   ZMoveOnSpline* __thiscall ZMoveOnSpline_ctor(ZMoveOnSpline* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12; EAX = this
//
// 0x0043EFB0(this, a1, a2, a3);                          // base constructor (__thiscall, 3 stack args)
// [0xEE]=0; [this]=0x65E010 (vtable); [0xC0]=[0xD2]=[0xDA]=[0xD6]=0; [0xCC]=1000.0f (0x447A0000); [0xD0]=[0xD1]=1 (bytes); [0xC8]=1;
// six lookups through E = [[0x006A8C64]+0x98] (re-read each time): E.0x004206E0(str, 0, 0x6963CC, line) stored as WORDS: [0x197] (0x6963BC,0x24) [0x199] (0x6963A8,0x25) [0x19B] (0x686740,0x26)
//   [0x19D] (0x6884B8,0x27) [0x19F] (0x6884A4,0x28) [0x1A1] (0x696398,0x29);
// [0xEA]=[0xDE]=[0x17B]=[0x187]=[0x18B]=[0x18F]=[0x193]=[0x16B]=[0x16F]=0; [0x173]=-1.0f (0xBF800000); [0x103]=0;
// p = alloc(0x6B) (0x004DFA10, __cdecl); [0x5C] = p ? 0x00596E90(p) : 0;  p = alloc(0xAC); [0xE2] = p ? 0x005AE590(p) : 0;  p = alloc(0x1C); [0xE6] = p ? 0x005ADE50(p, 0x20, 4) : 0;
// (the three helper ctors return their ECX; the stored value is their EAX unchanged.)  return this.
// The original also links an SEH frame (handler 0x637CB9) into FS:[0]; not observable unless a callee throws, so not reproduced.
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZMoveOnSpline_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint16_t ZMoveOnSpline_ctor_lookup(uint32_t str, uint32_t line) {
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, eng, str, 0u, 0x006963CCu, line));
}
} // namespace

void* __fastcall ZMoveOnSpline_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0043EFB0, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0xEE, 0);
    h2::wr<uint32_t>(self, 0, 0x0065E010u);
    h2::wr<uint32_t>(self, 0xC0, 0);
    h2::wr<uint32_t>(self, 0xD2, 0);
    h2::wr<uint32_t>(self, 0xDA, 0);
    h2::wr<uint32_t>(self, 0xD6, 0);
    h2::wr<uint32_t>(self, 0xCC, 0x447A0000u);
    h2::wr<uint8_t>(self, 0xD0, 1);
    h2::wr<uint8_t>(self, 0xD1, 1);
    h2::wr<uint32_t>(self, 0xC8, 1);
    h2::wr<uint16_t>(self, 0x197, ZMoveOnSpline_ctor_lookup(0x006963BCu, 0x24u));
    h2::wr<uint16_t>(self, 0x199, ZMoveOnSpline_ctor_lookup(0x006963A8u, 0x25u));
    h2::wr<uint16_t>(self, 0x19B, ZMoveOnSpline_ctor_lookup(0x00686740u, 0x26u));
    h2::wr<uint16_t>(self, 0x19D, ZMoveOnSpline_ctor_lookup(0x006884B8u, 0x27u));
    h2::wr<uint16_t>(self, 0x19F, ZMoveOnSpline_ctor_lookup(0x006884A4u, 0x28u));
    h2::wr<uint16_t>(self, 0x1A1, ZMoveOnSpline_ctor_lookup(0x00696398u, 0x29u));
    h2::wr<uint32_t>(self, 0xEA, 0);
    h2::wr<uint32_t>(self, 0xDE, 0);
    h2::wr<uint32_t>(self, 0x17B, 0);
    h2::wr<uint32_t>(self, 0x187, 0);
    h2::wr<uint32_t>(self, 0x18B, 0);
    h2::wr<uint32_t>(self, 0x18F, 0);
    h2::wr<uint32_t>(self, 0x193, 0);
    h2::wr<uint32_t>(self, 0x16B, 0);
    h2::wr<uint32_t>(self, 0x16F, 0);
    h2::wr<uint32_t>(self, 0x173, 0xBF800000u);
    h2::wr<uint32_t>(self, 0x103, 0);
    void* p = h2::callCdecl<void*>(0x004DFA10, 0x6Bu);
    uint32_t r = 0;
    if (p) r = h2::callThis<uint32_t>(0x00596E90, p);
    h2::wr<uint32_t>(self, 0x5C, r);
    p = h2::callCdecl<void*>(0x004DFA10, 0xACu);
    r = 0;
    if (p) r = h2::callThis<uint32_t>(0x005AE590, p);
    h2::wr<uint32_t>(self, 0xE2, r);
    p = h2::callCdecl<void*>(0x004DFA10, 0x1Cu);
    r = 0;
    if (p) r = h2::callThis<uint32_t>(0x005ADE50, p, 0x20u, 4u);
    h2::wr<uint32_t>(self, 0xE6, r);
    return self;
}

} // namespace h2::impl
