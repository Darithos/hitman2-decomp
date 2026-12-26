// FUN_005ee4e0 -- 0x005EE4E0 -- sound.cpp: when the sound engine's flag byte this+0x486D is set, wait until the object is ready (vf94 returns AL != 0), append two 8-byte command records to the
// command buffer (header word `a`, record size 8, then a second record 0x10000 / 8) and call vf80 (flush).
//
//   uint32_t __thiscall FUN_005ee4e0(void* this, uint32_t a);     // RET 4; ECX read (ESI = this); `entryEax` = the caller's EAX (the flag-clear path returns it with AL = 0)
//
//   if ([this+0x486D] == 0) return (entryEax & 0xFFFFFF00);       // only `mov al,[..] ; test al,al ; jz ret`: AL = 0, bits 8..31 are the caller's
//   while (!(AL of this->vf94())) ;                               // [vt+0x178], no stack argument, EAX at the call = the vtable pointer; the spin has an `lea ecx,[ecx]` filler before it
//   p = 0x005EFA80(this);                                         // __thiscall, no stack argument, RET 0 (7 bytes: `mov eax,[ecx+0x48A7] ; ret`) -> the write pointer
//   [this+0x48AB] = p ; [p] = a ; [p+4] = 8 ;
//   e = [this+0x48AB] + 8 ; [this+0x48AB] = e ; [e+4] = 8 ; [e] = 0x10000 ;      // [this+0x48AB] is RE-READ
//   return this->vf80();                                          // [vt+0x140], no stack argument, EAX at the call = e (the preload thunk below), result returned IN FULL
//
// EAX AT THE RET: the vf80 result in full; callee-EAX rule: preload thunks for vf94 (EAX = vtable pointer) and vf80 (EAX = e, EDX = the vtable pointer as in the original).
// pad 0x005EE4ED(3 bytes, skipped: `lea ecx,[ecx]` alignment filler before the spin loop). Slots 94 and 80 are called on `this`: receiver is the sound-engine class itself, slot 80 / 94: receiver unknown
// (class of the object this+0 vtable not named; no push is left over: both calls have no stack argument).
// Verified in the function lab (tests/lab/FUN_005ee4e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = obj, EAX = [obj] (the vtable pointer), call [eax+0x178]: returns EAX as the callee leaves it.
__declspec(naked) uint32_t __cdecl FUN_005ee4e0_Vf94(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        call dword ptr [eax + 178h]
        ret
    }
}
// ECX = obj, EDX = [obj] (the vtable pointer), EAX = eaxIn, call [edx+0x140].
__declspec(naked) uint32_t __cdecl FUN_005ee4e0_Vf80(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 140h]
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_005ee4e0(void* self, uint32_t entryEax, uint32_t a) {
    if (h2::rd<uint8_t>(self, 0x486D) == 0) return entryEax & 0xFFFFFF00u;
    while ((FUN_005ee4e0_Vf94(self) & 0xFFu) == 0) {
    }
    const uint32_t p = h2::callThis<uint32_t>(0x005EFA80, self);
    h2::wr<uint32_t>(self, 0x48AB, p);
    h2::wr<uint32_t>((void*)(uintptr_t)p, 0, a);
    h2::wr<uint32_t>((void*)(uintptr_t)p, 4, 8u);
    const uint32_t e = h2::rd<uint32_t>(self, 0x48AB) + 8u;
    h2::wr<uint32_t>(self, 0x48AB, e);
    h2::wr<uint32_t>((void*)(uintptr_t)e, 4, 8u);
    h2::wr<uint32_t>((void*)(uintptr_t)e, 0, 0x10000u);
    return FUN_005ee4e0_Vf80(self, e);
}

} // namespace h2::impl
