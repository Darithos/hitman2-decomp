// FUN_00565680 -- 0x00565680 -- boid_if.cpp: asks the wrapped ZBoid (this+0x14) for two sub-objects and forwards one stack argument to slot 6 of one of them.
//   boid = [this+0x14] (re-read before every call, as the original does)
//   if (boid.vf167() == 0) return 0;                       // vtable 0x00654CA8 (ZBoid, stored by its constructor) slot 167 = +0x29C = 0x0047C610 (`mov eax,[ecx+0x5C]`, plain RET)
//   if (boid.vf168() != 0) {                               // slot 168 = +0x2A0 = 0x0047C620 (`mov eax,[ecx+0x60]`, plain RET)
//       o = boid.vf168();   r = o.vf6(a);   if (r != 0) return r;      // slot 6 = +0x18 of the object the getter returned, ONE stack argument
//   }
//   o = boid.vf167();   return o.vf6(a);
//
//   uint32_t __thiscall FUN_00565680(void* this, uint32_t a);       // RET 4
//   EAX AT THE RET: 0 (`mov eax,edi`, edi = 0 from the leading `xor`), or the result of a slot-6 call in full. Slot 6 of an unknown class may return without writing EAX, which hands back the
//   EAX it was entered with: EAX = ECX = the object (`mov edx,[eax] ; push edi ; mov ecx,eax ; call [edx+0x18]`): callee-EAX rule, both slot-6 calls go through a naked preload thunk (CallV6) that
//   enters with EAX = ECX. The slots 167 / 168 results are used as pointers only (ZBoid is a leaf class: both getters write EAX fully).
// Receiver of slot 6: the object in ZBoid+0x5C / +0x60, class not identified (`receiver unknown slot 6`); the single pushed argument is popped by the call itself (the original is balanced only
// then: `pop edi ; pop esi ; ret 4` follows). No globals, no direct calls. Verified in tests/lab/FUN_00565680.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,obj ; mov edx,[ecx] ; push a ; call [edx+0x18]   -- slot 6, one stack argument (RET 4), entered with EAX = ECX like the original.
__declspec(naked) uint32_t __stdcall FUN_00565680_CallV6(uint32_t /*obj*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, ecx
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [edx + 18h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00565680(void* self, void* /*edx*/, uint32_t a) {
    if (h2::vcall<uint32_t>(h2::rdp(self, 0x14), 167) == 0) return 0;                       // call [eax+0x29C]
    if (h2::vcall<uint32_t>(h2::rdp(self, 0x14), 168) != 0) {                               // call [edx+0x2A0]
        const uint32_t o = h2::vcall<uint32_t>(h2::rdp(self, 0x14), 168);                   // call [eax+0x2A0]
        const uint32_t r = FUN_00565680_CallV6(o, a);                                       // call [edx+0x18]
        if (r != 0) return r;
    }
    const uint32_t o2 = h2::vcall<uint32_t>(h2::rdp(self, 0x14), 167);                      // call [eax+0x29C]
    return FUN_00565680_CallV6(o2, a);
}

} // namespace h2::impl
