// FUN_00412530 -- 0x00412530 (vtable slot 3 of the classes at 0x0063BC98 / 0x0063BCCC) -- acquire the device at this+0x12, retrying while it reports a sharing/access error:
//   dev = this->0x12; if (!dev) return 0;
//   do { r = dev->vtbl[7](dev) /* COM Acquire, __stdcall */ ; } while (r == 0x8007001E || r == 0x8007000C);     // dev is RE-READ from this+0x12 on every iteration
//   this->0x11 = 1; return (r & 0xFFFFFF00) | 1;
//
//   uint32_t __thiscall FUN_00412530(void* this);            // plain RET, no stack argument
//
// EAX: null device -> 0 (the loaded null stays in EAX, `xor al,al` leaves 0); else the last HRESULT with AL forced to 1. The slot call is COM style: `mov ecx,[eax] ; push eax ;
// call [ecx+0x1C]` (the object is the stack argument, the vtable pointer in ECX is ignored by the real method).
// Verified in the function lab (tests/lab/FUN_00412530.cpp). Not hooked into the game.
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

uint32_t __fastcall FUN_00412530(void* self, void* /*edx*/) {
    if (h2::rd<uint32_t>(self, 0x12) == 0) return 0u;
    uint32_t r;
    do {
        r = ComCall(h2::rdp(self, 0x12), 0x1C);
    } while (r == 0x8007001Eu || r == 0x8007000Cu);
    h2::wr<uint8_t>(self, 0x11, 1);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
