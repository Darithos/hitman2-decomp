// ZCar vtable slot 5 -- 0x0058FD80 -- save-game serialisation of a car: the base part (0x005952F0 = ZVehicle_vf005) and then every car field through the stream's operator<< helpers.
//
//   uint32_t __thiscall ZCar_vf005(ZCar* this, ZSaveGame* stream);        // RET 4; AL = 1 on success, the base's AL (0) on failure; EAX = see below
//
//   r = 0x005952F0(this, stream);                    // __thiscall RET 4 (ECX = this): the base class save; only AL is tested
//   if (AL(r) == 0) return r;                        // EAX = the base's FULL EAX (the original leaves it untouched: `pop edi; pop esi; ret 4`)
//   0x00593760(this+0x32E, stream);                  // __thiscall RET 4 (ECX = the embedded member)
//   operator<< helpers (all __thiscall RET 4 with ECX = stream, result = the stream; every argument is read from `this` RIGHT BEFORE its call):
//     0x0042BE80(&this+0x60)  0x0042BEC0(&this+0x6C)  0x0042BE80(&this+0xFBA)  0x0042BE80(&this+0xFC6)  0x0042BE80(&this+0xFD2)      // pointers (12 / 0x24 byte writers)
//     0x0042BDC0([this+0xFDE])  ([this+0xFE2])  ([this+0xFE6])                                                                       // dword values
//     stream->vf4(&this+0xFEB, 4)                       // `call [edx+0x10]`, 2 stack args (ptr pushed last = first); the vtable pointer is read before the pushes; result unused
//     0x0042BDC0([this+0xFEF])   0x0042BE00((uint8)[this+0xFF3])                                      // the byte is zero-extended (xor edx,edx; mov dl,..)
//     stream->vf4(&this+0xFF4, 4)
//     0x0042BDC0 of [this+] 0xFF8 0xFFC 0x1000 0x1004 0x1008 0x100C 0x1010 0x1014 0x1018 0x101C 0x1024 0x1028 0x102C 0x1020 0x1031 (unaligned dword: the original builds it in a pushed slot)
//     r = 0x0042BE00((uint8)[this+0xFEA])
//   return (r & 0xFFFFFF00) | 1;                     // `mov al,1`: only AL is written; bits 8..31 are the last helper's EAX (it returns `this` = the stream: `mov eax,esi`; plain call returns it)
//
// EAX AT THE RET: failure: the full EAX of 0x005952F0; success: (EAX of the last 0x0042BE00 call & ~0xFF) | 1. Callee-EAX: the 0x0042BE00 helper writes EAX fully (`mov eax,esi`); the base chain
// 0x005952F0 -> 0x005920B0 -> ... was checked with tools/audit_callee_eax.py (not leaky: no path returns the caller's entry EAX), so no entryEax / preload is needed.
// Order matters: every field is re-read after the previous call (a callee may change the object); the lab mocks change fields of `this` between the calls to prove it.
// Not checked by the lab: the real helpers (mocked), the real stream class behind vf4.
// Verified in the function lab (tests/lab/ZCar_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* off(void* self, uintptr_t o) { return static_cast<uint8_t*>(self) + o; }
} // namespace

uint32_t __fastcall ZCar_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t base = h2::callThis<uint32_t>(0x005952F0, self, stream);
    if ((base & 0xFFu) == 0u) return base;
    h2::callThis<uint32_t>(0x00593760, off(self, 0x32E), stream);
    h2::callThis<uint32_t>(0x0042BE80, stream, off(self, 0x60));
    h2::callThis<uint32_t>(0x0042BEC0, stream, off(self, 0x6C));
    h2::callThis<uint32_t>(0x0042BE80, stream, off(self, 0xFBA));
    h2::callThis<uint32_t>(0x0042BE80, stream, off(self, 0xFC6));
    h2::callThis<uint32_t>(0x0042BE80, stream, off(self, 0xFD2));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0xFDE));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0xFE2));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0xFE6));
    h2::vcall<uint32_t>(stream, 4, u32(off(self, 0xFEB)), 4u);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0xFEF));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0xFF3)));
    h2::vcall<uint32_t>(stream, 4, u32(off(self, 0xFF4)), 4u);
    static const uint16_t kOffs[] = {0xFF8, 0xFFC, 0x1000, 0x1004, 0x1008, 0x100C, 0x1010, 0x1014, 0x1018, 0x101C, 0x1024, 0x1028, 0x102C, 0x1020};
    for (uint16_t o : kOffs) h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, o));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x1031));
    const uint32_t last = h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0xFEA)));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
