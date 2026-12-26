// ZInputActions::GetActionMapStatus(name) -- 0x00407C80 (ZInputActions vtable 0x0063B758, slot 28 at 0x0063B7C8) -- is the action map called `name` active (0 when there is no such map).
//
//   uint32_t __thiscall ZInputActions_GetActionMapStatus(ZInputActions* this, const char* name);   // RET 4; EAX = the 0x00409B10 result, or 0
//
// map = this->vf22(name);                      // slot 0x58 = 0x00408F70 (RET 4), EAX at the call = the vtable pointer
// if (map == 0) return 0;                      // `xor al,al` with EAX = 0
// return ZInputActionBase_IsActive(&map->base /* map + 4 */);   // 0x00409B10: thiscall, RET 0, ECX = map+4, EAX at the call = map; result returned as it is
//
// EAX at the RET: the IsActive result in full. That callee writes only AL (`xor al,al` / `mov al,bl`) or `and eax,ebx` on its paths, so bits 8..31 are what EAX held at the call (= map),
// possibly mixed with the caller's EBX: the call goes through the naked thunk CallThisEax0 (ECX = map+4, EAX = map).
// Decided from the asm: __thiscall, one stack argument, RET 4 (callers: the vtable 0x0063B7C8 only).
// Limit: IsActive's `and eax,ebx` ORs the CALLER'S EBX into bits 8..31 on its recursive path; a C++ body cannot hand the caller's EBX on (the lab mocks the callee).
// Verified in the function lab (tests/lab/ZInputActions_GetActionMapStatus.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push a1 ; call fn   -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZInputActions_GetActionMapStatus_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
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
__declspec(naked) uint32_t __stdcall ZInputActions_GetActionMapStatus_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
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

uint32_t __fastcall ZInputActions_GetActionMapStatus(void* self, void* /*edx*/, const void* name) {
    const uint32_t vt = rd<uint32_t>(self, 0);
    const uint32_t map = ZInputActions_GetActionMapStatus_CallThisEax1(rd<uint32_t>(rdp(self, 0), 22u * 4u), u32(self), vt, u32(name));   // call [vt+0x58]
    if (map == 0) return 0u;
    return ZInputActions_GetActionMapStatus_CallThisEax0(h2::resolveCall(0x00409B10), map + 4u, map);                                       // lea ecx,[eax+4]; call 0x00409B10
}

} // namespace h2::impl
