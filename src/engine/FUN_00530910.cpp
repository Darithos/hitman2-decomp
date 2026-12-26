// FUN_00530910 -- 0x00530910 -- briefingmenu.cpp: save method of the briefing menu (writes its state to the stream s; the read side is CBriefingMenu_Load 0x00530B60). First the base
// part 0x0054C7E0(this, s) (the main-menu window save); when its AL is 0 that result is returned at once. Then the bytes this[0x679], [0x67C], [0x67F] (chained
// `s << a << b << c` through 0x0042BE00, each call on the stream the previous one returned), the geometry references this[0x9C] and this[0x124] converted by 0x00424310 (GeomPtrToRef on
// [g_pSysInterface+0x98]), the dwords this[0xA0], [0x128] .. [0x150], the bytes [0x680], [0x681], [0x678], the raw blocks this+0x618 (0x60 bytes, stream slot 4), the reference of
// this[0x158], the raw blocks this+0x15C (0x300), +0x45C / +0x4DC / +0x55C (0x80 each), +0x5DC (0x10), +0x5EC (0x18), the byte [0x682] and the dwords [0x154], [0x610], [0x614].
//
//   uint32_t __thiscall FUN_00530910(void* this, ZStream* s);   // RET 4 (ECX read first)
//   EAX AT THE RET: the 0x0054C7E0 result in full when its AL is 0 (that callee always writes all of EAX: `mov al,1` after 0x0042BDC0's `mov eax,esi`); else `mov al,1` after the last
//   0x0042BDC0 call: (its result & ~0xFF) | 1 (0x0042BDC0 always writes EAX = the stream).
//
// Calls: 0x0054C7E0 (__thiscall RET 4); 0x0042BE00 / 0x0042BDC0 (__thiscall on the stream, one value argument, RET 4, return the stream); 0x00424310 (__thiscall on the engine
// object, tail jmp to 0x004283E0, one argument, RET 4); stream slot 4 (+0x10, two arguments: pointer, byte count; the stream's class is not known here: receiver unknown slot 4,
// pops 2 by the original's stack balance). Only the first three 0x0042BE00 calls are chained (ECX = the previous result); every other call uses ECX = s.
// The `push ecx ; mov eax,esp ; mov [eax],value` argument pattern (0x005309FE, 0x00530B3A) is an ordinary one-dword argument.
// Globals: g_pSysInterface 0x006A8C64 (pointer, read three times, unchecked).
// Verified in the function lab (tests/lab/FUN_00530910.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00530910(void* self, void* /*edx*/, void* s) {
    uint8_t* const p = (uint8_t*)self;
    const uint32_t base = h2::callThis<uint32_t>(0x0054C7E0, self, s);
    if ((uint8_t)base == 0) return base;
    {
        const uint32_t c = h2::rd<uint8_t>(self, 0x67F);
        const uint32_t b = h2::rd<uint8_t>(self, 0x67C);
        const uint32_t a = h2::rd<uint8_t>(self, 0x679);
        const uint32_t s1 = h2::callThis<uint32_t>(0x0042BE00, s, a);
        const uint32_t s2 = h2::callThis<uint32_t>(0x0042BE00, (void*)(uintptr_t)s1, b);
        h2::callThis<uint32_t>(0x0042BE00, (void*)(uintptr_t)s2, c);
    }
    {
        const uint32_t v = h2::rd<uint32_t>(self, 0x9C);
        h2::callThis<uint32_t>(0x0042BDC0, s, h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), v));
    }
    {
        const uint32_t v = h2::rd<uint32_t>(self, 0x124);
        h2::callThis<uint32_t>(0x0042BDC0, s, h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), v));
    }
    h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(self, 0xA0));
    for (uint32_t off = 0x128; off <= 0x150; off += 4) h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(self, off));
    h2::callThis<uint32_t>(0x0042BE00, s, (uint32_t)h2::rd<uint8_t>(self, 0x680));
    h2::callThis<uint32_t>(0x0042BE00, s, (uint32_t)h2::rd<uint8_t>(self, 0x681));
    h2::callThis<uint32_t>(0x0042BE00, s, (uint32_t)h2::rd<uint8_t>(self, 0x678));
    h2::vcall<uint32_t>(s, 4, p + 0x618, 0x60u);
    {
        const uint32_t v = h2::rd<uint32_t>(self, 0x158);
        h2::callThis<uint32_t>(0x0042BDC0, s, h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), v));
    }
    h2::vcall<uint32_t>(s, 4, p + 0x15C, 0x300u);
    h2::vcall<uint32_t>(s, 4, p + 0x45C, 0x80u);
    h2::vcall<uint32_t>(s, 4, p + 0x4DC, 0x80u);
    h2::vcall<uint32_t>(s, 4, p + 0x55C, 0x80u);
    h2::vcall<uint32_t>(s, 4, p + 0x5DC, 0x10u);
    h2::vcall<uint32_t>(s, 4, p + 0x5EC, 0x18u);
    h2::callThis<uint32_t>(0x0042BE00, s, (uint32_t)h2::rd<uint8_t>(self, 0x682));
    h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(self, 0x154));
    h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(self, 0x610));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(self, 0x614));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
