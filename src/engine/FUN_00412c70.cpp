// FUN_00412c70 -- 0x00412C70 (vtable slot 2 of the classes at 0x0063BC98 / 0x0063BD00) -- Unacquire then Release the device at this+0x12:
//   dev = this->0x12; if (dev) dev->vtbl[8](dev) /* Unacquire */ ;
//   dev = this->0x12;  /* RE-READ after the call */ if (dev) { dev->vtbl[2](dev) /* Release */ ; this->0x12 = 0; }   return 1 (AL = 1);
//
//   uint32_t __thiscall FUN_00412c70(void* this);            // plain RET, no stack argument
//
// EAX: (Release result, or 0 when the re-read device is null) & 0xFFFFFF00 | 1. All slot calls are COM style (object as the stack argument, __stdcall).
// Verified in the function lab (tests/lab/FUN_00412c70.cpp). Not hooked into the game.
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

uint32_t __fastcall FUN_00412c70(void* self, void* /*edx*/) {
    void* const dev1 = h2::rdp(self, 0x12);
    if (dev1 != nullptr) ComCall(dev1, 0x20);
    uint32_t eax = 0;
    void* const dev2 = h2::rdp(self, 0x12);
    if (dev2 != nullptr) {
        eax = ComCall(dev2, 0x08);
        h2::wr<uint32_t>(self, 0x12, 0);
    }
    return (eax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
