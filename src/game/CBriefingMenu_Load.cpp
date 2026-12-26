// CBriefingMenu_Load -- 0x00530B60 -- briefingmenu.cpp: load method of the briefing menu (reads its state back from the stream s; the write side is FUN_00530910). First the base
// part 0x0054C8E0(this, s) (the main-menu window load); when its AL is 0 that result is returned at once. Then 0x0052DFD0(this, this->vf9()), the bytes this[0x679], [0x67C],
// [0x67F] (chained `s >> a >> b >> c` through 0x0042BE20, each call on the stream the previous one returned), two geometry references read into the function's OWN ARGUMENT SLOT and
// converted by GeomRefToPtr 0x00424330 into this[0x9C] / this[0x124], the dwords this[0xA0], [0x128] .. [0x150], the bytes [0x680], [0x681], [0x678], the raw block this+0x618
// (0x60 bytes, stream slot 6), the reference -> this[0x158], the raw blocks this+0x15C (0x300), +0x45C / +0x4DC / +0x55C (0x80 each), +0x5DC (0x10), +0x5EC (0x18), the byte
// [0x682] and the dwords [0x154], [0x610], [0x614].
//
//   uint32_t __thiscall CBriefingMenu_Load(void* this, ZStream* s);   // RET 4 (ECX read first); writes own arg slot (the three reference reads go to [esp+0xC] = s's slot)
//   EAX AT THE RET: the 0x0054C8E0 result in full when its AL is 0 (that callee always writes all of EAX: `mov al,1` after its own calls); else `mov al,1` after the last 0x0042BDE0
//   call: (its result & ~0xFF) | 1 (0x0042BDE0 always writes EAX = the stream).
//
// Calls: 0x0054C8E0 / 0x0052DFD0 (__thiscall RET 4); this->vf9 (+0x24, no argument; its result is the argument of 0x0052DFD0: entered with EAX = the vtable pointer like the
// original `mov eax,[edi] ; call [eax+0x24]`, through a naked thunk, since the result of a callee that does not write EAX would be that value); 0x0042BE20 / 0x0042BDE0
// (__thiscall on the stream, one pointer argument, RET 4, return the stream); 0x00424330 GeomRefToPtr (__thiscall on [g_pSysInterface+0x98], RET 4); stream slot 6 (+0x18, two
// arguments: buffer, count; receiver unknown slot 6, pops 2 by the original's stack balance). Only the first three 0x0042BE20 calls are chained (ECX = the previous result).
// The argument slot written by the reference reads is a local cell here (the slot is dead for the caller: callee-pop convention); the value read back is the same.
// Globals: g_pSysInterface 0x006A8C64 (pointer, read three times, unchecked).
// Verified in the function lab (tests/lab/CBriefingMenu_Load.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0x24]
__declspec(naked) uint32_t __stdcall CBriefingMenuLoad_CallSlot9(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x24]
        ret  4
    }
}
} // namespace

uint32_t __fastcall CBriefingMenu_Load(void* self, void* /*edx*/, void* s) {
    uint8_t* const p = (uint8_t*)self;
    const uint32_t base = h2::callThis<uint32_t>(0x0054C8E0, self, s);
    if ((uint8_t)base == 0) return base;
    h2::callThis<uint32_t>(0x0052DFD0, self, CBriefingMenuLoad_CallSlot9(self));
    {
        const uint32_t s1 = h2::callThis<uint32_t>(0x0042BE20, s, p + 0x679);
        const uint32_t s2 = h2::callThis<uint32_t>(0x0042BE20, (void*)(uintptr_t)s1, p + 0x67C);
        h2::callThis<uint32_t>(0x0042BE20, (void*)(uintptr_t)s2, p + 0x67F);
    }
    uint32_t cell;
    h2::callThis<uint32_t>(0x0042BDE0, s, &cell);
    h2::wr<uint32_t>(self, 0x9C, h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), cell));
    h2::callThis<uint32_t>(0x0042BDE0, s, &cell);
    h2::wr<uint32_t>(self, 0x124, h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), cell));
    h2::callThis<uint32_t>(0x0042BDE0, s, p + 0xA0);
    for (uint32_t off = 0x128; off <= 0x150; off += 4) h2::callThis<uint32_t>(0x0042BDE0, s, p + off);
    h2::callThis<uint32_t>(0x0042BE20, s, p + 0x680);
    h2::callThis<uint32_t>(0x0042BE20, s, p + 0x681);
    h2::callThis<uint32_t>(0x0042BE20, s, p + 0x678);
    h2::vcall<uint32_t>(s, 6, p + 0x618, 0x60u);
    h2::callThis<uint32_t>(0x0042BDE0, s, &cell);
    h2::wr<uint32_t>(self, 0x158, h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), cell));
    h2::vcall<uint32_t>(s, 6, p + 0x15C, 0x300u);
    h2::vcall<uint32_t>(s, 6, p + 0x45C, 0x80u);
    h2::vcall<uint32_t>(s, 6, p + 0x4DC, 0x80u);
    h2::vcall<uint32_t>(s, 6, p + 0x55C, 0x80u);
    h2::vcall<uint32_t>(s, 6, p + 0x5DC, 0x10u);
    h2::vcall<uint32_t>(s, 6, p + 0x5EC, 0x18u);
    h2::callThis<uint32_t>(0x0042BE20, s, p + 0x682);
    h2::callThis<uint32_t>(0x0042BDE0, s, p + 0x154);
    h2::callThis<uint32_t>(0x0042BDE0, s, p + 0x610);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, s, p + 0x614);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
