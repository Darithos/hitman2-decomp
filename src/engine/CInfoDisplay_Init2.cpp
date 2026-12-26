// CInfoDisplay_Init2 -- 0x0053D7F0 -- CInfoDisplay::Init2() (infodisplay.cpp; PS2 twin CInfoDisplay::Init2 at SLUS 001E4650 agrees on every call shape).
// gfx = this->vf033()->vf203(); geom = GeomRefToPtr 0x00424330([g_pSysInterface+0x98], [this+0xEA]); font = gfx->vf144(0x00691838, 0);
// then for 4 rows (row = this+0x7E + 0x18*i): row[+8] = gfx->vf176([this+0x6E], 0x006A537C, [sys+0x64] - 0xAA); row[+0xC], row[+0], row[+4] = gfx->vf175([this+0x6E], 0x006A537C);
// [row0+0x98] = -6, [row4+0x98] = -12, [row8+0x98] = -6, [rowC+0x98] = -12; row[+0x14] = row[+0x10] = 0; row0->vf148(geom); row4->vf148(font); row8->vf148(geom);
// rowC->vf148(font); row8->vf139([this+0x102]); rowC->vf139(0). Finally InitLocations 0x0053D970(this) and [this+0x11E] = 0.
//
//   uint32_t __thiscall CInfoDisplay_Init2(void* this);     // plain RET, no stack argument
//   EAX: the result of InitLocations 0x0053D970 (called with EAX = 0, the row counter after its last `dec`, preloaded by a naked thunk: callee-EAX rule).
//
// Pop counts (rule (m)): each virtual call pops exactly the arguments pushed for it: the original reads its locals [esp+0x10] / [esp+0x14] ESP-relative after the
// calls inside the loop, which is only consistent when no push is left over; the PS2 twin gives the same argument counts (vf144 2, vf176 3, vf175 2, vf148 1,
// vf139 1). Receiver of slots 144 / 175 / 176 = the object vf203 returns (gfx handler; class not proven from the code here), of 148 / 139 = the objects vf175 / vf176
// create. Global g_pSysInterface 0x006A8C64 read once before the loop and once per row (unchecked pointer, as in the original).
// Verified in the function lab (tests/lab/CInfoDisplay_Init2.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl CInfoDisplay_Init2_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __fastcall(self): calls InitLocations 0x0053D970 (__thiscall, plain RET) with ECX = self and EAX = 0, as the original enters it; returns its EAX.
__declspec(naked) uint32_t __fastcall CInfoDisplay_Init2_CallInitLoc(void* /*self*/) {
    __asm {
        push ecx
        push 0x0053D970
        call CInfoDisplay_Init2_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        xor  eax, eax
        jmp  edx
    }
}
} // namespace

uint32_t __fastcall CInfoDisplay_Init2(void* self, void* /*edx*/) {
    void* w = h2::vcall<void*>(self, 33);
    void* gfx = h2::vcall<void*>(w, 203);
    void* sys = h2::gp(0x006A8C64);
    void* geom = h2::callThis<void*>(0x00424330, h2::rdp(sys, 0x98), h2::rd<uint32_t>(self, 0xEA));
    const uint32_t font = h2::vcall<uint32_t>(gfx, 144, 0x00691838u, 0u);
    uint8_t* row = static_cast<uint8_t*>(self) + 0x7E;
    for (int i = 4; i != 0; --i, row += 0x18) {
        const uint32_t h = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x64) - 0xAAu;
        h2::wr<uint32_t>(row, 8, h2::vcall<uint32_t>(gfx, 176, h2::rd<uint32_t>(self, 0x6E), 0x006A537Cu, h));
        h2::wr<uint32_t>(row, 0xC, h2::vcall<uint32_t>(gfx, 175, h2::rd<uint32_t>(self, 0x6E), 0x006A537Cu));
        h2::wr<uint32_t>(row, 0, h2::vcall<uint32_t>(gfx, 175, h2::rd<uint32_t>(self, 0x6E), 0x006A537Cu));
        const uint32_t r4 = h2::vcall<uint32_t>(gfx, 175, h2::rd<uint32_t>(self, 0x6E), 0x006A537Cu);
        void* o0 = h2::rdp(row, 0);
        h2::wr<uint32_t>(row, 4, r4);
        h2::wr<uint32_t>(o0, 0x98, 0xFFFFFFFAu);
        h2::wr<uint32_t>(h2::rdp(row, 4), 0x98, 0xFFFFFFF4u);
        h2::wr<uint32_t>(h2::rdp(row, 8), 0x98, 0xFFFFFFFAu);
        h2::wr<uint32_t>(h2::rdp(row, 0xC), 0x98, 0xFFFFFFF4u);
        void* a0 = h2::rdp(row, 0);
        h2::wr<uint32_t>(row, 0x14, 0u);
        h2::wr<uint32_t>(row, 0x10, 0u);
        h2::vcall<uint32_t>(a0, 148, geom);
        h2::vcall<uint32_t>(h2::rdp(row, 4), 148, font);
        h2::vcall<uint32_t>(h2::rdp(row, 8), 148, geom);
        h2::vcall<uint32_t>(h2::rdp(row, 0xC), 148, font);
        h2::vcall<uint32_t>(h2::rdp(row, 8), 139, h2::rd<uint32_t>(self, 0x102));
        h2::vcall<uint32_t>(h2::rdp(row, 0xC), 139, 0u);
    }
    const uint32_t r = CInfoDisplay_Init2_CallInitLoc(self);
    h2::wr<uint32_t>(self, 0x11E, 0u);
    return r;
}

} // namespace h2::impl
