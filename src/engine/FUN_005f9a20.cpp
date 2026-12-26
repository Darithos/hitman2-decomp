// FUN_005f9a20 -- 0x005F9A20 -- soundgraph.cpp: store a private copy of a C string: when `str` is non-null, allocate strlen(str)+1 bytes (0x005D4FD0, __cdecl one stack argument), keep the block at
// this+0x802D, copy the string including its NUL, and then, when [this+0x8061] is non-null, call that object's vf4(str).
//
//   uint32_t __thiscall FUN_005f9a20(void* this, uint32_t a1 /*never read*/, const char* str);     // RET 8 (two stack arguments); ECX read (EBX = this); `entryEax` = the caller's EAX
//
//   if (!str) return entryEax ;                         // nothing writes EAX on this path (xor/mov eax never executed): the caller's EAX comes back
//   n = strlen(str) + 1 ;                               // `or ecx,-1 ; xor eax,eax ; mov edi,esi ; repne scasb ; not ecx` (the lab also drives a 0-length string)
//   p = 0x005D4FD0(n) ; [this+0x802D] = p ; copy str[0..n) to p ;           // byte loop `mov al,[ecx] ; inc ecx ; mov [edx],al ; inc edx ; test al,al ; jnz`
//   o = [this+0x8061] ; if (!o) return (p & 0xFFFFFF00) ;     // EAX = p with AL = 0 (the last copied byte is the NUL)
//   return o->vf4(str) ;                                // [vt+0x10], ONE stack argument, EAX AT THE CALL = the vtable pointer (`mov eax,[ecx]`): preload thunk, result returned IN FULL
//
// EAX AT THE RET: entryEax / (p & 0xFFFFFF00) / the vf4 result in full. pad 0x005F9A4C(4 bytes, skipped: `lea esp,[esp]` alignment filler before the copy loop).
// Slot 4 on [this+0x8061]: receiver unknown slot 4 (the push of str is popped by the call: the epilogue relies on it). The scasb is a plain strlen loop in C++ (the string must be NUL-terminated).
// Verified in the function lab (tests/lab/FUN_005f9a20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = obj, EAX = [obj] (the vtable pointer), push arg, call [eax+0x10].
__declspec(naked) uint32_t __cdecl FUN_005f9a20_Vf4(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 10h]
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_005f9a20(void* self, uint32_t entryEax, uint32_t /*a1*/, const char* str) {
    if (!str) return entryEax;
    uint32_t n = 0;
    while (str[n] != 0) ++n;
    ++n;                                                         // strlen + 1
    uint8_t* const p = (uint8_t*)(uintptr_t)h2::callCdecl<uint32_t>(0x005D4FD0, n);
    h2::wr<uint32_t>(self, 0x802D, (uint32_t)(uintptr_t)p);
    const uint8_t* s = (const uint8_t*)str;
    uint8_t* d = p;
    uint8_t ch;
    do {
        ch = *s++;
        *d++ = ch;
    } while (ch != 0);
    void* const o = h2::rdp(self, 0x8061);
    if (!o) return (uint32_t)(uintptr_t)p & 0xFFFFFF00u;
    return FUN_005f9a20_Vf4(o, (uint32_t)(uintptr_t)str);
}

} // namespace h2::impl
