// FUN_0041b430 -- 0x0041B430 -- sysmemps2new.cpp: check one allocated block of the memory manager: re-compute its header hash, then check the end-of-block guard dword; each failure is reported
// through virtual slot 29 (a two-argument message call) of `this`.
//
//   uint32_t __thiscall FUN_0041b430(void* this, void* blk);   // RET 4 (ECX = this: `mov esi,ecx`); EAX = (x & 0xFFFFFF00) | bl on the normal path, (r & 0xFFFFFF00) | 1 on the guard-failure path
//
//   h0 = [blk+0x10];  0x0041ACA0(blk+0x20);                    // __stdcall-like (RET 4; it loads its argument from the stack and ignores ECX), refreshes the header hash [blk+0x10]
//   bl = 0;
//   if ([blk+0x10] != h0) { this.vf29(0x006844A8, blk);  bl = 1; }          // slot 29 of vtable 0x0063C158 (stored by 0x0041B281 / 0x0041B34D, same class), target 0x0041B3A0 (RET 8)
//   x = [blk+0x18] & 0x1FFFFFFF;                                              // EAX = x from here on
//   if ([blk + x + 0x20] != 0x87654321) {                                     // the guard dword behind the block
//       r = this.vf29(0x00684494, blk);                                       // entered with EAX = x (callee-EAX rule: the call goes through a naked preload thunk)
//       return (r & 0xFFFFFF00) | 1;
//   }
//   return (x & 0xFFFFFF00) | bl;                                              // `mov al,bl`
//
// The first vf29 call's result is overwritten by `mov eax,[edi+0x18]` and is not returned; only the second one reaches EAX, through `mov al,1` (bits 8..31 stay the callee's). Both calls go through
// the naked preload thunk (entry EAX = 0x0041ACA0's result resp. x), 0x0041ACA0 writes all of EAX (`mov eax,[ecx-8]` first).
// Verified in the function lab (tests/lab/FUN_0041b430.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,this ; mov eax,eaxIn ; mov edx,[ecx] ; push blk ; push msg ; call [edx+0x74]   (EAX = eaxIn at the call: 0x0041ACA0's result for the first call, x for the second)
__declspec(naked) uint32_t __stdcall F1b430_Call(void* /*self*/, void* /*blk*/, uint32_t /*eaxIn*/, uint32_t /*msg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 12]
        mov  edx, [ecx]
        push dword ptr [esp + 8]
        push dword ptr [esp + 20]
        call dword ptr [edx + 0x74]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_0041b430(void* self, void* /*edx*/, void* blk) {
    uint8_t* const b = static_cast<uint8_t*>(blk);
    const uint32_t h0 = h2::rd<uint32_t>(blk, 0x10);
    const uint32_t r1 = h2::callStd<uint32_t>(0x0041ACA0, static_cast<void*>(b + 0x20));
    uint32_t bl = 0;
    if (h2::rd<uint32_t>(blk, 0x10) != h0) {
        F1b430_Call(self, blk, r1, 0x006844A8u);
        bl = 1;
    }
    const uint32_t x = h2::rd<uint32_t>(blk, 0x18) & 0x1FFFFFFFu;
    if (h2::rd<uint32_t>(blk, x + 0x20) != 0x87654321u) {
        const uint32_t r = F1b430_Call(self, blk, x, 0x00684494u);
        return (r & 0xFFFFFF00u) | 1u;
    }
    return (x & 0xFFFFFF00u) | bl;
}

} // namespace h2::impl
