// FUN_005f7b00 -- 0x005F7B00 -- soundgraph.cpp: find the entry whose dword +4 equals the key in the embedded list object O = this+0x1212: begin an iteration into a 12-byte local (O->vf18(&it)), step it
// (O->vf20(&it) returns an entry, it[0] != 0 says the iteration continues) until the entry matches; returns the entry or 0.
//
//   uint32_t __thiscall FUN_005f7b00(void* this, uint32_t key);     // RET 4; ECX read (ESI = this+0x1212)
//
//   O = this + 0x1212 (tested for null by the original (`test esi,esi`): only when this == 0xFFFFEDEE; the null path returns 0)
//   O->vf18(&it) ;                                      // [vt+0x48], one stack argument = &it (12-byte local, sub esp,0xc), result ignored
//   e = O->vf20(&it) ;                                  // [vt+0x50], one stack argument, EAX AT THE CALL = &it (`lea eax,[esp+8] ; push eax`): preload thunk below
//   if (it[0] == 0) return 0 ;                          // `mov ecx,[esp+8] ; test ecx,ecx ; jz ret0` (the entry e is ignored then)
//   for (;;) { if (e->[+4] == key) return e ; e = O->vf20(&it) ; if (it[0] == 0) return 0 ; }
//
// EAX AT THE RET: 0 (xor eax,eax) or the matching entry = the vf20 result in full. Callee-EAX rule: vf20 goes through a naked preload thunk (EAX = &it); the entry pointer is dereferenced.
// cov_waiver: the jcc `jz 0x005F7B4C` at 0x005F7B0D (O == 0) is only taken for this == 0xFFFFEDEE; the original then returns 0 (xor eax,eax). pad: none.
// Slots 18 and 20 on O: receiver unknown slot 18, receiver unknown slot 20 (each push popped by its own call).
// Verified in the function lab (tests/lab/FUN_005f7b00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = obj, EDX = [obj], EAX = arg (the iterator pointer, as `lea eax,[esp+8]`), push arg, call [edx+0x50].
__declspec(naked) uint32_t __cdecl FUN_005f7b00_Vf20(void* /*obj*/, void* /*it*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [ecx]
        mov  eax, dword ptr [esp + 8]
        push eax
        call dword ptr [edx + 50h]
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_005f7b00(void* self, void* /*edx*/, uint32_t key) {
    uint8_t it[12];                                              // the original's frame: sub esp,0xc
    void* const o = (void*)((uintptr_t)self + 0x1212);
    if (!o) return 0u;
    h2::vcall<uint32_t>(o, 0x48 / 4, (void*)it);                  // slot 18
    uint32_t e = FUN_005f7b00_Vf20(o, (void*)it);                 // slot 20
    if (h2::rd<uint32_t>(it, 0) == 0) return 0u;
    for (;;) {
        if (key == h2::rd<uint32_t>((void*)(uintptr_t)e, 4)) return e;
        e = FUN_005f7b00_Vf20(o, (void*)it);
        if (h2::rd<uint32_t>(it, 0) == 0) return 0u;
    }
}

} // namespace h2::impl
