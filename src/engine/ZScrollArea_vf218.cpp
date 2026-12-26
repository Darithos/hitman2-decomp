// ZScrollArea vtable slot 218 -- 0x004C2830 -- store the new value at +0xAC and, when the flag at +0xBC is set, re-register the object at +0xA8 with the manager (g_pSysInterface+0x170C).
//
//   uint32_t __thiscall ZScrollArea_vf218(ZScrollArea* this, uint32_t v);                 // RET 4; EAX = see below
//
// this[0xAC] = v;
// if (*(uint8_t*)(this+0xBC) == 0) return v & 0xFFFFFF00;                                  // `mov eax,[esp+4] ... mov al,[esi+0xbc] ; test al,al ; jz`: EAX = v with AL replaced by the (zero) flag
// mgr = [g_pSysInterface + 0x170C];  mgr->vt[0x88](this[0xA8]);                            // slot 34, __thiscall, RET 4, result ignored
// mgr = [g_pSysInterface + 0x170C];                                                        // global and field RE-READ after the call; so are this[0xAC] and this[0xA8]
// return mgr->vt[0x7C](this[0xA8], (float)(uint64_t)(uint32_t)this[0xAC]);                 // slot 31, RET 8: args (a8, float); the float is `fild qword [lo, 0] ; fstp` (x87, unsigned 32 -> float)
// Callee-EAX: the last call's result is returned and the receiver is loaded from memory (any class): naked thunk (ZScrollArea_vf218_Vf31) that does the FILD/FSTP and preloads ECX = mgr,
// EAX = this[0xA8] (the last EAX write: `mov eax,[esi+0xa8]`) and EDX = mgr's vtable pointer. A callee that returns without writing EAX gives back this[0xA8].
// Global reads: 0x006A8C64 (pointer, twice, unchecked). Verified in the function lab (tests/lab/ZScrollArea_vf218.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// push 0 ; push lo ; fild qword [esp] ; (pop) ; fstp dword [slot] ; push a8 ; mov ecx,ecxv ; mov eax,eaxIn ; mov edx,edxIn ; call fn   -- __thiscall, TWO stack arguments (a8, float), RET 8
__declspec(naked) uint32_t __stdcall ZScrollArea_vf218_Vf31(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a8, uint32_t lo) {
    __asm {
        push 0                          // high dword of the qword
        push dword ptr [esp + 28]       // lo (entry displacement 24, +4 for the first push)
        fild qword ptr [esp]
        add  esp, 4                     // the slot of the high dword becomes the float argument
        fstp dword ptr [esp]
        push dword ptr [esp + 24]       // a8 (entry displacement 20, +4 for the slot)
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        mov  edx, [esp + 24]            // edxIn
        call dword ptr [esp + 12]       // fn
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZScrollArea_vf218(void* self, void* /*edx*/, uint32_t v) {
    wr<uint32_t>(self, 0xAC, v);
    const uint32_t flag = rd<uint8_t>(self, 0xBC);
    if (flag == 0) return v & 0xFFFFFF00u;
    {
        const void* const mgr = rdp(h2::gp(0x006A8C64), 0x170C);
        const uint32_t a8 = rd<uint32_t>(self, 0xA8);
        h2::vcall<uint32_t>(mgr, 0x88 / 4, a8);
    }
    const uint32_t lo = rd<uint32_t>(self, 0xAC);
    const void* const mgr = rdp(h2::gp(0x006A8C64), 0x170C);
    const uint32_t vt = rd<uint32_t>(mgr, 0);
    const uint32_t a8 = rd<uint32_t>(self, 0xA8);
    const uint32_t fn = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x7C);
    return ZScrollArea_vf218_Vf31(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(mgr)), a8, vt, a8, lo);
}

} // namespace h2::impl
