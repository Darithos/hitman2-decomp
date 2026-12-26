// ZLNKWHANDS vtable slot 282 -- 0x00483A80 -- an "abstract method" stub: reports through the global handler [0x006A8C88] (g_pInt3Handler) or breaks, then returns 0.
//
//   uint32_t __thiscall ZLNKWHANDS_vf282(ZLNKWHANDS* this, uint32_t a1, ..., uint32_t a7);   // RET 0x1C (seven stack arguments, none of them used by the function itself)
//
// Original (17 bytes + a shared tail; Ghidra stops at the INT3, the bytes after it are `33 C0 C2 1C 00` = xor eax,eax / ret 0x1C):
//     h = [0x006A8C88];  if (h) call h  (EAX = h, ECX = this, NOTHING pushed: the handler is entered with the caller's own frame on the stack: [esp]=return into this
//                                        function, [esp+4]=the CALLER's return address, [esp+8..+0x20]=a1..a7)
//     else INT3;                                   // execution CONTINUES after the INT3 into the tail
//     return 0;                                    // xor eax,eax on EVERY path: EAX = 0 in full, never the handler's result
//
// The handler is entered exactly like the original does: ECX = this, EAX = the handler pointer, and the seven caller arguments are on the stack (re-pushed by the naked helper below,
// because the reimplementation is a normal function whose own frame is not the caller's; the "caller's return address" slot gets the reimplementation's own return address, which is
// the closest equivalent and cannot be compared in the lab: the test logs only a1..a7). The handler is assumed to be cdecl-like (plain RET: the original does not pop anything after
// the `call`; a handler that did `ret n` would corrupt the original's own frame, so it cannot be one) and to ignore EDX.
// Globals: 0x006A8C88 read once (the only global touched).
// Unchecked by the lab (it mocks the handler): the real handler's register use (EDX/EBX/ESI/EDI beyond the cdecl set) and how many of the 7 argument dwords it reads.
// The INT3 path (global == 0) is driven in the lab with a vectored handler that continues after the breakpoint (the original and ours both execute `int3`).
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf282.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"

namespace h2::impl {

namespace {
// stdcall helper (h, this, retaddr, a1..a7): ECX = this, EAX = h, push a7..a1 and the return-address slot, call h, drop the copy of the arguments.
__declspec(naked) void __stdcall ZLNKWHANDS_vf282_CallHandler(uint32_t /*h*/, void* /*self*/, uint32_t /*retaddr*/, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 40]        // a7 (retaddr is at +12, a1 at +16, a7 at +40; each push moves esp by 4, so +40 again gives a6, a5, ... a1, then retaddr)
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]        // a1
        push dword ptr [esp + 40]        // the caller's-return-address slot
        call eax
        add  esp, 32
        ret  40
    }
}
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf282(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7) {
    const uint32_t h = h2::g<uint32_t>(0x006A8C88);
    if (h != 0u) {
        ZLNKWHANDS_vf282_CallHandler(h, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(_ReturnAddress())), a1, a2, a3, a4, a5, a6, a7);
    } else {
        __debugbreak();                  // INT3; the original continues after it
    }
    return 0u;
}

} // namespace h2::impl
