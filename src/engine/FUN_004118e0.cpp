// FUN_004118e0 -- 0x004118E0 -- vtable method (slot 10 of the class with vtable 0x0063BC38; data xref 0x0063BC60): clear the global 0x006A8C68 and tail-jump into 0x00412380.
//
//   uint32_t __thiscall FUN_004118e0(void* this);   // plain RET; EAX = what 0x00412380 leaves in EAX, computed from the CALLER's EAX on entry (entryEax)
//
//   [0x006A8C68] = 0;                       // dword store (a global: the pointer the game keeps to this object)
//   jmp 0x00412380                          // tail call, ECX = this untouched, EAX = the caller's EAX untouched; plain RET, no stack argument
//
// The jump target (the class's cleanup, 0x00412380: calls through the imported function pointer [0x0063B244] and ends with `mov al,[esi+0x3b]`) writes only AL of EAX on its last step, so
// the final EAX bits 8..31 are the result of its last import call or the EAX it got on entry. EAX at the jump is the caller's EAX, so the tail call goes through a naked thunk that
// preloads ECX = this, EAX = entryEax (the hook stub copies the caller's EAX into EDX for functions whose 2nd parameter is named entryEax).
// Verified in the function lab (tests/lab/FUN_004118e0.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,this ; mov eax,eaxIn ; call edx ; ret    -- the tail jump `jmp fn` with ECX/EAX as the original has them (callee: __thiscall, no stack argument)
__declspec(naked) uint32_t __stdcall E0_TailEax(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_004118e0(void* self, uint32_t entryEax) {
    h2::gset<uint32_t>(0x006A8C68, 0u);
    return E0_TailEax(h2::resolveCall(0x00412380), self, entryEax);
}

} // namespace h2::impl
