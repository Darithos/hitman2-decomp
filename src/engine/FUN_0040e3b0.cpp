// FUN_0040e3b0 -- 0x0040E3B0 -- call slot 68 (+0x110) of this with (a1, a2), then return TRUE (AL = 1).
//
//   uint32_t __thiscall FUN_0040e3b0(void* this, uint32_t a1, uint32_t a2);       // RET 8 (data references only: 0x0063B9A8, 0x0063BAC8: vtable entries)
//
//   this->vf68(a1, a2);                    // push a2; push a1; ECX = this; call [eax+0x110]; the callee pops 8 (RET 8: pinned, the original ends in RET 8 right after)
//   return (EAX_of_the_call & 0xFFFFFF00) | 1;     // `mov al,1` writes only AL
//
// EAX AT THE RET: `mov al,1` replaces only the low byte: bits 8..31 are what the call left in EAX. The original has EAX = [this] (the vtable pointer) at the call, so a callee that leaves
// EAX alone leaves the vtable pointer's upper 24 bits there; the call goes through the naked thunk VCall68 (ECX = this, EAX = [this]).
// Verified in the function lab (tests/lab/FUN_0040e3b0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

namespace {
// mov ecx, obj ; mov eax, [ecx] ; push a2 ; push a1 ; call [eax+0x110]
__declspec(naked) uint32_t __stdcall FUN_0040e3b0_VCall68(void* /*obj*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 12]      // a2
        push dword ptr [esp + 12]      // a1
        call dword ptr [eax + 110h]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_0040e3b0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t r = FUN_0040e3b0_VCall68(self, a1, a2);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
