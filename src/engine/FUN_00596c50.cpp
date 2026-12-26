// FUN_00596c50 -- 0x00596C50 -- load method of a vehicle sub-class (the twin of FUN_00596c10; called by FUN_00593950 at 0x00593B03): read the vector at +4, the id at +0x18 (through 0x0042C0E0,
// which writes it back through the pointer), the vector at +0x1C and the sub-object at +0x28 from the load stream; returns true.
//
//   uint32_t __thiscall FUN_00596c50(void* this, void* stream);     // RET 4; EAX = (r & 0xFFFFFF00) | 1 where r = the result of the LAST call (`mov al,1` writes only AL)
//
//   0x0042BEA0(stream, this+4);                       // __thiscall on the stream (ECX = stream = edi), one stack argument, RET 4 (reads 12 bytes through the stream's vtable; returns the stream)
//   0x0042C0E0(stream, this+0x18);                    // __thiscall, one argument = a POINTER to the field (RET 4): the callee stores the looked-up id through it
//   0x0042BEA0(stream, this+0x1C);
//   r = 0x00596970(this+0x28, stream);                // __thiscall, one argument (RET 4), 142 bytes: the sub-object's own load; it writes only AL (`mov al,1`)
//   return (r & 0xFFFFFF00) | 1;
//
// Callee-EAX (R1): 0x00596970 ends `mov al,1` after its own calls, so EAX bits 8..31 are whatever its last call left; the original enters it with EAX = the result of the previous call
// (0x0042BEA0, which returns its ECX). The call goes through a naked preload thunk that loads EAX like the original, and the lab mocks 0x00596970 with a naked pass-through that returns its
// entry EAX unchanged / with only AL replaced / random. The three earlier results are dead.
// Convention from the asm (`mov esi,ecx`, `[esp+0xc]` = the argument after two pushes, `ret 4`) and the caller 0x00593B03. No PS2 twin.
// Verified in the function lab (tests/lab/FUN_00596c50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_00596c50_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall FUN_00596c50_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call FUN_00596c50_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov eax,eaxIn ; push arg ; mov ecx,subObj ; call 0x00596970   (__thiscall, one stack argument popped by the callee, EAX = the previous call's result at the call)
__declspec(naked) uint32_t __stdcall FUN_00596c50_Call596970(void* /*subObj*/, uint32_t /*eaxIn*/, void* /*stream*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        push dword ptr [esp + 12]
        push 0x00596970
        call FUN_00596c50_ResEdx
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_00596c50(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0042BEA0, stream, static_cast<void*>(p + 4));
    h2::callThis<uint32_t>(0x0042C0E0, stream, static_cast<void*>(p + 0x18));
    const uint32_t r3 = h2::callThis<uint32_t>(0x0042BEA0, stream, static_cast<void*>(p + 0x1C));
    const uint32_t r = FUN_00596c50_Call596970(p + 0x28, r3, stream);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
