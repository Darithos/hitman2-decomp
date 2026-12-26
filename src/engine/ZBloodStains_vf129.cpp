// ZBloodStains vtable slot 129 -- 0x0044C1B0 -- fade one stain: fill a colour array with the alpha derived from a float and hand it to the renderer, then flag the stain object.
//
//   void* __thiscall ZBloodStains_vf129(ZBloodStains* this, uint32_t idx, float t);     // RET 8; EAX = the stain object (see below)
//   (the original's stack args: [esp+4] = idx (the int index, loaded last into EBP), [esp+8] = t, the float read by FSUB m32; the Ghidra header has them swapped / without t)
//
// a = (uint32_t)ftol((1.0f - t) * 255.0f)                       FLD [0x0063B7E8]; FSUB t; FMUL [0x0064473C]; call __ftol (0x005A145C, truncating FISTP, EAX = low dword, ST0 popped)
// if (a > 0xFF) a = 0xFF;                                       unsigned: negative / huge results clamp to 0xFF
// col = (a << 24) + 0x00FFFFFF;                                 (a << 24 wraps, so only the low byte of a matters: always <= 0xFF here)
// esi = [[this+0x4C] + idx*4];                                  read once, passed to both calls; NOT re-read
// X   = [[[g_pSysInterface] + 0x18A0] + 0x18]                   (read through the global; the FIRST call's receiver)
// n = X->vf51(esi) * 3;                                         `call [eax+0xCC]` (slot 51, ONE stack arg: esi), this = X; the result (a full EAX count) is used as a count: assumed to be a full write
// if (n != 0) fill n dwords of buf[0x180 bytes] with col       (rep stosd, DF=0 assumed, forward; a count above 96 dwords overflows the original's frame as well)
// X2  = [[[g_pSysInterface] + 0x18A0] + 0x18]                   RE-READ from memory after the first call (all three loads), may differ from X when the first call changed memory
// X2->vf18(esi, 2, buf, n);                                     `call [eax+0x48]` (slot 18, FOUR stack args: esi, 2, &buf, n); result ignored
// o   = [[this+0x40] + idx*4];                                  RE-READ of this+0x40 after the call
// [o+0x3C] |= 0x01000000;                                       dword read-modify-write
// return o;                                                     EAX = mov eax,[eax+ebp*4]: the full object pointer (a full write); it is not the callee's result.
//
// EAX AT THE RET: the stain object pointer; both vcall results are never returned (the second one is overwritten), so no callee-EAX preload is needed. The FIRST vcall's EAX is the
// count (3*EAX): the lab mocks always write EAX in full; if a real slot-51 target wrote only AL the original would be using EAX bits it did not set (not checked; the receiver class is
// whatever [g+0x18A0]+0x18 points at).
// LOCALS (R2): the original's frame below the return address is 0x180 bytes, the whole region is the colour buffer handed to the slot-18 callee: buf here is 0x180 bytes (96 dwords), and
// the lab mock overwrites ALL of it after logging the first n dwords.
// x87: the float sequence + the call of the REAL __ftol run in one naked helper so rounding / the live precision control / quieting of a signalling NaN match the original. The FPU stack
// is empty on return (ftol pops ST0). __ftol clobbers EAX and EDX only. t is taken as raw bits (a float parameter of C++ code could be quieted by the compiler's copy).
// Unchecked by the lab: the real slot targets (mocked), the real stack depth seen by the callees (the original has 4 pushes + 0x180 below the return address), DF.
// Verified in the function lab (tests/lab/ZBloodStains_vf129.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// ST0 = (1.0f - t) * 255.0f, then call fnFtol (the real __ftol): EAX = result. cdecl: [esp+4] = t bits, [esp+8] = address of __ftol.
__declspec(naked) uint32_t __cdecl ZBloodStains_vf129_Alpha(uint32_t tBits, uint32_t fnFtol) {
    __asm {
        fld  dword ptr ds:[0x0063B7E8]
        fsub dword ptr [esp + 4]
        fmul dword ptr ds:[0x0064473C]
        call dword ptr [esp + 8]
        ret
    }
}
} // namespace

void* __fastcall ZBloodStains_vf129(void* self, void* /*edx*/, uint32_t idx, uint32_t tBits) {
    uint32_t a = ZBloodStains_vf129_Alpha(tBits, static_cast<uint32_t>(h2::resolveCall(0x005A145C)));
    if (a > 0xFFu) a = 0xFFu;
    const uint32_t col = (a << 24) + 0x00FFFFFFu;
    uint32_t buf[0x180 / 4];
    void* const tab = h2::rdp(self, 0x4C);
    void* const esi = h2::rdp(tab, idx * 4);
    void* x = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
    const uint32_t n = h2::vcall<uint32_t>(x, 51, esi) * 3u;
    if (n != 0u) {
        volatile uint32_t* d = buf;
        for (uint32_t k = n; k != 0u; --k) *d++ = col;
    }
    x = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
    h2::vcall<uint32_t>(x, 18, esi, 2u, static_cast<void*>(buf), n);
    void* const tab2 = h2::rdp(self, 0x40);
    void* const o = h2::rdp(tab2, idx * 4);
    h2::wr<uint32_t>(o, 0x3C, h2::rd<uint32_t>(o, 0x3C) | 0x01000000u);
    return o;
}

} // namespace h2::impl
