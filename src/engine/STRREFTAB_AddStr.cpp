// STRREFTAB::AddStr -- 0x005AFDF0 -- (data ref 0x0065F230: slot 29 of the vtable at 0x0065F1C0; direct caller 0x00415783: `push esi ; lea ecx,[esp+0x2c] ; call`) add a string to the table unless it
// is already there.
//
//   uint32_t __thiscall STRREFTAB_AddStr(void* this, const char* str);       // RET 4; EAX = 0 when the string exists, else the result of this->vf29(str)
//
//   if (this->vf31(str) & 0xFF) return 0;              // call [vt+0x7C], one stack argument (target 0x005AFF70 ends in RET 4 and returns a bool in AL): tested with `test al,al`, ONLY the low byte
//   return this->vf29(str);                            // call [vt+0x74], one stack argument (target 0x005AFD90 ends in RET 4: copies the string, adds it); ECX = this; the last call: its EAX is ours
//
// The `xor eax,eax` path returns a full 0. Callee-EAX rule (central audit 2026-11-23): the real slot-29 target (0x005AFD90) writes EAX, but a subclass may override the slot with a function
// that returns without writing EAX (e.g. 0x004BA160), and then the original returns the EAX it had AT THE CALL = the first call's full result (`call [eax+0x7C]`, `test al,al`, `jnz` not
// taken; nothing touches EAX before `call [edx+0x74]`). So the second call goes through a naked preload thunk (CallVf31Eax preloads EAX = the vtable pointer for the first call; CallVf29Eax: ECX = this, EAX = the vf31 result, EDX = the vtable, one stack
// argument) and the lab mock is a naked EAX pass-through. The vtable pointer is re-read before the second call (`mov edx,[esi]`).
// Verified in the function lab (tests/lab/STRREFTAB_AddStr.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __stdcall(self, str): EAX = [self] (the vtable pointer, as at the original's first call), ECX = self; pushes str and calls vtable slot 31 (0x7C); returns the callee's EAX untouched.
__declspec(naked) uint32_t __stdcall STRREFTAB_AddStr_CallVf31Eax(void* /*self*/, const char* /*str*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x7C]
        ret  8
    }
}
// __stdcall(self, eaxIn, str): ECX = self, EAX = eaxIn, EDX = [self]; pushes str and calls vtable slot 29 (0x74); returns the callee's EAX untouched.
__declspec(naked) uint32_t __stdcall STRREFTAB_AddStr_CallVf29Eax(void* /*self*/, uint32_t /*eaxIn*/, const char* /*str*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 12]
        call dword ptr [edx + 0x74]
        ret  12
    }
}
} // namespace

uint32_t __fastcall STRREFTAB_AddStr(void* self, void* /*edx*/, const char* str) {
    const uint32_t found = STRREFTAB_AddStr_CallVf31Eax(self, str);
    if (static_cast<uint8_t>(found) != 0) return 0u;
    return STRREFTAB_AddStr_CallVf29Eax(self, found, str);
}

} // namespace h2::impl
