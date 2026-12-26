// ZInputActions::RemoveActionMap(name) -- 0x00408280 (ZInputActions vtable 0x0063B758, slot 5 at 0x0063B76C) -- remove the action map called `name` (found by the slot-22 lookup).
//
//   uint32_t __thiscall ZInputActions_RemoveActionMap_00408280(ZInputActions* this, const char* name);   // RET 4; EAX = 0 or the slot-4 target's EAX (see below)
//
// map = this->vf22(name);                     // slot 0x58 = 0x00408F70 (GetActionMap by name, RET 4), EAX at the call = the vtable pointer (`mov eax,[esi]`)
// if (map != 0) this->vf4(map);               // slot 0x10 = 0x00408230 (RemoveActionMap(map), RET 4), EAX at the call = map
// return EAX;
//
// EAX at the RET: 0 when the lookup fails; otherwise the slot-4 result. The real target 0x00408230 returns the EAX it was CALLED with (= map) when the map's reference count does not
// drop to zero: both calls go through the naked thunk CallThisEax1 (ECX, EAX, the stack argument).
// Decided from the asm: __thiscall, one stack argument, RET 4 (the vtable 0x0063B76C is the only reference; the same body as 0x00408260 with slot 22 instead of 21).
// Verified in the function lab (tests/lab/ZInputActions_RemoveActionMap_00408280.cpp), full EAX compared; the slot mocks are naked pass-throughs. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push a1 ; call fn   -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZInputActions_RemoveActionMap_00408280_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZInputActions_RemoveActionMap_00408280(void* self, void* /*edx*/, const void* name) {
    const uint32_t vt = rd<uint32_t>(self, 0);
    const uint32_t map = ZInputActions_RemoveActionMap_00408280_CallThisEax1(rd<uint32_t>(rdp(self, 0), 22u * 4u), u32(self), vt, u32(name));   // call [vt+0x58]
    if (map == 0) return 0u;
    return ZInputActions_RemoveActionMap_00408280_CallThisEax1(rd<uint32_t>(rdp(self, 0), 4u * 4u), u32(self), map, map);                       // vtable re-read; call [vt+0x10]
}

} // namespace h2::impl
