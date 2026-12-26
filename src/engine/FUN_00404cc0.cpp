// FUN_00404cc0 -- 0x00404CC0 (33 bytes) -- configreader: vtable slot 21 of the classes with the vtables 0x0063B5B0 / 0x0063B630 (stored by their constructors at
// 0x004037D6 / 0x004059CB; the dwords 0x0063B604 / 0x0063B684): read an integer value: look the key up through this->vf19 and convert the text with atoi, else
// return the default.
//
//   uint32_t __thiscall FUN_00404cc0(void* this, uint32_t key, uint32_t dflt);   // RET 8
//
//   s = this->vf19(key) ;          // `mov edx,[esp+4] ; mov eax,[ecx] ; push edx ; call [eax+0x4C]`: slot 19 = (0x4C) / 4 from the stored vtable 0x0063B5B0 / 0x0063B630
//   if (s) return atoi(s) ;        // `push eax ; call 0x005A13FC ; add esp,4`: 0x005A13FC = CRT atoi (__cdecl, one argument, `push [esp+4] ; call atol ; pop ecx ; ret`)
//   return dflt ;                  // `mov eax,[esp+8]`
// EAX AT THE RET: atoi's EAX, or dflt (all of EAX).
// Callee-EAX rule: the vf19 result is tested in full and then handed to atoi; a virtual callee that returns without writing EAX hands back the EAX at the call
// (the vtable pointer, `mov eax,[ecx]`), so the call goes through a naked thunk that enters with ECX = this, EAX = the vtable pointer and EDX = key, like the original.
// Pop count of slot 19: 4, from the frame (rule (az)): on the s == 0 path only `mov eax,[esp+8] ; ret 8` follow the call, which read dflt and return to the caller
// only if the call popped its one pushed dword. Slot 19 of both stored vtables is 0x00404CF0 (RET 4).
// No globals.
// Verified in the function lab (tests/lab/FUN_00404cc0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,key ; mov eax,[ecx] ; push edx ; call [eax+0x4C]   with ECX = self
__declspec(naked) uint32_t __stdcall F404CC0_Call19(void* /*self*/, uint32_t /*key*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        push edx
        call dword ptr [eax + 0x4C]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00404cc0(void* self, void* /*edx*/, uint32_t key, uint32_t dflt) {
    const uint32_t s = F404CC0_Call19(self, key);
    if (s != 0u) return h2::callCdecl<uint32_t>(0x005A13FC, s);
    return dflt;
}

} // namespace h2::impl
