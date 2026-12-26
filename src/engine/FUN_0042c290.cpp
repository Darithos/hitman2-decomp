// FUN_0042c290 -- 0x0042C290 -- destructor body of the class with vtable 0x0063F658 (called by the scalar deleting destructor 0x0042C270 and by the callers 0x0047A31B, 0x0048A9CB,
// 0x00494AEB, ...): resets the vtable pointer and frees the buffer at this+0xC when there is one.
//
//   uint32_t __thiscall FUN_0042c290(void* this);   // plain RET, no stack argument; EAX = the CALLER's EAX when there is no buffer, else the result of operator_delete 0x004029D0
//
//   this[0] = 0x0063F658;
//   buf = this[0xC];  if (buf != 0) 0x004029D0(buf);   // operator_delete: __cdecl, `push ecx ; call ; pop ecx` (the callee does not pop)
//   return;                                            // EAX is never written by this function: entry EAX, or what operator_delete left
//
// Same shape as the verified FUN_00410cd0 (offset +8 there, +0xC here). R1 + callee-EAX: with no buffer the function returns the caller's EAX unchanged (`entryEax`: the hook stub copies the
// caller's EAX into EDX). With a buffer EAX is operator_delete's result, and operator_delete (0x004029D0: `call [vt+0xc]` of the global allocator, or `jmp 0x005A0D12`) may return without writing
// EAX / writing only part of it: EAX at its call is the caller's EAX on entry (nothing here touches EAX), so the call goes through a naked thunk that preloads EAX = entryEax; the lab mock
// sometimes returns without writing EAX.
// Verified in the function lab (tests/lab/FUN_0042c290.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov eax,eaxIn ; push p ; call edx ; add esp,4 ; ret      -- the original's `push ecx ; call 0x004029D0 ; pop ecx` with the caller's EAX preloaded
__declspec(naked) uint32_t __stdcall C290_CallDelEax(uintptr_t /*fn*/, uint32_t /*p*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  eax, [esp + 12]
        push dword ptr [esp + 8]
        call edx
        add  esp, 4
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_0042c290(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x0063F658u);
    const uint32_t buf = h2::rd<uint32_t>(self, 0x0C);
    if (buf == 0u) return entryEax;
    return C290_CallDelEax(h2::resolveCall(0x004029D0), buf, entryEax);
}

} // namespace h2::impl
