// FUN_004fd260 -- 0x004FD260 -- vtable method (data reference 0x00655CA4; the class overrides the base method 0x00506FB0 that this one wraps): run the base implementation 0x00506FB0, then, when the first argument
// equals the dword at this+0x265, call this.vf58 with the address of a string.
//
//   uint32_t __thiscall FUN_004fd260(void* this, uint32_t a, uint32_t b);   // RET 8; EAX = see below
//
//   r = 0x00506FB0(this, a, b);                       // __thiscall, 2 stack arguments (RET 8); `mov eax,[esp+8]` first thing: it never leaks the caller's EAX
//   if (a == *(uint32_t*)(this + 0x265))              // `cmp edi,[esi+0x265]` (unaligned dword)
//       r = this.vf58(0x0068CFBC /*address of a global, a string*/);   // `mov edx,[esi] ; push 0x68cfbc ; mov ecx,esi ; call [edx+0xe8]`: ONE stack argument, RET 4 in the slot target 0x00461030
//   return r;
//
// EAX: the result of 0x00506FB0 (the callee ends in a virtual call whose result stays in EAX: all of EAX as it leaves it), or, on the equal path, the vf58 result in full as the callee leaves it.
// Callee-EAX: the vf58 slot of the class (0x00461030: `call [eax+0x80] ; ret 4`, so it returns whatever that slot leaves) may return without writing EAX, and a subclass can override it; so the call goes
// through a naked preload thunk (ECX = this, EAX = r = the EAX the original has at the call, EDX = the vtable pointer) and the lab mock is a naked pass-through that sometimes returns its entry EAX.
// 0x00506FB0 is a direct call (not preloaded): it writes EAX first thing (`mov eax,[esp+8]`), so the caller's EAX never reaches its result.
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, two stack arguments, `ret 8`).
// Verified in the function lab (tests/lab/FUN_004fd260.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,[esi] ; push a1 ; mov ecx,esi ; call [edx+0xE8]   with EAX = eaxIn at the call (the vtable pointer is read before the push, like the original)
__declspec(naked) uint32_t __stdcall F260_CallVf58(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [edx + 0xE8]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_004fd260(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    uint32_t r = h2::callThis<uint32_t>(0x00506FB0, self, a, b);
    if (a == h2::rd<uint32_t>(self, 0x265))
        r = F260_CallVf58(self, r, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068CFBC))));
    return r;
}

} // namespace h2::impl
