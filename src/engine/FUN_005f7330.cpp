// FUN_005f7330 -- 0x005F7330 -- sound object: drain the list held by the sub-object at a1+0xB4: for each item it yields, call this.vf11(a1, item) (sound.cpp).
//
//   uint32_t __thiscall FUN_005f7330(void* this, uint32_t a1);   // RET 4; EAX = the result of the last sub.vf20(...) call, or the CALLER's EAX when a1 + 0xB4 == 0 (nothing executed: entryEax)
//
//   sub = a1 + 0xB4;                                    // `lea esi,[ebx+0xB4] ; test esi,esi ; jz end` (only a1 == 0xFFFFFF4C gives 0)
//   if (sub == 0) return entryEax;
//   uint32_t loc[3];                                    // the original's 12-byte frame `sub esp,0xC`; the callees get &loc[0]
//   sub.vf18(&loc[0]);                                  // call [vtbl+0x48], one stack argument, ECX = sub, EAX = the vtable pointer (result ignored)
//   r = sub.vf20(&loc[0]);                              // call [vtbl+0x50], one stack argument, EAX = &loc[0] at the call; its result stays in EAX and is PUSHED below
//   while (loc[0] != 0) {                               // `mov ecx,[esp+0xC] ; test ecx,ecx ; jz end` / `jnz again`
//       this.vf11(a1, r);                               // call [vtbl+0x2C] of THIS: stack (a1, r), ECX = this, result ignored
//       r = sub.vf20(&loc[0]);                          // EAX = the vtable pointer [sub] at the call (`mov eax,[esi]` before `lea ecx`)
//   }
//   return r;
//
// Vtable slots read from the objects' own vtables (not identified: sub is a member object of the argument). vf20's result reaches EAX (and the pushed argument), so each vf20 call goes through a
// naked thunk entering the callee with the original's EAX (callee-EAX rule). The 12 bytes of `loc` are the room the original reserved (R2); the mock writes into them.
// Verified in the function lab (tests/lab/FUN_005f7330.cpp), entryEax through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// stdcall(sub, out): ecx = sub ; eax = [sub] ; push out ; call [eax+0x48] ; ret 8
__declspec(naked) uint32_t __stdcall F7330_Call48(void* /*sub*/, uint32_t* /*out*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x48]
        ret  8
    }
}
// stdcall(sub, out, eaxIn): ecx = sub ; eax = eaxIn ; edx = [sub] ; push out ; call [edx+0x50] ; ret 12
__declspec(naked) uint32_t __stdcall F7330_Call50(void* /*sub*/, uint32_t* /*out*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 12]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0x50]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005f7330(void* self, uint32_t entryEax, uint32_t a1) {
    void* const sub = reinterpret_cast<void*>(static_cast<uintptr_t>(a1 + 0xB4u));
    if (sub == nullptr) return entryEax;
    volatile uint32_t loc[3];                                    // 12 bytes of frame, as `sub esp,0xC`
    uint32_t* const out = const_cast<uint32_t*>(&loc[0]);
    F7330_Call48(sub, out);
    uint32_t r = F7330_Call50(sub, out, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out)));
    while (loc[0] != 0u) {
        h2::vcall<void>(self, 11, a1, r);
        r = F7330_Call50(sub, out, h2::rd<uint32_t>(sub, 0));
    }
    return r;
}

} // namespace h2::impl
