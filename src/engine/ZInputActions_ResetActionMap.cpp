// ZInputActions::ResetActionMap(name) -- 0x00407CA0 (called directly, e.g. from 0x00530277 with ECX = [g_pSysInterface+0x1704]; not a vtable slot) -- reset the action map called `name`.
//
//   uint32_t __thiscall ZInputActions_ResetActionMap(ZInputActions* this, const char* name);   // RET 4; EAX = the map pointer / the 0x00409CE0 result (see below)
//
// map = this->vf22(name);                      // slot 0x58 = 0x00408F70 (RET 4), EAX at the call = the vtable pointer
// if (map != 0) map->Reset();                  // 0x00409CE0 (ZActionMap::Reset, thiscall, RET 0), ECX = map, EAX at the call = map
// return EAX;
//
// EAX at the RET: 0 when the lookup fails; otherwise the EAX of the Reset call. 0x00409CE0 returns without writing EAX when its [this+0x1D] list pointer is null (`jz 0x409D36`), so
// the original then returns `map`; the call goes through the naked thunk CallThisEax0 (ECX = EAX = map).
// Decided from the asm and the callers (0x00530277, 0x0053028C, 0x005412E7...: `mov ecx,[sys+0x1704]; push name; call 0x00407CA0`): __thiscall, one stack argument, RET 4.
// Verified in the function lab (tests/lab/ZInputActions_ResetActionMap.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push a1 ; call fn   -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZInputActions_ResetActionMap_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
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
__declspec(naked) uint32_t __stdcall ZInputActions_ResetActionMap_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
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

uint32_t __fastcall ZInputActions_ResetActionMap(void* self, void* /*edx*/, const void* name) {
    const uint32_t vt = rd<uint32_t>(self, 0);
    const uint32_t map = ZInputActions_ResetActionMap_CallThisEax1(rd<uint32_t>(rdp(self, 0), 22u * 4u), u32(self), vt, u32(name));   // call [vt+0x58]
    if (map == 0) return 0u;
    return ZInputActions_ResetActionMap_CallThisEax0(h2::resolveCall(0x00409CE0), map, map);                                           // mov ecx,eax; call 0x00409CE0
}

} // namespace h2::impl
