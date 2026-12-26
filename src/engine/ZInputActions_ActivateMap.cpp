// ZInputActions::ActivateMap(name) -- 0x00407C40 (ZInputActions vtable 0x0063B758, slot 26 at 0x0063B7C0) -- find the action map called `name` and switch it on.
//
//   uint32_t __thiscall ZInputActions_ActivateMap(ZInputActions* this, const char* name);      // RET 4; EAX = the map pointer (see below)
//
// map = this->vf22(name);                // slot 0x58 = 0x00408F70 (GetActionMap by name, RET 4), EAX at the call = the vtable pointer (`mov eax,[ecx]`)
// if (map != 0) map->vf10();             // ZActionMap slot 0x28 = 0x00409CC0 (ActivateMap: `mov byte [ecx+0x14],1; ret`, plain RET, no stack argument), EAX at the call = map
// return EAX;
//
// EAX at the RET: 0 when the lookup fails (EAX = the lookup result = 0); otherwise the EAX of the slot-10 call. The real target 0x00409CC0 never writes EAX, so the original returns
// `map` (EAX at the call); a plain C++ vcall would return junk. Both calls go through the naked thunks (ECX, EAX and the stack argument loaded like the original).
// Decided from the asm: __thiscall, one stack argument, RET 4 (callers 0x00530277 etc. push the name).
// Verified in the function lab (tests/lab/ZInputActions_ActivateMap.cpp), full EAX compared; the slot-10 mock is a naked pass-through. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push a1 ; call fn   -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZInputActions_ActivateMap_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
// the same for a method WITHOUT stack arguments (RET 0)
__declspec(naked) uint32_t __stdcall ZInputActions_ActivateMap_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]             // fn
        mov  ecx, [esp + 8]             // ecxv
        mov  eax, [esp + 12]            // eaxIn
        call edx
        ret  12
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZInputActions_ActivateMap(void* self, void* /*edx*/, const void* name) {
    const uint32_t vt = rd<uint32_t>(self, 0);
    const uint32_t map = ZInputActions_ActivateMap_CallThisEax1(rd<uint32_t>(rdp(self, 0), 22u * 4u), u32(self), vt, u32(name));   // call [vt+0x58]
    if (map == 0) return 0u;
    const void* m = reinterpret_cast<const void*>(static_cast<uintptr_t>(map));
    return ZInputActions_ActivateMap_CallThisEax0(rd<uint32_t>(rdp(m, 0), 10u * 4u), map, map);                                     // call [map.vt+0x28], ECX = EAX = map
}

} // namespace h2::impl
