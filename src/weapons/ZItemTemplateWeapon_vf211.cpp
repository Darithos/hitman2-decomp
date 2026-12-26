// ZItemTemplateWeapon vtable slot 211 -- 0x00475800 -- like vf210 but with ONE property query: resolve this->0xE7 with the helper at g_pSysInterface+0x98 and, when the object has flag
// 0x100000, return its virtual method 144 called with the property name 0x006874C4.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf211(ZItemTemplateWeapon* this);        // plain RET; EAX = 0, or the result of the virtual call (see below)
//
// R = 0x00424330(sys->0x98 /*ECX*/, this->0xE7);            // __thiscall, 1 stack arg; a full-EAX writer (0x00428470: mov eax,[esp+4] ... mov eax,[eax+0x54] / xor eax,eax)
// if (R == 0) return 0;                                      // EAX = R = 0
// if ((R->0xC->0x23 & 0x100000) == 0) return 0;              // xor eax,eax
// return R.vf144(0x006874C4, 0);                             // vtable +0x240, __thiscall, 2 stack args (RET 8); EAX = the result of the call
//
// Callee-EAX: R is a loaded pointer (any class), so a slot-144 method may return without writing EAX (or only AL): the call goes through a naked thunk that preloads ECX, EAX (= R, the value
// EAX had at the call) and EDX (= R's vtable) like the original; the lab mock is a naked pass-through that sometimes returns its entry EAX unchanged. 0x00424330 writes all of EAX on every path.
// Global read: 0x006A8C64 (pointer, read once). Address of a global passed: 0x006874C4 (gaddr, no access).
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf211.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; mov edx, edxIn ; call fn   -- a __thiscall virtual method with TWO stack arguments (RET 8) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZItemTemplateWeapon_vf211_CallVf144(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 24]       // a2
        push dword ptr [esp + 24]       // a1   (each push moves ESP by 4: the arguments now start at esp+8)
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        mov  edx, [esp + 24]            // edxIn
        call dword ptr [esp + 12]       // fn (the address is read before the return address is pushed)
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZItemTemplateWeapon_vf211(void* self, void* /*edx*/) {
    const uint32_t ref = h2::rd<uint32_t>(self, 0xE7);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, helper, ref);
    if (r == 0) return 0u;
    const void* const robj = reinterpret_cast<const void*>(static_cast<uintptr_t>(r));
    const void* const flagsObj = h2::rdp(robj, 0xC);
    if ((h2::rd<uint32_t>(flagsObj, 0x23) & 0x100000u) == 0) return 0u;
    const uint32_t vt = h2::rd<uint32_t>(robj, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x240);
    return ZItemTemplateWeapon_vf211_CallVf144(fn, r, r, vt, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x006874C4))), 0u);
}

} // namespace h2::impl
