// FUN_004128b0 -- 0x004128B0 (vtable slot 4 of the classes at 0x0063BC98 / 0x0063BCCC) -- release the hold on the device at this+0x12:
//   if (this->0x12) dev->vtbl[8](dev) /* COM Unacquire, __stdcall */ ;  this->0x11 = 0;  return 1 (AL = 1);
//
//   uint32_t __thiscall FUN_004128b0(void* this);            // plain RET, no stack argument
//
// EAX: (EAX before the AL write) & 0xFFFFFF00 | 1, where EAX before = the Unacquire HRESULT, or 0 when there is no device (the loaded null).
// Verified in the function lab (tests/lab/FUN_004128b0.cpp). Not hooked into the game.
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

uint32_t __fastcall FUN_004128b0(void* self, void* /*edx*/) {
    uint32_t eax = 0;
    void* const dev = h2::rdp(self, 0x12);
    if (dev != nullptr) eax = ComCall(dev, 0x20);
    h2::wr<uint8_t>(self, 0x11, 0);
    return (eax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
