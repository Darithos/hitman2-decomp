// FUN_0041a8c0 -- 0x0041A8C0 -- release the sub-object at this+4 and the buffer at this+0x28, and clear this+4 / +0x24 / +0x28.
//
//   uint32_t __thiscall FUN_0041a8c0(void* this);   // plain RET, no stack arguments; EAX = the result of the free call, or the caller's EAX when this+4 is null
//
// o = this[4];
// if (o) {
//     o->vf3();                                   call [vtable+0xC], no stack args (result overwritten below)
//     o = this[4];                                RE-READ after the call (the callee may clear it)
//     if (o) o->vf0(1);                           call [vtable+0],   one stack arg = 1 (the scalar-deleting destructor); result overwritten below
//     free(this[0x28]) [0x004029D0, __cdecl, 1 arg, the caller pops];
//     this[4] = 0; this[0x24] = 0; this[0x28] = 0;
// }
// EAX AT THE RET: this[4] == 0 -> NEVER written -> the CALLER's EAX on entry (`entryEax`; the hook stub copies it into EDX);
//                 otherwise the result of 0x004029D0, entered with EAX = this[0x28] (`mov eax,[esi+0x28] ; push eax`): 0x004029D0 can return without writing EAX (see FUN_00416520),
//                 so the call goes through a naked thunk that preloads EAX (FreeEax).
// UNCHECKED BY THE LAB: the arity of the two virtual targets (the receiver is a loaded pointer: any class); arities are taken from the pushes of the call sites (0 and 1).
// Verified in the function lab (tests/lab/FUN_0041a8c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_0041a8c0_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __cdecl(p, eaxIn): mov eax,eaxIn ; push p ; call 0x004029D0 ; add esp,4 ; the callee's EAX is returned untouched.
__declspec(naked) uint32_t __cdecl FUN_0041a8c0_FreeEax(uint32_t /*p*/, uint32_t /*eaxIn*/) {
    __asm {
        push 0x004029D0
        call FUN_0041a8c0_Resolve
        add  esp, 4
        mov  edx, eax
        mov  eax, [esp + 8]
        push dword ptr [esp + 4]
        call edx
        add  esp, 4
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_0041a8c0(void* self, uint32_t entryEax) {
    void* o = h2::rdp(self, 4);
    if (o == nullptr) return entryEax;
    h2::vcall<void>(o, 3);
    o = h2::rdp(self, 4);
    if (o != nullptr) h2::vcall<void>(o, 0, 1u);
    const uint32_t buf = h2::rd<uint32_t>(self, 0x28);
    const uint32_t r = FUN_0041a8c0_FreeEax(buf, buf);
    h2::wr<uint32_t>(self, 4, 0u);
    h2::wr<uint32_t>(self, 0x24, 0u);
    h2::wr<uint32_t>(self, 0x28, 0u);
    return r;
}

} // namespace h2::impl
