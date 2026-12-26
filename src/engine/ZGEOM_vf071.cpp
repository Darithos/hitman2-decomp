// ZGEOM vtable slot 71 -- 0x0043E460 -- resolve a geometry reference with the engine object and, when it resolves, forward to this->vf72(obj, a2, a3).
//
//   uint32_t __thiscall ZGEOM_vf071(ZGEOM* this, uint32_t ref, uint32_t a2, uint32_t a3);     // RET 0xC; EAX = 0 (unresolved) or the result of this->vf72
//
// sys = [0x006A8C64];                                            // g_pSysInterface (global POINTER, used unchecked)
// obj = 0x00424330(sys->0x98, ref);                              // GeomRefToPtr, __thiscall, 1 stack arg
// if (obj == 0) return 0;                                        // EAX = the callee's result = 0 (the callee tests it before `ret`)
// return this.vf72(obj, a2, a3);                                 // vtable +0x120, __thiscall, 3 stack args (RET 0xC); EAX at the call = obj
// Callee-EAX: 0x00424330 -> 0x00428470 writes ALL of EAX on every path (0 after `test eax,eax`, or `mov eax,[eax+0x54]`). The vf72 call returns its result as is, and the method
// (class hierarchy of `this`, possibly a partial-EAX writer) is called through a naked thunk that preloads ECX = this and EAX = obj like the original; the lab mock sometimes
// returns its entry EAX (or only AL).
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZGEOM_vf071.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push c ; push b ; push a ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall, THREE stack args
__declspec(naked) uint32_t __stdcall ZGEOM_vf071_CallEax3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  edx, [esp + 16]
        mov  ecx, [esp + 20]
        mov  eax, [esp + 24]
        call edx
        ret  24
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZGEOM_vf071(void* self, void* /*edx*/, uint32_t ref, uint32_t a2, uint32_t a3) {
    const void* const sys = h2::gp(0x006A8C64);
    const uint32_t obj = h2::callThis<uint32_t>(0x00424330, h2::rdp(sys, 0x98), ref);
    if (obj == 0) return obj;
    const uint32_t vtbl = h2::rd<uint32_t>(self, 0);
    return ZGEOM_vf071_CallEax3(static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vtbl)), 72 * 4)), ptrBits(self), obj, obj, a2, a3);
}

} // namespace h2::impl
