// ZScrollbar vtable slot 210 -- 0x004C0230 -- set the scroll position value at +0xB0: cache the integer limit of the new geometry, notify the window of the old value, then of the new one.
//
//   uint32_t __thiscall ZScrollbar_vf210(ZScrollbar* this, uint32_t value);            // RET 4; EAX = the result of the last call (window vf204), see below
//
// R = 0x00424330([0x006A8C64]->0x98, value);                // GeomRefToPtr (__thiscall, 1 stack arg, RET 4); g_pSysInterface is a pointer global read UNCHECKED, once, first
// if (R != 0) this->0xC4 = __ftol(*(float*)(R->8 + 0x40 + 4 * this->0xA4));       // FLD m32 ; CALL 0x005A145C (value in ST0, result EAX = low dword of the truncated 64-bit integer; plain RET); stored whole
// x = this.vf170();                                          // slot 0x2A8/4 (no args): the window
// old = this->0xB0;  vt = x->vtable;
// S = old via 0x004BE970(&S, old);                           // __thiscall, RET 4: `*ecx = arg` on a 4-byte stack slot (the original pushes ECX as the slot)
// vt[0x334/4 = 205](x, 0x200000, S, this);                   // 3 stack args pushed as: this, S, 0x200000
// this->0xB0 = value;
// y = this.vf170();   cur = this->0xB0 (re-read);  vt = y->vtable;
// S' = cur via 0x004BE970(&S', cur);
// return vt[0x330/4 = 204](y, 0x200000, S', this, 0x41200000 /*10.0f*/, 1);       // 5 stack args pushed as: 1, 0x41200000, this, S', 0x200000
//
// EAX AT THE RET: the result of the slot 204 call on the window. The window is the root ZWINDOWS (4B9180 returns its +0x5C root; slot 204 = 0x004BE1D0, RET 0x14, the 5-argument signature fits), which
// overwrites EAX at its entry (`mov eax,[0x6A8C64]` is its first instruction) and ends in the pointer returned by its last vcall, so the EAX at the call (= &S', a stack address from
// 0x004BE970's `mov eax,ecx`) never reaches the result: a plain call is exact. The 4-byte stack slots are all 0x004BE970 writes.
// Global read: 0x006A8C64 (pointer, one read). Verified in the function lab (tests/lab/ZScrollbar_vf210.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
typedef uint32_t(__thiscall* Thunk3)(void*, uint32_t, uint32_t, void*);
typedef uint32_t(__thiscall* Thunk5)(void*, uint32_t, uint32_t, void*, uint32_t, uint32_t);
inline void** vtOf(void* obj) { return reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(obj, 0))); }
// fld dword [p] ; call fn (0x005A145C = __ftol: value in ST0, result in EAX)
__declspec(naked) uint32_t __stdcall ZScrollbar_vf210_Ftol(uintptr_t fn, const void* p) {
    __asm {
        mov  ecx, [esp + 8]
        mov  edx, [esp + 4]
        fld  dword ptr [ecx]
        call edx
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZScrollbar_vf210(void* self, void* /*edx*/, uint32_t value) {
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const r = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, helper, value)));
    if (r != nullptr) {
        const uint32_t i = rd<uint32_t>(self, 0xA4);
        const uint8_t* const q = static_cast<const uint8_t*>(rdp(r, 8));
        const uint32_t e = ZScrollbar_vf210_Ftol(h2::resolveCall(0x005A145C), q + 4u * i + 0x40u);
        wr<uint32_t>(self, 0xC4, e);
    }
    void* const x = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 170)));
    const uint32_t old = rd<uint32_t>(self, 0xB0);
    void** const vt = vtOf(x);
    uint32_t s = 0;
    h2::callThis<uint32_t>(0x004BE970, &s, old);
    reinterpret_cast<Thunk3>(vt[205])(x, 0x200000u, s, self);
    wr<uint32_t>(self, 0xB0, value);
    void* const y = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 170)));
    const uint32_t cur = rd<uint32_t>(self, 0xB0);
    void** const vt2 = vtOf(y);
    uint32_t s2 = 0;
    h2::callThis<uint32_t>(0x004BE970, &s2, cur);
    return reinterpret_cast<Thunk5>(vt2[204])(y, 0x200000u, s2, self, 0x41200000u, 1u);
}

} // namespace h2::impl
