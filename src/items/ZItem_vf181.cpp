// ZItem vtable slot 181 -- 0x00474140 -- if the geometry object referenced by this->0x60 reports "yes" (its slot 185), set (flag != 0) or clear (flag == 0) bit 0 of the dword at +0x84 of the
// object returned by 0x00473F60(this, 0).
//
//   uint32_t __thiscall ZItem_vf181(ZItem* this, uint32_t flag);            // RET 4; only the LOW BYTE of `flag` is tested; EAX: see below (callers may read it)
//
// ref = this->0x60;  if (ref == 0) return 0;                                  (EAX = 0)
// obj = 0x00424330([g_pSysInterface]->0x98, ref);                             (GeomRefToPtr, __thiscall, RET 4; the original dereferences it unchecked)
// s = obj->vf185();                                                           (slot 0x2E4, no argument; EAX at the call = obj)
// if (s == 0) return 0;                                                       (`test eax,eax ; jz`: the FULL EAX is tested)
// r = 0x00473F60(this, 0);                                                    (__thiscall, RET 4; its result is the object whose +0x84 is modified)
// AL = (uint8_t)flag;                                                         (`mov al,[esp+8]`: EAX = (r & 0xFFFFFF00) | AL)
// if (AL) 0x0048A960(r /*ECX*/) else 0x0048A970(r /*ECX*/);                   (`and [ecx+0x84],~1 ; ret` / `or [ecx+0x84],1 ; ret`: plain RET, EAX is NEVER written)
// return EAX;                                                                 (= (r & 0xFFFFFF00) | (flag & 0xFF), in both branches)
//
// EAX AUDIT (callee-EAX rule): 0x0048A960 / 0x0048A970 do not write EAX, so the original returns its own EAX at the call: the thunk ZItem_vf181_CallEax0 loads ECX = r and EAX =
//   (r & 0xFFFFFF00) | (flag & 0xFF) before the call, like the original. Slot 185 is called on an object of ANY class: 6 of the 11 targets in data/vtables_raw.json are leaky (they can return without
//   writing EAX, 0x00407130 0x004567B0 0x004BE000 0x004BECB0 0x004BFB40 0x004C4BC0), and the original TESTS its EAX, with EAX = obj at the call: the same thunk preloads ECX = EAX = obj. 0x00424330
//   (-> 0x00428470) and 0x00473F60 (EAX = 0 or the result of its slot 0x88) write EAX on every path.
// Global read: 0x006A8C64 (g_pSysInterface, pointer, once, unchecked).
// Verified in the function lab (tests/lab/ZItem_vf181.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for a __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZItem_vf181_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call dword ptr [esp + 4]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZItem_vf181(void* self, void* /*edx*/, uint32_t flag) {
    const uint32_t ref = rd<uint32_t>(self, 0x60);
    if (ref == 0u) return 0u;
    const uint32_t obj = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(obj)), 0)));
    const uint32_t s = ZItem_vf181_CallEax0(reinterpret_cast<uintptr_t>(vt[185]), obj, obj);
    if (s == 0u) return 0u;
    const uint32_t r = h2::callThis<uint32_t>(0x00473F60, self, 0u);
    const uint32_t eaxIn = (r & 0xFFFFFF00u) | (flag & 0xFFu);
    if ((flag & 0xFFu) != 0u) return ZItem_vf181_CallEax0(h2::resolveCall(0x0048A960), r, eaxIn);
    return ZItem_vf181_CallEax0(h2::resolveCall(0x0048A970), r, eaxIn);
}

} // namespace h2::impl
