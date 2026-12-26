// FUN_0054d5f0 -- 0x0054D5F0 -- unless the byte at this+0xC5 is set, send the message pair (0x110, 0) through the object's own virtual slot 23. (Source file mainmenu.cpp; vtable data
// 0x0065BF24 = slot 47 of the vtable 0x0065BE68 that the constructor 0x0054E3D0 stores; no direct caller.)
//
//   uint32_t __thiscall FUN_0054d5f0(void* this);     // plain RET, no stack argument, reads ECX; EAX: see below
//
//   if ([this+0xC5] != 0) return;             // `mov al,[ecx+0xC5] ; test al,al ; jnz ret`: ONLY AL is written, EAX = (caller's EAX & 0xFFFFFF00) | AL: `entryEax`
//   return this->vf23(0x110, 0);              // `mov eax,[ecx] ; push 0 ; push 0x110 ; call [eax+0x5C]`: __thiscall, TWO stack arguments (first C argument = 0x110, the last one
//                                             // pushed), result stays in EAX. Slot 23 = (0x5C)/4: stored vtable 0x0065BE68 -> 0x0065BEC4 -> 0x0042C3A0 (RET 8, reads [esp+4] and byte [esp+0xC])
//
// Callee-EAX: the call goes through a naked preload thunk that enters the callee with EAX = the vtable pointer (`mov eax,[ecx]`) like the original (a subclass may override slot 23).
// Verified in the function lab (tests/lab/FUN_0054d5f0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// push arg1 ; push arg0 ; mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx   -- a __thiscall virtual method with TWO stack arguments (arg0 = first C argument) that may return without writing EAX
__declspec(naked) uint32_t __stdcall FUN_0054d5f0_CallEax2(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*arg0*/, uint32_t /*arg1*/) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
uintptr_t FUN_0054d5f0_slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
uint32_t FUN_0054d5f0_bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_0054d5f0(void* self, uint32_t entryEax) {
    const uint8_t al = h2::rd<uint8_t>(self, 0xC5);
    if (al != 0) return (entryEax & 0xFFFFFF00u) | al;
    const uint32_t vt = h2::rd<uint32_t>(self, 0);                     // mov eax,[ecx]: EAX at the call = the vtable pointer
    return FUN_0054d5f0_CallEax2(FUN_0054d5f0_slotFn(self, 23), FUN_0054d5f0_bits(self), vt, 0x110u, 0u);
}

} // namespace h2::impl
