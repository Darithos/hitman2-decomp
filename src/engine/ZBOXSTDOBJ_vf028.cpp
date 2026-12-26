// ZBOXSTDOBJ vtable slot 28 -- 0x0046AEB0 -- call the ZGEOM base handler, then forward the same argument to vf28 of the geometry object referenced by this+0x18.
//
//   uint32_t __thiscall ZBOXSTDOBJ_vf028(ZBOXSTDOBJ* this, uint32_t arg);   // RET 4; EAX = 0 when the reference does not resolve, else the result of the object's vf28
//
// 0x0043D170(this, arg);                                              // ZGEOM_vf028, __thiscall, 1 stack arg; result ignored (overwritten by the next load)
// obj = 0x00424330([[0x006A8C64] + 0x98] /*ECX*/, this->0x18);        // GeomRefToPtr; g_pSysInterface is a global POINTER, used unchecked
// if (!obj) return 0;                                                 // EAX = 0 (the test just saw it)
// return obj.vf28(arg);                                               // call [vtable+0x70], 1 stack arg (RET 4), entered with EAX = obj
// Callee-EAX: 0x00424330 is `mov ecx,[ecx+4]; jmp 0x00428470` (full EAX on both paths). The virtual callee is the vf28 of whatever geometry class obj is (any class) and may return without
// writing EAX, so the call goes through a naked preload thunk (ECX = obj, EAX = obj, as in the original) whose EAX is returned.
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZBOXSTDOBJ_vf028.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZBOXSTDOBJ_vf028_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
} // namespace

uint32_t __fastcall ZBOXSTDOBJ_vf028(void* self, void* /*edx*/, uint32_t arg) {
    h2::callThis<uint32_t>(0x0043D170, self, arg);
    const uint32_t ref = h2::rd<uint32_t>(self, 0x18);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const obj = h2::callThis<const void*>(0x00424330, helper, ref);
    if (!obj) return 0u;
    return ZBOXSTDOBJ_vf028_CallEax1(slotFn(obj, 28), ptrBits(obj), ptrBits(obj), arg);
}

} // namespace h2::impl
