// FUN_005eea90 -- 0x005EEA90 -- call vtable slot 114 of this once for every entry of an offset table (sound.cpp).
//
//   uint32_t __thiscall FUN_005eea90(void* this, uint32_t a1, uint32_t count, uint32_t a3);   // RET 12 (a3 is never read); EAX = the last slot call's result, or the CALLER's EAX when count == 0
//
//   if (count == 0) return;                                  // EAX untouched: entryEax
//   base = [this+0x4A04] + a1;                               // read once
//   for (i = 0; i < count; ++i)                              // unsigned `jc` loop
//       r = this.vf114( [base + i*4] + [this+0x4A04] );      // call [vtbl+0x1C8]; [this+0x4A04] is RE-READ every iteration; one stack argument, ECX = this
//   return r;
//
// vf114 (vtbl+0x1C8): the slot of the stored vtable 0x00661658 (the class of the SEH constructors 0x005EC5A0 / 0x005EC620) is `mov eax,[ecx] ; jmp [eax+0x168]`, a forwarding thunk whose
// target (and RET n) belongs to the receiver's real class: one stack argument is taken from the push count. Callee-EAX rule: the call goes through a naked thunk entering the callee with
// EAX = the vtable pointer ([this], as the original's `mov eax,[esi]`), because a slot may return without writing EAX.
// pad 005EEAAE (2 bytes, `mov edi,edi`, executed on the fall-through into the loop at 0x005EEAB0): alignment filler not reproduced.
// Verified in the function lab (tests/lab/FUN_005eea90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4] ; mov eax,[ecx] ; push [esp+8] ; call [eax+0x1C8] ; ret 8
__declspec(naked) uint32_t __stdcall F5eea90_Call114(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x1C8]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005eea90(void* self, uint32_t entryEax, uint32_t a1, uint32_t count, uint32_t /*a3*/) {
    if (count == 0u) return entryEax;
    const uint32_t base = h2::rd<uint32_t>(self, 0x4A04) + a1;
    uint32_t r = entryEax;
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t v = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(base)), i * 4u);
        const uint32_t d = h2::rd<uint32_t>(self, 0x4A04);
        r = F5eea90_Call114(self, v + d);
    }
    return r;
}

} // namespace h2::impl
