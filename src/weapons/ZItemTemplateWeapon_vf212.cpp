// ZItemTemplateWeapon vtable slot 212 -- 0x00475840 -- look up this->0xE7 (a geometry pointer-reference) with the helper at g_pSysInterface+0x98 and, if the found object is flagged, call its slot 144.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf212(ZItemTemplateWeapon* this);    // plain RET; EAX: see below
//
// ref = *(uint32_t*)(this + 0xE7);                          // UNALIGNED dword read
// obj = 0x00424330(g_pSysInterface->0x98 /*ECX*/, ref);     // __thiscall, 1 stack arg (GeomRefToPtr -> 0x00428470: a full-EAX writer on all of its paths)
// if (obj == 0)                                   return 0;                 (`test eax,eax ; jnz ; ret`: EAX = obj = 0)
// if ((*(uint32_t*)(obj->0xC + 0x23) & 0x100000) == 0) return 0;            (`xor eax,eax ; ret`; `*(obj+0xC)+0x23` is an unaligned dword)
// return obj.vf144(0x006874CC /*address of a global, passed as is*/, 0);    // `call [edx+0x240]`, __thiscall, 2 stack args (RET 8): the pushes are `push 0` then `push 0x6874CC`
// Global read: 0x006A8C64 (pointer, used unchecked, read once). 0x006874CC is only passed as an ADDRESS (h2::gaddr).
// Callee-EAX: the EAX at the `ret` is the virtual call's result. obj is an object of any class and a slot-144 method may return without writing EAX (or only AL): then the
// original returns the EAX it had at the call, which is obj itself (`mov ecx,eax` before the call; EDX = obj's vtable). So the call goes through a naked thunk that preloads
// ECX, EAX and EDX like the original; the lab mock is a naked pass-through that sometimes returns its entry EAX unchanged.
// Direct call 0x00424330: result tested and used as a pointer, a full-EAX writer (-> 0x00428470 returns 0 / [eax+0x54] / the result of 0x00428400 tested non-zero).
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf212.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push 0 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; mov edx, edxIn ; call fn  -- a __thiscall virtual method with TWO stack arguments (RET 8) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZItemTemplateWeapon_vf212_CallVf144(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 24]       // a2 (pushed first)
        push dword ptr [esp + 24]       // a1 (was at +20, esp moved by 4)
        mov  ecx, [esp + 16]            // ecxv  (each of the two pushes moves ESP by 4: the arguments now start at esp+8)
        mov  eax, [esp + 20]            // eaxIn
        mov  edx, [esp + 24]            // edxIn
        call dword ptr [esp + 12]       // fn (the address is read before the return address is pushed)
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZItemTemplateWeapon_vf212(void* self, void* /*edx*/) {
    const uint32_t ref = h2::rd<uint32_t>(self, 0xE7);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const obj = h2::callThis<void*>(0x00424330, helper, ref);
    if (obj == nullptr) return 0u;
    const void* const info = h2::rdp(obj, 0xC);
    if ((h2::rd<uint32_t>(info, 0x23) & 0x100000u) == 0u) return 0u;
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);
    const uint32_t objBits = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj));
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x240);
    return ZItemTemplateWeapon_vf212_CallVf144(fn, objBits, objBits, vt, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x006874CC))), 0u);
}

} // namespace h2::impl
