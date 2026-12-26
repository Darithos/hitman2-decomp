// FUN_00412cf0 -- 0x00412CF0 (vtable slot 4 of the class at 0x0063BD00) -- Unacquire the device at this+0x12:
//   dev = this->0x12; if (!dev) return 0;  dev->vtbl[8](dev) /* COM Unacquire */ ;  this->0x11 = 0;  return (r & 0xFFFFFF00) | 1 (AL = 1);
//
//   uint32_t __thiscall FUN_00412cf0(void* this);            // plain RET, no stack argument
//
// EAX: null device -> 0 (the loaded null; `xor al,al`); else the HRESULT with AL forced to 1.
// Verified in the function lab (tests/lab/FUN_00412cf0.cpp). Not hooked into the game.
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

uint32_t __fastcall FUN_00412cf0(void* self, void* /*edx*/) {
    void* const dev = h2::rdp(self, 0x12);
    if (dev == nullptr) return 0u;
    const uint32_t r = ComCall(dev, 0x20);
    h2::wr<uint8_t>(self, 0x11, 0);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
