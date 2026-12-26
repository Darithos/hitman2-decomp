
// FUN_004c5c40 -- 0x004C5C40 -- cameracontrol.cpp: asks a geometry object for a float value. geom = 0x00424330(g_pSysInterface->0x98, a1) (GeomRefToPtr, __thiscall, one stack argument,
// RET 4); when the result is null the function returns the constant float at 0x006526CC (`fld dword [0x006526cc]`), otherwise it calls geom->vf70(word [this+0x82], &local, 0)
// (call [vtable+0x118], three stack arguments, the callee pops 12; the local float is zeroed first) and returns the local float.
//
//   float __thiscall FUN_004c5c40(void* this, uint32_t a1);    // RET 4; the result is left in ST0 (x87 loads: FLD of the constant or of the local), EAX is not a result
//
// Both returns are FLD loads (a float return of this compiler: `fld dword ptr [..]`), so ST0 holds exactly what the original's FLD produces (signalling NaNs quieted alike).
// The local is the original's own argument slot [esp+0xC]/[esp+4] reused as a 4-byte buffer (zeroed before the call); here a 16-byte local (R2: the callee may write more than the float).
// Slot 70 of the geometry object's vtable (receiver = the result of GeomRefToPtr, a ZGEOM-family object; the wide pop set of slot 70 over every vtable is {0,1,2,3,6}, this call needs 3: the
// three pushes are all popped by this one call, no leftover push; the receiver class is not named by this function, see the reply line).
// Global: g_pSysInterface 0x006A8C64 is read once as a pointer (unchecked), +0x98 holds the helper object.
// Verified in the function lab (tests/lab/FUN_004c5c40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

float __fastcall FUN_004c5c40(void* self, void* /*edx*/, uint32_t a1) {
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const geom = h2::callThis<void*>(0x00424330, helper, a1);
    if (geom == nullptr) return h2::g<float>(0x006526CC);
    volatile uint32_t local[4] = {0, 0, 0, 0};
    const uint32_t w = h2::rd<uint16_t>(self, 0x82);
    h2::vcall<uint32_t>(geom, 70, w, const_cast<uint32_t*>(&local[0]), 0u);
    return *reinterpret_cast<volatile float*>(&local[0]);
}

} // namespace h2::impl
