// FUN_005e73e0 -- 0x005E73E0 -- scriptvm.cpp (module guess): slot 11 of the vtable 0x006613B4 (stored by the constructor at 0x005E7022 / 0x005E72BF; 0x006613E0 holds this
// function): forward to slot 0 of the member object at this+0xAC with (arg, 0) and return its result.
//
//   uint32_t __thiscall FUN_005e73e0(void* this, uint32_t arg);          // RET 4
//
//   return ((Obj*)(this+0xAC))->vf0(arg, 0) ;
// Convention from the bytes: ECX read (`mov eax,[ecx+0xAC]`) before it is written, one stack argument, RET 4 = __thiscall (vtable slot only, no direct caller).
// Slot 0 of the member's vtable: receiver class unknown (an embedded object at +0xAC). Its pop count from the original's frame: two pushes (0, arg) and `ret 4` right after
// the call, which returns to the caller only if the slot pops exactly 8.
// EAX AT THE RET = the slot's EAX. Callee-EAX rule: the original enters the slot with EAX = the member's vtable pointer and EDX = arg; the call goes through the naked
// preload thunk FUN_005e73e0_CallEax, which enters it with the same ECX / EAX / EDX and the same two stack arguments.
// Verified in the function lab (tests/lab/FUN_005e73e0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

namespace {
// EDX = arg, ECX = obj, EAX = [obj] ; push 0 ; push arg ; call [EAX] (slot 0, pops 8)
__declspec(naked) uint32_t __stdcall FUN_005e73e0_CallEax(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  edx, dword ptr [esp + 8]
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push 0
        push edx
        call dword ptr [eax]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005e73e0(void* self, void* /*edx*/, uint32_t arg) {
    return FUN_005e73e0_CallEax(static_cast<uint8_t*>(self) + 0xAC, arg);
}

} // namespace h2::impl
