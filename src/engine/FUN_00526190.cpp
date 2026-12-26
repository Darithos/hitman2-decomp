// FUN_00526190 -- 0x00526190 -- a method of a ZHitmanAction subclass (called from FUN_00526070 0x00526150, `mov ecx,esi ; call`): run the helper 0x005261D0 on this, clear two hitman flags through
// 0x0051BB40, then tell the hitman object at this+0x10 virtual 375 (+0x5DC) with the argument 1.
//
//   uint32_t __thiscall FUN_00526190(void* this);   // plain RET, no stack argument; EAX = the result of the virtual call (all of EAX as the callee left it)
//
//   0x005261D0(this);                              // __thiscall (ECX = this), plain RET (162 bytes); its result is dead (EAX is overwritten by `mov eax,[ecx]`)
//   0x0051BB40(this[+0xC]);                        // __thiscall (ECX = the hitman), plain RET (`xor al,al ; mov [ecx+0x112e],al ; mov [ecx+0x1174],al ; ret`); its result is dead
//   return this[+0x10]->vf375(1);                  // call [vt+0x5DC], one argument (RET 4); EAX at the call = the vtable pointer (`mov eax,[ecx]`)
//
// Callee-EAX: the virtual call's result is the function's EAX and the receiver is a loaded pointer (any class), so the call goes through a naked preload thunk (ECX = receiver, EAX = its vtable pointer).
// Verified in the function lab (tests/lab/FUN_00526190.cpp): naked EAX pass-through mock on slot 375, full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esi+0x10] ; mov eax,[ecx] ; push 1 ; call [eax+0x5DC]      (EAX = the vtable pointer at the call; the callee pops its 4 bytes)
__declspec(naked) uint32_t __stdcall F6190_Call5dc(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        call dword ptr [eax + 0x5DC]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00526190(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005261D0, self);
    h2::callThis<uint32_t>(0x0051BB40, h2::rdp(self, 0x0C));
    return F6190_Call5dc(h2::rdp(self, 0x10));
}

} // namespace h2::impl
