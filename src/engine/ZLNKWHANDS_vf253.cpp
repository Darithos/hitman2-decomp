// ZLNKWHANDS vtable slot 253 -- 0x00480960 -- run the ZIKLNKOBJ_vf253 base routine, then this.vf288(), then 0x0046FB30 on the sub-objects at +0x310 and +0x378.
//
//   uint32_t __thiscall ZLNKWHANDS_vf253(ZLNKWHANDS* this);                 // plain RET; EAX = the result of the LAST 0x0046FB30 call, see below (callers may read it)
//
// 1. callThis(0x00471820, this)                       ZIKLNKOBJ_vf253 (`push esi ; ... ; jmp 0x00471030`, __thiscall, no stack args, plain RET); result dead (`mov eax,[esi]` follows)
// 2. r288 = this.vf288()                              `mov eax,[esi] ; mov ecx,esi ; call [eax+0x480]`: slot 288 = 0x00481CA0 for ZLNKWHANDS / ZPlayer / ZActor; no stack args, plain RET
// 3. r1 = callThis(0x0046FB30, this + 0x310, this)    __thiscall, RET 4
// 4. r2 = callThis(0x0046FB30, this + 0x378, this)
// 5. return r2
//
// EAX AT THE RET (callee-EAX rule): nothing between the calls writes EAX, so each call gets the previous call's EAX on entry, and the first one gets EAX = [this] (the vtable pointer) at the
// vf288 call. None of the callees writes all of EAX on every path:
//   * 0x00481CA0 (vf288): the early exit (`call 0x0046FE10 ; test al,al ; jnz ... ; ret`, AL = [this+0x293] == 0) returns EAX at entry with AL = 0; its other exit is `mov al,1` after
//                         a 0x0046FE40 call: EAX = (that result & 0xFFFFFF00) | 1.
//   * 0x0046FB30: `call 0x0046FE10` (`mov al,[ecx] ; ret`: only AL) ; `test al,al ; jz ret` -> EAX = (entry EAX & 0xFFFFFF00) | 0; otherwise the result of 0x0046FE40 (RET 4).
// So the three calls go through naked thunks that preload ECX, EAX and the stack argument like the original (ZLNKWHANDS_vf253_CallEax0 / _CallEax1), and the chain r288 -> r1 -> r2 is threaded
// through EAX exactly as the original does. (0x0046FE40's own result does not depend on its entry EAX: it starts with a call that writes EAX.)
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf253.cpp), full EAX compared; 0x0046FB30 runs for real there (only its inner call to 0x0046FE40 is mocked, as a naked EAX-dependent mock).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall callee, no stack arguments, that may return without writing all of EAX.
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf253_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   -- __thiscall callee with ONE stack argument (RET 4).
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf253_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn      (the push moved ESP by 4)
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf253(void* self, void* /*edx*/) {
    uint8_t* const o = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00471820, self);
    const uint32_t vtbl = rd<uint32_t>(self, 0);                                  // EAX at the vf288 call
    const uint32_t m288 = rd<uint32_t>(rdp(self, 0), 288u * 4u);
    const uint32_t r288 = ZLNKWHANDS_vf253_CallEax0(m288, u32(self), vtbl);
    const uint32_t r1 = ZLNKWHANDS_vf253_CallEax1(h2::resolveCall(0x0046FB30), u32(o + 0x310), r288, u32(self));
    return ZLNKWHANDS_vf253_CallEax1(h2::resolveCall(0x0046FB30), u32(o + 0x378), r1, u32(self));
}

} // namespace h2::impl
