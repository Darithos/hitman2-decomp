// FUN_005fa2c0 -- 0x005FA2C0 -- vtable slot 7 of five sibling classes (0x00661730, 0x00661B58, 0x00661CD8, 0x00661E50, 0x006621D8): call this's vf9 (no argument) and return true.
//
//   uint32_t __thiscall FUN_005fa2c0(void* this);                    // plain RET, no stack argument; EAX = (r & 0xFFFFFF00) | 1, r = what the vf9 call leaves in EAX
//
//   this->vf9();                         // call [vt+0x24], no stack argument (slot targets: 0x005ECDD0 in four classes, 0x00404C80 = a bare `ret` in the fifth, both plain RET), ECX = this
//   return 1;                            // `mov al,1`: only AL is written
//
// EAX AT THE RET (R1, callee-EAX): `mov al,1` keeps bits 8..31 of whatever the call left. The fifth class's slot target is a bare `ret` (0x00404C80), which leaves EAX as it was at the call =
// the vtable pointer (`mov eax,[ecx]`), so the call goes through a naked thunk that loads ECX and EAX like the original.
// Verified in the function lab (tests/lab/FUN_005fa2c0.cpp: naked EAX pass-through mock). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

namespace {
// mov ecx,[esp+4](this) ; mov eax,[ecx] ; call [eax+0x24]      (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F2C0_Call9(void* /*self*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x24]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005fa2c0(void* self, void* /*edx*/) {
    const uint32_t r = F2C0_Call9(self);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
