// FUN_005f4350 -- 0x005F4350 -- release the two COM-style interface pointers of a sound object (sound.cpp): this+0xA278 (two calls: slot 18 then slot 2 = Release) and this+0xA274
// (slot 2 = Release), then clear both fields.
//
//   uint32_t __thiscall FUN_005f4350(void* this);     // plain RET, no stack argument; EAX = the last Release result, or 0 when this+0xA274 is null
//
//   p = [this+0xA278];
//   if (p) { COM(p, slot 18 = vtbl+0x48)(p);  p = [this+0xA278] (re-read);  COM(p, slot 2 = vtbl+8)(p);  [this+0xA278] = 0; }
//   q = [this+0xA274];
//   r = q ? COM(q, slot 2 = vtbl+8)(q) : 0;           // `mov eax,[this+0xA274] ; test ; jz` leaves EAX = 0 on the null path
//   [this+0xA274] = 0;  return r;
//
// The calls are COM-style: ECX = the object's VTABLE pointer (`mov ecx,[eax] ; push eax ; call [ecx+n]`), the object is the one stack argument and the callee pops it (RET 4, stdcall).
// Callee-EAX rule: the Release result reaches EAX, so the call goes through a naked thunk that enters the callee with EAX = the object pointer (as the original) and ECX = the vtable.
// Verified in the function lab (tests/lab/FUN_005f4350.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov eax,[esp+4] ; mov ecx,[eax] ; push eax ; call [ecx+0x48] ; ret 4        (EAX = object at the call, ECX = its vtable)
__declspec(naked) uint32_t __stdcall F4350_Call48(void* /*obj*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        mov  ecx, dword ptr [eax]
        push eax
        call dword ptr [ecx + 0x48]
        ret  4
    }
}
// same with slot 2 (vtbl+8, Release)
__declspec(naked) uint32_t __stdcall F4350_Call8(void* /*obj*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        mov  ecx, dword ptr [eax]
        push eax
        call dword ptr [ecx + 8]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005f4350(void* self, void* /*edx*/) {
    void* p = h2::rdp(self, 0xA278);
    if (p) {
        F4350_Call48(p);
        p = h2::rdp(self, 0xA278);
        F4350_Call8(p);
        h2::wr<uint32_t>(self, 0xA278, 0u);
    }
    void* q = h2::rdp(self, 0xA274);
    uint32_t r = 0u;
    if (q) r = F4350_Call8(q);
    h2::wr<uint32_t>(self, 0xA274, 0u);
    return r;
}

} // namespace h2::impl
