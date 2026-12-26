// FUN_005f5000 -- 0x005F5000 -- sound.cpp: release the five heap blocks a sound object owns (this+0x11F9, +0x11FD, +0x1201, +0x1205, +0x4) with the engine free function 0x005F4400
// (each only when non-null), then clear this+0x11F9 / 0x11FD / 0x1201 / 0x1205 / 0x11E9 / 0x11ED / 0x11F1 / 0x11F5 / 0x4 / 0x8 and the byte this+0x1209.
//
//   uint32_t __thiscall FUN_005f5000(void* this);     // plain RET, no stack argument (ECX = this is read first)
//
//   for (off : {0x11F9, 0x11FD, 0x1201, 0x1205, 0x4}) { p = [this+off]; if (p) FUN_005f4400(p); }     // 0x005F4400 is __cdecl, one stack argument (caller `add esp,4`)
//   [this+...] = 0 for the ten dwords and the byte listed above (the stores use EBX = 0).
//
// EAX AT THE RET: the original leaves EAX = the value tested last: 0 when [this+4] is null, else the RESULT of the last 0x005F4400 call. That callee ends in `call [vtable+0xC]` (a
// virtual free of the allocator object) or a jmp to 0x005A0D12, so it may return without writing EAX: its entry EAX is the freed pointer `p` (loaded by `mov eax,[esi+4]`). The last call goes
// through a naked preload thunk (EAX = p at the call, like the original); the earlier four results are overwritten and ignored.
// Verified in the function lab (tests/lab/FUN_005f5000.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl F5000_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall F5000_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call F5000_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov eax,p ; push eax ; call 0x005F4400 ; add esp,4   (cdecl, one argument; the result is whatever the callee leaves in EAX, entry EAX = p)
__declspec(naked) uint32_t __cdecl F5000_FreeEax(uint32_t /*p*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        push eax
        push 0x005F4400
        call F5000_ResEdx
        call edx
        add  esp, 4
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_005f5000(void* self, void* /*edx*/) {
    uint32_t p = h2::rd<uint32_t>(self, 0x11F9);
    if (p != 0) h2::callCdecl<uint32_t>(0x005F4400, p);
    p = h2::rd<uint32_t>(self, 0x11FD);
    if (p != 0) h2::callCdecl<uint32_t>(0x005F4400, p);
    p = h2::rd<uint32_t>(self, 0x1201);
    if (p != 0) h2::callCdecl<uint32_t>(0x005F4400, p);
    p = h2::rd<uint32_t>(self, 0x1205);
    if (p != 0) h2::callCdecl<uint32_t>(0x005F4400, p);
    p = h2::rd<uint32_t>(self, 0x4);
    uint32_t result = 0;                                         // EAX = [this+4] (null here) when the last block is not freed
    if (p != 0) result = F5000_FreeEax(p);
    h2::wr<uint32_t>(self, 0x11F9, 0u);
    h2::wr<uint32_t>(self, 0x11FD, 0u);
    h2::wr<uint32_t>(self, 0x1201, 0u);
    h2::wr<uint32_t>(self, 0x1205, 0u);
    h2::wr<uint32_t>(self, 0x11E9, 0u);
    h2::wr<uint32_t>(self, 0x11ED, 0u);
    h2::wr<uint32_t>(self, 0x11F1, 0u);
    h2::wr<uint32_t>(self, 0x11F5, 0u);
    h2::wr<uint32_t>(self, 0x4, 0u);
    h2::wr<uint32_t>(self, 0x8, 0u);
    h2::wr<uint8_t>(self, 0x1209, 0u);
    return result;
}

} // namespace h2::impl
