// FUN_00412860 -- 0x00412860 -- call the device interface's method at vtable slot 7 (Acquire) up to `retries + 1` times while it reports the transient errors 0x8007001E / 0x8007000C, and flag
// the object (byte [this+0x11] = 1) when it ends with any other result.
//
//   uint32_t __thiscall FUN_00412860(void* this, uint32_t retries);   // RET 4; EAX = 0 when [this+0x12] == 0, else (HRESULT & 0xFFFFFF00) | 1 (`mov al,1`: bits 8..31 are the last result's)
//
//   if ([this+0x12] == 0) return 0 ;                              // `xor al,al` with EAX = 0 (just loaded)
//   do {
//       dev = [this+0x12] ; hr = dev->vf7() ;                     // `call [ecx+0x1C]`, __stdcall: dev on the stack, RET 4 (IDirectInputDevice8::Acquire); slot of the device's own vtable
//       if (hr != 0x8007001E && hr != 0x8007000C) break ;
//   } while (retries-- > 0) ;                                     // `mov edx,edi ; dec edi ; test edx,edx ; ja` : unsigned > 0
//   if (hr != 0x8007001E && hr != 0x8007000C) byte [this+0x11] = 1 ;
//   return (hr & 0xFFFFFF00) | 1 ;
//
// COM methods return the HRESULT in all of EAX (no callee-EAX preload). Verified in the function lab (tests/lab/FUN_00412860.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00412860(void* self, void* /*edx*/, uint32_t retries) {
    typedef uint32_t(__stdcall * Com1)(void*);
    if (h2::rd<uint32_t>(self, 0x12) == 0u) return 0u;
    uint32_t hr;
    for (;;) {
        void* const dev = h2::rdp(self, 0x12);
        void** vt = reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(dev, 0)));
        hr = reinterpret_cast<Com1>(vt[7])(dev);
        if (hr == 0x8007001Eu || hr == 0x8007000Cu) {
            const uint32_t t = retries;
            --retries;
            if (t > 0u) continue;
        }
        break;
    }
    if (hr != 0x8007001Eu && hr != 0x8007000Cu) h2::wr<uint8_t>(self, 0x11, 1);
    return (hr & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
