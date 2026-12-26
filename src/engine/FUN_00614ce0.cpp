// FUN_00614ce0 -- 0x00614CE0 -- (ragdoll2.cpp) forward to the particle system held at this+0x17F: sub.GetParticlePos(arg1, arg0), through the function-pointer constant at 0x00664474.
//
//   uint32_t __thiscall FUN_00614ce0(void* this, uint32_t a0, uint32_t a1);     // RET 8; EAX = whatever the called function leaves in EAX
//
//   eax = a0 ; edx = a1 ; ecx = [this+0x17F] ; push eax(a0) ; push edx(a1) ; call [0x00664474] ; ret 8
// Pushes a0 first and a1 last, so the callee's FIRST stack argument is a1 and its second is a0. [0x00664474] is a .rdata dword that holds 0x004DF4C0 (ConstrainedParticleSystem::GetParticlePos,
// __thiscall, RET 8 = two stack arguments: arity read from that function's own `ret 8`); it is read at the call, like the original's `call [mem]`.
// EAX AT THE RET: the result of that call. 0x004DF4C0 is an original that starts with `mov eax,ecx`, but the rule is applied anyway: the call goes through a naked thunk that enters it with the
// original's EAX (= a0, from `mov eax,[esp+4]`), and the lab mock is a naked pass-through.
// Verified in the function lab (tests/lab/FUN_00614ce0.cpp: the .rdata slot is patched in the lab image and restored). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn   -- an original __thiscall callee with TWO stack arguments (RET 8); a1 is the first C argument (pushed last).
__declspec(naked) uint32_t __stdcall FUN_00614ce0_CallThisEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  edx, [esp + 12]            // fn
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall FUN_00614ce0(void* self, void* /*edx*/, uint32_t a0, uint32_t a1) {
    const uint32_t sub = h2::rd<uint32_t>(self, 0x17F);
    const uint32_t fn = h2::g<uint32_t>(0x00664474);
    return FUN_00614ce0_CallThisEax2(fn, sub, a0, a1, a0);
}

} // namespace h2::impl
