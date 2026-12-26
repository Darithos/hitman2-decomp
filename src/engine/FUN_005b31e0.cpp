// FUN_005b31e0 -- 0x005B31E0 -- zstring.cpp (module guess, census r1225): a __fastcall callback: calls slot 9 (+0x24) of `this` (ECX) with (edx_in, a) and returns
// its result.
//
//   uint32_t __fastcall FUN_005b31e0(void* self, void* edx_in, uint32_t a);   // RET 4; ECX and EDX are both INPUTS; EAX = the virtual callee's EAX
//
//   return self->vf9(edx_in, a);   // ECX = self unchanged; EAX at the call = self's vtable pointer; EDX at the call = edx_in; ESI saved/restored around it
//
// Referenced only by a pointer immediate in tracked code (0x005B33D9, `mov edx,0x005B31E0` before a callback registration call, as for its siblings at
// 0x005B3379 / 0x005B3386); no direct caller. Convention from the bytes: ECX read first (`mov eax,[ecx]`), EDX read (pushed) before written, [esp+4] read, RET 4.
// The callee pops 8 (frame evidence: after `push esi ; push edx ; call`, the original's `pop esi` must find the saved ESI and its RET 4 the return address:
// any other pop count breaks both). Receiver class unknown (`receiver unknown slot 9`).
// Callee-EAX rule: the call goes through a naked thunk that enters it like the original (EAX = the vtable pointer, EDX = edx_in, ECX = self); ESI at the
// call (= a in the original) is callee-saved and not an input. EDX is carried into the callee like the original (EDX live: the thunk loads it itself).
// Size 16 (capstone: 0x005B31E0..0x005B31EF, ends in `ret 4`). Verified in the function lab (tests/lab/FUN_005b31e0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

namespace {
// mov eax,[ecx] ; push a ; push edx ; call [eax+0x24]   (EAX = vtable, EDX = edx_in, ECX = self at the call)
__declspec(naked) uint32_t __stdcall F5b31e0_Call9(void* /*self*/, uint32_t /*d*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [esp + 8]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 12]
        push edx
        call dword ptr [eax + 0x24]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005b31e0(void* self, void* edx_in, uint32_t a) {
    return F5b31e0_Call9(self, (uint32_t)(uintptr_t)edx_in, a);
}

} // namespace h2::impl
