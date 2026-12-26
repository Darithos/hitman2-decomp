// ZBOXSTDOBJ vtable slot 30 -- 0x0046AF30 -- call the ZGEOM base handler, then forward the same two arguments to vf30 of the geometry object referenced by this+0x18.
//
//   uint32_t __thiscall ZBOXSTDOBJ_vf030(ZBOXSTDOBJ* this, uint32_t a, uint32_t b);   // RET 8; EAX = 0 when the reference does not resolve, else the result of the object's vf30
//
// 0x0043D190(this, a, b);                                             // ZGEOM_vf030, __thiscall, 2 stack args; result ignored (overwritten by the next load)
// obj = 0x00424330([[0x006A8C64] + 0x98] /*ECX*/, this->0x18);        // GeomRefToPtr; g_pSysInterface is a global POINTER, used unchecked
// if (!obj) return 0;                                                 // EAX = 0 (the test just saw it)
// return obj.vf30(a, b);                                              // call [vtable+0x78], 2 stack args (RET 8), entered with EAX = obj
// Callee-EAX: 0x00424330 is `mov ecx,[ecx+4]; jmp 0x00428470` (full EAX on both paths). The virtual callee is the vf30 of whatever geometry class obj is (any class) and may return without
// writing EAX, so the call goes through a naked preload thunk (ECX = obj, EAX = obj, as in the original) whose EAX is returned.
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZBOXSTDOBJ_vf030.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with TWO stack arguments (RET 8) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZBOXSTDOBJ_vf030_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
} // namespace

uint32_t __fastcall ZBOXSTDOBJ_vf030(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    h2::callThis<uint32_t>(0x0043D190, self, a, b);
    const uint32_t ref = h2::rd<uint32_t>(self, 0x18);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const obj = h2::callThis<const void*>(0x00424330, helper, ref);
    if (!obj) return 0u;
    return ZBOXSTDOBJ_vf030_CallEax2(slotFn(obj, 30), ptrBits(obj), ptrBits(obj), a, b);
}

} // namespace h2::impl
