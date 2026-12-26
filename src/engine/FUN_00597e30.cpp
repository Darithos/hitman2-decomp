// FUN_00597e30 -- 0x00597E30 -- movealongpath.cpp: preset of a move-along-path object (one of three siblings 0x00597E30 / 0x00597E80 / 0x00597ED0): stores four float constants at this+0x11..0x1D,
// resets the two sub-objects at this+0x4D and this+0x85 (0x00598560, __thiscall, no stack argument, plain RET) and passes a1 to 0x005988B0 on this+0x21.
//
//   uint32_t __thiscall FUN_00597e30(void* this, float a1);   // RET 4; EAX = what 0x005988B0 leaves in EAX
//
//   this[0x11] = -1000.0f (0xC47A0000); this[0x15] = 40.0f (0x42200000); this[0x19] = 120.0f (0x42F00000); this[0x1D] = 60.0f (0x42700000);
//   0x00598560(this+0x4D); 0x00598560(this+0x85);  return 0x005988B0(this+0x21, a1);
//
// Callee-EAX: EAX at the 0x005988B0 call is a1 (`mov eax,[esp+8]`, not overwritten) and 0x005988B0 ends with `fnstsw ax` plus a call whose own EAX is not all-defined, so the result can carry a1's
// upper bits: the last call goes through a naked preload thunk (ECX, EAX = a1, one stack arg) and the lab mock is a naked pass-through. The two 0x00598560 results are not used.
// Verified in tests/lab/FUN_00597e30.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl sri00597e30_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall sri00597e30_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call sri00597e30_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov eax,[esp+8](a1) ; push eax ; lea ecx,[esi+0x21] ; call 0x005988B0   (EAX = a1 at the call)
__declspec(naked) uint32_t __stdcall sri00597e30_Call5988B0(void* /*obj*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        push eax
        push 0x005988B0
        call sri00597e30_ResEdx
        call edx
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00597e30(void* self, void* /*edx*/, uint32_t a1) {
    h2::wr<uint32_t>(self, 0x11, 0xC47A0000u);
    h2::wr<uint32_t>(self, 0x15, 0x42200000u);
    h2::wr<uint32_t>(self, 0x19, 0x42F00000u);
    h2::wr<uint32_t>(self, 0x1D, 0x42700000u);
    h2::callThis<uint32_t>(0x00598560, static_cast<uint8_t*>(self) + 0x4D);
    h2::callThis<uint32_t>(0x00598560, static_cast<uint8_t*>(self) + 0x85);
    return sri00597e30_Call5988B0(static_cast<uint8_t*>(self) + 0x21, a1);
}

} // namespace h2::impl
