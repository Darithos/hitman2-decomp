// FUN_005ecc00 -- 0x005ECC00 -- vtable method (slot 40 of the sound classes with vtables 0x00661730 ...): set the flag byte this+0xA273 to (a1 as byte != 0) && [this.vf41()+0xC8] != 0.
//
//   uint32_t __thiscall FUN_005ecc00(void* this, uint32_t a1);   // RET 4; EAX = (r & 0xFFFFFF00) | byte [this+0xA273], r = the result of the vf41 call (only AL is written: `mov al,[esi+0xA273]`)
//
//   r = this.vf41();                      // `mov eax,[esi] ; call [eax+0xA4]`: __thiscall, no stack argument, plain RET (every known slot-41 target), ECX = this
//   cl = (uint8_t)a1;                     // `mov cl,[esp+8]`: only the LOW BYTE of the stack argument is tested
//   byte [this+0xA273] = 0;               // stored BEFORE [r+0xC8] is read
//   if (cl != 0 && byte [r+0xC8] != 0) byte [this+0xA273] = 1;
//   return (r & 0xFFFFFF00) | byte [this+0xA273];
//
// Callee-EAX (R1/stricter wave rule): EAX bits 8..31 are those the vf41 call left, so a callee that returns without writing EAX would hand back the vtable pointer ([this], EAX at the
// call). The call goes through a naked thunk that enters the callee with EAX = the vtable pointer; the lab mock is a naked pass-through that sometimes returns its entry EAX. Known
// slot-41 targets (0x005F13C0 / 0x005F1420 / 0x005F2270 / 0x005F3B50) all write the full EAX; a subclass could override the slot.
// Callers: vtable slots only (0x006617D0, 0x00661BF8, 0x00661D78, 0x00661EF0). Convention from the asm (ECX = this, one stack argument, `RET 4`).
// Verified in the function lab (tests/lab/FUN_005ecc00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// ecx = obj ; eax = [obj] (the vtable pointer, as in the original) ; call [eax+0xA4]
__declspec(naked) uint32_t __stdcall FUN_005ecc00_Call41(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0xA4]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005ecc00(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t r = FUN_005ecc00_Call41(self);
    const uint8_t cl = static_cast<uint8_t>(a1);
    h2::wr<uint8_t>(self, 0xA273, 0u);
    if (cl != 0u) {
        if (h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), 0xC8) != 0u) h2::wr<uint8_t>(self, 0xA273, 1u);
    }
    return (r & 0xFFFFFF00u) | h2::rd<uint8_t>(self, 0xA273);
}

} // namespace h2::impl
