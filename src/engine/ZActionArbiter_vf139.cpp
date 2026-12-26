// ZActionArbiter vtable slot 139 -- 0x00461540 -- free the buffer pointer stored at +0x111 (an UNALIGNED dword) and clear it.
//
//   uint32_t __thiscall ZActionArbiter_vf139(ZActionArbiter* this);     // plain RET (no stack args); EAX = 0 when there was no buffer, else the result of 0x004029D0
//
// p = *(uint32_t*)(this + 0x111)               (unaligned dword load)
// if (p == 0) return 0                         (`test eax,eax; jz`: EAX is the loaded value, 0)
// r = 0x004029D0(p)                            (__cdecl, one stack argument popped by the caller: the allocator's free)
// *(uint32_t*)(this + 0x111) = 0               (stored AFTER the call; the value is not re-read)
// return r                                     (the call is the last thing that writes EAX: `pop esi; ret` follows)
//
// EAX AT THE RET: 0x004029D0 is `if (allocator) allocator->vf3(p) else jmp 0x005A0D12 (the CRT free)`. It writes EAX itself on the allocator path (`mov eax,[ecx]` first), but the CRT free
// has `ret`s that leave EAX as it was at entry. In the original the EAX at that call is the loaded pointer p (the value that was just pushed), so the call goes through a naked
// thunk that pushes p AND preloads EAX = p and ECX = this (ZActionArbiter_vf139_CallFree), exactly as the original has them.
// Verified in the function lab (tests/lab/ZActionArbiter_vf139.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov edx, fn ; mov ecx, ecxv ; mov eax, arg ; push arg ; call fn ; add esp,4   -- an original __cdecl callee with one stack argument whose EAX may be the entry EAX.
__declspec(naked) uint32_t __stdcall ZActionArbiter_vf139_CallFree(uintptr_t fn, uint32_t ecxv, uint32_t arg) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push eax
        call edx
        add  esp, 4
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZActionArbiter_vf139(void* self, void* /*edx*/) {
    const uint32_t p = rd<uint32_t>(self, 0x111);
    if (p == 0) return 0u;
    const uint32_t r = ZActionArbiter_vf139_CallFree(h2::resolveCall(0x004029D0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), p);
    wr<uint32_t>(self, 0x111, 0u);
    return r;
}

} // namespace h2::impl
