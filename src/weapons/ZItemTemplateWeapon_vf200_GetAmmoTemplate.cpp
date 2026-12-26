// ZItemTemplateWeapon vtable slot 200 -- 0x00475650 -- GetAmmoTemplate(index): resolve entry `index` of the ammo-template reference table, then turn the reference into an object pointer.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf200_GetAmmoTemplate(ZItemTemplateWeapon* this, uint32_t index);   // RET 4 (the RET 4 of the tail target); EAX = the target's EAX
//
//   ref = (this->AmmoTemplates /* +0xBC, a ZGEOMREFTAB-style list built by 0x005ADE50 */)->vf012(index);       // slot 12 (+0x30), RET 4, result = a 32-bit reference value
//   engine = g_pSysInterface (0x006A8C64) -> +0x98                                                              // re-read of the global AFTER the call
//   return 0x00424330(engine, ref);     // TAIL JUMP (`jmp 0x00424330`): GeomRefToPtr(this = engine, ref), __thiscall, RET 4, EAX = the object pointer (or 0)
//
// The table is stored in the first stack-argument slot of the ORIGINAL (`mov [esp+4],eax`): the tail target receives the vcall RESULT as its argument; the caller's `index` is not passed on.
// Because the jump is a tail call, the original's RET n is the target's RET 4: the declared signature pops one argument.
//
// EAX / callee-EAX: 0x00424330 -> 0x00428470 writes EAX on both of its paths (`mov eax,[esp+4]` first); slot 12 targets in every known vtable are 0x0043B960 (tail to 0x005BB310, which
// starts with `mov eax,[esi+0x3c]`) and 0x005AE180 (ZWINOBJSPRITEHOLDER family; `mov eax,..` first): none can hand back its entry EAX, so the vcall result is a full register and a plain
// C++ call returns the same EAX as the original (checked with tools/audit_callee_eax.py machinery: leaky=False for both slot-12 targets and 0x00424330).
// Assumptions the lab cannot check: the object at this+0xBC has one of the known vtables (its slot 12 pops exactly one argument; the lab mock does); 0x00424330 is mocked in the lab (its real
// body is GeomRefToPtr).
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf200_GetAmmoTemplate.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplateWeapon_vf200_GetAmmoTemplate(void* self, void* /*edx*/, uint32_t index) {
    void* const table = rdp(self, 0xBC);
    const uint32_t ref = h2::vcall<uint32_t>(table, 12, index);
    void* const engine = rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x00424330, engine, ref);
}

} // namespace h2::impl
