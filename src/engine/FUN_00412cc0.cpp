// FUN_00412cc0 -- 0x00412CC0 (called from 0x00412C4E and 0x00412D62 with ECX = this) -- Acquire the device at this+0x12 and remember whether it worked:
//   dev = this->0x12; if (!dev) return 0 (EAX = the loaded null);  r = dev->vtbl[7](dev) /* COM Acquire */ ;  this->0x11 = (r == 0) ? 1 : 0;  return r;
//
//   uint32_t __thiscall FUN_00412cc0(void* this);            // plain RET, no stack argument
//
// EAX: 0 for no device, else the full Acquire HRESULT (nothing writes EAX after the call).
// Verified in the function lab (tests/lab/FUN_00412cc0.cpp). Not hooked into the game.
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

uint32_t __fastcall FUN_00412cc0(void* self, void* /*edx*/) {
    void* const dev = h2::rdp(self, 0x12);
    if (dev == nullptr) return 0u;
    const uint32_t r = ComCall(dev, 0x1C);
    h2::wr<uint8_t>(self, 0x11, r == 0u ? 1 : 0);
    return r;
}

} // namespace h2::impl
