// ZCHAROBJ vtable slot 150 -- 0x004BB2E0 -- if a non-empty string is given, pass it (and the first argument) to the engine's text object, then call this->vf149 with the result.
//
//   uint32_t __thiscall ZCHAROBJ_vf150(ZCHAROBJ* this, uint32_t a1, const char* a2);       // RET 8; EAX = the result of this->vf149, untouched
//
// eax = a2;
// if (a2 != NULL && *a2 != 0) {                                  // test eax,eax ; cmp byte ptr [eax],0
//     t   = [[0x006A8C64] + 0x98] + 0xAE0;                       // g_pSysInterface (pointer global, read unchecked) -> engine object -> text object (any class)
//     eax = t.vf0(a1, a2);                                       // vtable +0 (slot 0), __thiscall, TWO stack args (RET 8): push a2 ; push a1
// }
// return this.vf149(eax);                                        // vtable +0x254, one stack arg = EAX (either a2 or the vf0 result); the LAST call: EAX stays
//
// EAX AT THE RET: the result of the vf149 call, untouched. Callee-EAX: the text object is a loaded pointer (any class) and its slot-0 method may return without writing EAX;
// the original has EAX = a1 at that call (`mov eax,[esp+0xc]` right before `call [edx]`), so the call goes through a naked thunk preloading ECX = t, EAX = a1.
// The vf149 call (the receiver is `this`, but the slot may return after a partial write) has EAX = the pushed value at the call: the thunk preloads ECX = this, EAX = that value.
// Global read: 0x006A8C64 (pointer).
// Verified in the function lab (tests/lab/ZCHAROBJ_vf150.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// push a1 ; push a0 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with TWO stack arguments (a0 = first C argument) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZCHAROBJ_vf150_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1) {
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
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- the same with ONE stack argument
__declspec(naked) uint32_t __stdcall ZCHAROBJ_vf150_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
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
uint32_t slotFn(const void* obj, unsigned byteOff) {
    return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), byteOff);
}
} // namespace

uint32_t __fastcall ZCHAROBJ_vf150(void* self, void* /*edx*/, uint32_t a1, const char* a2) {
    uint32_t eax = ptrBits(a2);
    if (a2 != nullptr && h2::rd<uint8_t>(a2, 0) != 0) {
        const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const void* const text = h2::rdp(engine, 0xAE0);
        eax = a1;
        eax = ZCHAROBJ_vf150_CallEax2(slotFn(text, 0), ptrBits(text), eax, a1, ptrBits(a2));
    }
    return ZCHAROBJ_vf150_CallEax1(slotFn(self, 0x254), ptrBits(self), eax, eax);
}

} // namespace h2::impl
