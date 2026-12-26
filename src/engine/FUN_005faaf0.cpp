// FUN_005faaf0 -- 0x005FAAF0 -- destructor body of the class with vtable 0x00662264 (called by FUN_005faad0 at 0x005FAAD3, and referenced as data from FUN_005fae70 / FUN_005f99d0): reset the
// vtable pointer to 0x00662264 and free the buffer at +0x43.
//
//   uint32_t __thiscall FUN_005faaf0(void* this);                    // plain RET, no stack argument; EAX = what 0x005F4400 leaves in EAX
//
//   arg = [this+0x43] ;                  // `mov eax,[ecx+0x43] ; push eax`  (EAX = arg stays loaded)
//   [this] = 0x00662264 ;                // vtable pointer
//   return 0x005F4400(arg) ;             // operator_delete: __cdecl, one argument (`pop ecx` afterwards); the result stays in EAX
//
// EAX AT THE RET (R1, callee-EAX): 0x005F4400 does `mov eax,[esp+4] ; ... call [vt+0xC] ; ret` (allocator vf3, which can return without writing EAX: EAX = the argument) or tail-jumps
// into CRT free with EAX = 0x006A8C58 (the allocator-global address); neither path writes all of EAX unconditionally, so EAX at the call matters: the call goes through a naked thunk that
// loads EAX = arg exactly like the original (`mov eax,[ecx+0x43] ; push eax`) and resolves the target through h2::resolveCall (lab mock; identity in the game).
// Verified in the function lab (tests/lab/FUN_005faaf0.cpp: naked EAX pass-through mock for 0x005F4400). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_005faaf0_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall FUN_005faaf0_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call FUN_005faaf0_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov eax,[esp+4](arg) ; push eax ; call 0x005F4400 ; pop ecx ; ret 4        (EAX = arg at the call; the callee is __cdecl and does not pop)
__declspec(naked) uint32_t __stdcall FUN_005faaf0_CallDelete(uint32_t /*arg*/) {
    __asm {
        mov  eax, [esp + 4]
        push eax
        push 0x005F4400
        call FUN_005faaf0_ResEdx
        call edx
        pop  ecx
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005faaf0(void* self, void* /*edx*/) {
    const uint32_t arg = h2::rd<uint32_t>(self, 0x43);
    h2::wr<uint32_t>(self, 0, 0x00662264u);
    return FUN_005faaf0_CallDelete(arg);
}

} // namespace h2::impl
