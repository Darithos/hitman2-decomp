// FUN_00599720 -- 0x00599720 -- free the buffer pointer stored at this+0 (zpathfinder3.cpp, a CPathRequestQueue / buffer holder destructor body): `if ([this] != 0) operator delete([this])`.
//
//   uint32_t __thiscall FUN_00599720(void* this);                    // plain RET, no stack argument; ECX is read, never written back to memory; [this] is NOT cleared
//
//   p = [this+0] ;  if (p == 0) return 0 ;           // EAX = p = 0 on the early path
//   return 0x004029D0(p) ;                           // operator delete, __cdecl, one stack argument (`push eax ; call ; pop ecx`); its EAX is the function's EAX
//
// CALLEE-EAX: 0x004029D0 is `mov ecx,[0x6A8C58] ; test ecx,ecx ; jz crt ; ... call [[ecx]+0xC] ; ret` / `jmp 0x005A0D12` (the CRT free, which does not write EAX on every path), so its
// result is whatever the allocator slot or the CRT leaves: EAX = p at the call (`mov eax,[ecx]`), and the call goes through a naked preload thunk that enters it with that EAX; the lab
// mock is a naked pass-through that sometimes returns its entry EAX unchanged.
// Verified in the function lab (tests/lab/FUN_00599720.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a ; mov eax,eaxIn ; call fn ; add esp,4   -- an original __cdecl callee (one stack argument, the caller pops it) entered with a chosen EAX.
__declspec(naked) uint32_t __stdcall FUN_00599720_CallCdeclEax1(uintptr_t fn, uint32_t eaxIn, uint32_t a) {
    __asm {
        push dword ptr [esp + 12]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        add  esp, 4
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_00599720(void* self, void* /*edx*/) {
    const uint32_t p = h2::rd<uint32_t>(self, 0);
    if (p == 0u) return 0u;
    return FUN_00599720_CallCdeclEax1(h2::resolveCall(0x004029D0), p, p);
}

} // namespace h2::impl
