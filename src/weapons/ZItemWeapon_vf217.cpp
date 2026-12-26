// ZItemWeapon vtable slot 217 -- 0x004771B0 -- clamp the loaded-round counter, then reload / refresh: either start the reload (vf062 + vf085) or tell the weapon's template to refresh the ammo count (vf182).
//
//   uint32_t __thiscall ZItemWeapon_vf217(ZItemWeapon* this);        // plain RET; EAX = 0 (vf192 returned 0), or the EAX of the vf085 tail call, or the EAX of vf182 (see below)
//
//   if (this->vf192() == 0) return 0;                        // slot 192 (+0x300): 0x00476EF0 = GeomRefToPtr(engine, this->0x92), RET 0: "has an ammo object"; EAX = 0
//   switch (this->0xA7) {                                    // jump table at 0x00477264 (unsigned compare `cmp eax,3; ja`): the "reload mode"
//       case 0: case 1: this->0x9E = 1; break;               //   -> 0x004771D6
//       case 2:         this->0x9E = this->0x96; break;      //   -> 0x004771EE   (magazine size)
//       case 3:         this->0x9E = 3; break;               //   -> 0x004771E2
//       default: break;                                       //   > 3: this->0x9E unchanged
//   }
//   n = min_signed(this->0x9E, this->0x96);  this->0x9E = n; // `cmp eax,ecx ; jl ; mov eax,ecx` (signed)
//   if (n != 0 && this->0xEE /*byte*/ != 0) {                // reloading flag
//       this->vf062(0x10, 0);                                 // slot 62 (+0xF8), RET 8: args (0x10, 0)  [first pushed: 0, last: 0x10]; result dead
//       return this->vf085();                                 // TAIL JUMP `jmp [eax+0x154]` (slot 85 = ZItemWeapon_vf085, RET 0): ECX = this, EAX = this' vtable pointer (re-read AFTER the vf062 call)
//   }
//   A = this->vf203();                                       // slot 203 (+0x32C), RET 0: the template object (reached from both the n == 0 branch and the 0xEE == 0 branch)
//   r = A->vf216();                                          // slot 216 (+0x360) on A, RET 0: EAX at the call = A
//   return this->vf182(r);                                   // slot 182 (+0x2D8), RET 4: `push eax` = r (the full EAX as vf216 left it); EAX at the call = r; the result is our EAX
//
// CALLEE-EAX: three results reach the ret: the slot-85 tail call (EAX preloaded = vtable pointer; target 0x00477BF0 is itself leaky: `mov al,[esi+0xF4]` ... returns the caller's EAX with AL replaced on its
// early exits), the slot-182 call (EAX preloaded = r; 0x00476DA0 writes EAX on every path) and the slot-216 result r (loaded pointer A: any class; used as the argument and as the EAX of the next call). All
// three go through naked thunks (CallEax0 / CallEax1); the lab mocks for them are naked pass-throughs. The tail jump is emulated as `call` + `ret`: slot 85's target pops nothing (RET 0), as does the
// original's own return. Slots 192/203/62 are called through `this` (own class family): their targets write EAX in full (0x00476EF0, 0x00475C10) and the results are only tested / used as pointers.
// Assumptions the lab cannot check: slot 216 of the template is RET 0 (0x00474ED0) and slot 182 RET 4 (0x00476DA0), slot 85 RET 0 (0x00477BF0); the lab mocks them with those arities.
// Verified in the function lab (tests/lab/ZItemWeapon_vf217.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CallEax0(uintptr_t fn, void* ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// __thiscall callee with ONE stack argument: ECX = ecxv, EAX = eaxIn at the call.
__declspec(naked) uint32_t __stdcall CallEax1(uintptr_t fn, void* ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t vtableOf(const void* obj) { return rd<uint32_t>(obj, 0); }
inline uintptr_t slotFn(const void* obj, unsigned slot) { return rd<uint32_t>(rdp(obj, 0), slot * 4u); }
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZItemWeapon_vf217(void* self, void* /*edx*/) {
    if (h2::vcall<uint32_t>(self, 192) == 0u) return 0u;
    switch (rd<uint32_t>(self, 0xA7)) {
        case 0: case 1: wr<uint32_t>(self, 0x9E, 1u); break;
        case 2:         wr<uint32_t>(self, 0x9E, rd<uint32_t>(self, 0x96)); break;
        case 3:         wr<uint32_t>(self, 0x9E, 3u); break;
        default: break;
    }
    int32_t n = static_cast<int32_t>(rd<uint32_t>(self, 0x9E));
    const int32_t cap = static_cast<int32_t>(rd<uint32_t>(self, 0x96));
    if (!(n < cap)) n = cap;
    wr<uint32_t>(self, 0x9E, static_cast<uint32_t>(n));
    if (n != 0 && rd<uint8_t>(self, 0xEE) != 0) {
        h2::vcall<uint32_t>(self, 62, 0x10u, 0u);
        return CallEax0(slotFn(self, 85), self, vtableOf(self));
    }
    void* const tpl = h2::vcall<void*>(self, 203);
    const uint32_t r = CallEax0(slotFn(tpl, 216), tpl, u32(tpl));
    return CallEax1(slotFn(self, 182), self, r, r);
}

} // namespace h2::impl
