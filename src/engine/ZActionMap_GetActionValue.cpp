// ZActionMap::GetActionValue(name) -- 0x0040A440 (ZActionMap vtable 0x0063B804, slot 9 at 0x0063B828) -- look the action base up by name (slot 5), then ask slot 8 for its value.
//
//   uint32_t __thiscall ZActionMap_GetActionValue(ZActionMap* this, const char* name);        // RET 4; EAX = the slot-8 target's EAX (see below)
//
// base = this->vf5(name);                      // 0x0040A2D0 (GetActionBase, RET 4); EAX at the call = the vtable pointer (`mov eax,[esi]`)
// return this->vf8(base);                      // 0x0040A460 (GetActionValue_0040A460, RET 4); EAX at the call = base (nothing writes EAX in between)
//
// EAX at the RET is the slot-8 call's result. The real slot-8 target 0x0040A460 writes only AL (or returns after `xor al,al`) on several paths, so bits 8..31 of the
// result are the EAX it was CALLED with, i.e. `base`: both calls go through the naked thunk CallThisEax1, which loads ECX, EAX and the stack argument like the original.
// Decided from the asm, not from the assignment: __thiscall, one stack argument, `RET 4`; the only caller is the vtable (0x0063B828), ECX = this.
// Limit: 0x0040A460 calls 0x00409B10 whose `and eax,ebx` mixes the CALLER'S EBX into bits 8..31 on a recursive chain; a C++ body cannot hand the caller's EBX on.
// Verified in the function lab (tests/lab/ZActionMap_GetActionValue.cpp), full EAX compared; both slot mocks are naked EAX pass-throughs. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push a1 ; call fn   -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZActionMap_GetActionValue_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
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

uint32_t __fastcall ZActionMap_GetActionValue(void* self, void* /*edx*/, const void* name) {
    const uint32_t vt = rd<uint32_t>(self, 0);
    uint32_t base = ZActionMap_GetActionValue_CallThisEax1(rd<uint32_t>(rdp(self, 0), 5u * 4u), u32(self), vt, u32(name));        // call [vt+0x14]
    return ZActionMap_GetActionValue_CallThisEax1(rd<uint32_t>(rdp(self, 0), 8u * 4u), u32(self), base, base);                  // vtable re-read; call [vt+0x20]
}

} // namespace h2::impl
