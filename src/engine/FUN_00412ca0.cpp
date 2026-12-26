// FUN_00412ca0 -- 0x00412CA0 (vtable slot 3 of the class at 0x0063BD00) -- Acquire the device at this+0x12 once:
//   dev = this->0x12; if (!dev) return 0;  r = dev->vtbl[7](dev) /* COM Acquire */ ;  this->0x11 = 1;  return (r & 0xFFFFFF00) | 1 (AL = 1);
//
//   uint32_t __thiscall FUN_00412ca0(void* this);            // plain RET, no stack argument
//
// EAX: null device -> 0 (the loaded null; `xor al,al`); else the HRESULT with AL forced to 1.
// Verified in the function lab (tests/lab/FUN_00412ca0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace {
// COM-style call through the vtable of `obj` (an IDirectInputDevice-like interface): __stdcall, the object is the only stack argument (ECX is not read by the callee;
// the original loads ECX = vtable pointer, which a COM method ignores).
inline uint32_t ComCall(void* obj, uintptr_t off) {
    typedef uint32_t(__stdcall * Fn)(void*);
    const void* const vt = h2::rdp(obj, 0);
    return reinterpret_cast<Fn>(static_cast<uintptr_t>(h2::rd<uint32_t>(vt, off)))(obj);
}
} // namespace

namespace h2::impl {

uint32_t __fastcall FUN_00412ca0(void* self, void* /*edx*/) {
    void* const dev = h2::rdp(self, 0x12);
    if (dev == nullptr) return 0u;
    const uint32_t r = ComCall(dev, 0x1C);
    h2::wr<uint8_t>(self, 0x11, 1);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
