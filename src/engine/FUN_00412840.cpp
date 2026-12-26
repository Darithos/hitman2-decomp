// FUN_00412840 -- 0x00412840 (vtable slot 2 of the class at 0x0063BCCC) -- shut the device down: this.vf4() (no arguments, slot 4 = 0x004128B0 here), then Release the
// COM object at this+0x12 and clear the field.
//   this->vf4();  dev = this->0x12; if (dev) { dev->vtbl[2](dev) /* COM Release, __stdcall */ ; this->0x12 = 0; }  return 1 (AL = 1);
//
//   uint32_t __thiscall FUN_00412840(void* this);            // plain RET, no stack argument
//
// EAX: (Release result, or 0 when there is no device) & 0xFFFFFF00 | 1. Slot 4 of this class is 0x004128B0 (thiscall, plain RET); its result is overwritten (`mov eax,[esi+0x12]`).
// Verified in the function lab (tests/lab/FUN_00412840.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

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

uint32_t __fastcall FUN_00412840(void* self, void* /*edx*/) {
    h2::vcall<void>(self, 4);
    uint32_t eax = 0;
    void* const dev = h2::rdp(self, 0x12);
    if (dev != nullptr) {
        eax = ComCall(dev, 0x08);
        h2::wr<uint32_t>(self, 0x12, 0);
    }
    return (eax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
