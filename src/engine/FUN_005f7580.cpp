// FUN_005f7580 -- 0x005F7580 -- soundgraph.cpp (sound.cpp family): walk the embedded list object O = this+0x1212: begin an iteration into a 12-byte local (O->vf18(&it)), step it (O->vf20(&it) returns
// an entry, the iterator's first dword it[0] says whether the iteration continues; EAX at the FIRST vf20 call is &it, at the loop's calls it is the vtable pointer) and call this->vf13(entry, 0, 0, 0) for every entry; at the end call this->vf14() and return its result.
//
//   uint32_t __thiscall FUN_005f7580(void* this);       // plain RET, no stack argument; ECX read (EDI = this, ESI = this+0x1212)
//
//   O = this + 0x1212 (an interior pointer: the original tests it for null (`test esi,esi`), which only happens for this == 0xFFFFEDEE)
//   O->vf18(&it) ;                                      // [vt+0x48], one stack argument = &it (12-byte local: the original's sub esp,0xc), result ignored
//   e = O->vf20(&it) ;                                  // [vt+0x50], one stack argument, EAX AT THE CALL = &it (`lea eax,[esp+8] ; push eax`): preload thunk below
//   if (it[0] != 0) do { this->vf13(e, 0, 0, 0) ; e = O->vf20(&it) ; } while (it[0] != 0) ;      // vf13 = [vt+0x34], FOUR stack arguments (push 0 ; push 0 ; push 0 ; push entry)
//   return this->vf14() ;                               // [vt+0x38], no stack argument, EAX AT THE CALL = e (the last vf20 result), result returned IN FULL
//
// EAX AT THE RET: the vf14 result in full (callee-EAX rule: preload thunks for vf20 (EAX = &it) and vf14 (EAX = e, EDX = the vtable pointer as in the original)). On the (unreachable) null-O path the
// original's EAX at the vf14 call is the caller's EAX: that path passes 0 (cov_waiver: the only jcc to it, `jz 0x005F75D3` at 0x005F758F, needs this == 0xFFFFEDEE).
// pad: no alignment filler in this function. Slots 18, 20 (on O), 13, 14 (on this): receiver unknown slot 18, receiver unknown slot 20, receiver unknown slot 13, receiver unknown slot 14
// (every push is popped by its own call: 1, 1, 4 dwords; the `ret` relies on a balanced stack).
// Verified in the function lab (tests/lab/FUN_005f7580.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = obj, EDX = [obj], EAX = arg (the iterator pointer, as `lea eax,[esp+8]`), push arg, call [edx+0x50].
__declspec(naked) uint32_t __cdecl FUN_005f7580_Vf20(void* /*obj*/, void* /*it*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [ecx]
        mov  eax, dword ptr [esp + 8]
        push eax
        call dword ptr [edx + 50h]
        ret
    }
}
// loop variant: ECX = obj, EAX = [obj] (the vtable pointer: `mov eax,[esi] ; ... call [eax+0x50]`), push it, call [eax+0x50].
__declspec(naked) uint32_t __cdecl FUN_005f7580_Vf20Loop(void* /*obj*/, void* /*it*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 50h]
        ret
    }
}
// ECX = obj, EDX = [obj], EAX = eaxIn, call [edx+0x38].
__declspec(naked) uint32_t __cdecl FUN_005f7580_Vf14(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 38h]
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_005f7580(void* self, void* /*edx*/) {
    uint8_t it[12];                                              // the original's frame: sub esp,0xc
    void* const o = (void*)((uintptr_t)self + 0x1212);
    uint32_t e = 0;
    if (o) {
        h2::vcall<uint32_t>(o, 0x48 / 4, (void*)it);              // slot 18
        e = FUN_005f7580_Vf20(o, (void*)it);                      // slot 20
        if (h2::rd<uint32_t>(it, 0) != 0) {
            do {
                h2::vcall<uint32_t>(self, 0x34 / 4, e, 0u, 0u, 0u);   // slot 13
                e = FUN_005f7580_Vf20Loop(o, (void*)it);
            } while (h2::rd<uint32_t>(it, 0) != 0);
        }
    }
    return FUN_005f7580_Vf14(self, e);                            // slot 14
}

} // namespace h2::impl
