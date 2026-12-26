// FUN_004127e0 -- 0x004127E0 -- create and configure a DirectInput8 device through the COM interface `p`: CreateDevice into [this+0x12], SetDataFormat, SetCooperativeLevel.
//
//   uint32_t __thiscall FUN_004127e0(void* this, void* p);        // RET 4; EAX = full: see below (only AL is "the result")
//
//   hr = p->vf3(this+0x2A, this+0x12, 0) ;                        // `call [edx+0xC]` (slot 3 of p's own vtable, __stdcall: p + 3 arguments, RET 0x10): IDirectInput8::CreateDevice(rguid, ppDevice, punkOuter)
//   if (hr != 0) return hr & 0xFFFFFF00 ;                         // `xor al,al`
//   dev = [this+0x12] ;
//   hr = dev->vf11(0x0065FC04) ;                                  // `call [ecx+0x2C]` (__stdcall: dev + 1 argument, RET 8): IDirectInputDevice8::SetDataFormat(lpdf)
//   if (hr != 0) return hr & 0xFFFFFF00 ;
//   hwnd = [[0x006A8C64] + 0x7D8] ;
//   dev = [this+0x12] ;                                           // re-read after the SetDataFormat call
//   hr = dev->vf13(hwnd, 5) ;                                     // `call [edx+0x34]` (__stdcall: dev + 2 arguments, RET 0xC): SetCooperativeLevel(hwnd, DISCL_EXCLUSIVE|DISCL_FOREGROUND-ish 5)
//   return ((0 - hr) & 0xFFFFFF00) | (hr == 0) ;                   // `neg eax ; sbb al,al ; inc al`: AL = 1 iff hr == 0, bits 8..31 = those of -hr
//
// The three calls are COM methods in another DLL: they return the HRESULT in all of EAX (no callee-EAX preload). Slots are displacement/4 of each interface object's own vtable
// (the function stores no vtable). Global read: 0x006A8C64 (g_pSysInterface).
// Verified in the function lab (tests/lab/FUN_004127e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_004127e0(void* self, void* /*edx*/, void* p) {
    typedef uint32_t(__stdcall * Com4)(void*, void*, void*, uint32_t);
    typedef uint32_t(__stdcall * Com2)(void*, uint32_t);
    typedef uint32_t(__stdcall * Com3)(void*, uint32_t, uint32_t);
    uint8_t* const s = static_cast<uint8_t*>(self);
    void** vt = reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(p, 0)));
    uint32_t hr = reinterpret_cast<Com4>(vt[3])(p, s + 0x2A, s + 0x12, 0u);
    if (hr != 0u) return hr & 0xFFFFFF00u;
    void* dev = h2::rdp(self, 0x12);
    void** dvt = reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(dev, 0)));
    hr = reinterpret_cast<Com2>(dvt[11])(dev, 0x0065FC04u);
    if (hr != 0u) return hr & 0xFFFFFF00u;
    const uint32_t hwnd = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x7D8);
    dev = h2::rdp(self, 0x12);
    dvt = reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(dev, 0)));
    hr = reinterpret_cast<Com3>(dvt[13])(dev, hwnd, 5u);
    return ((0u - hr) & 0xFFFFFF00u) | (hr == 0u ? 1u : 0u);
}

} // namespace h2::impl
