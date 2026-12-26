// ZActionChamberItem_GetChamberAnim -- 0x00485E50 -- picks the chamber animation id of the action by the weapon template's type.
//
//   uint32_t __thiscall GetChamberAnim(void* this, void* weaponTemplate);   // RET 4; EAX = this->field (full)
//   t = template->vtable[0x310/4 = 196](template)    (slot 196 of the template's own vtable; plain RET, no stack arg; the original enters it with EAX = the vtable pointer)
//   switch (t): 3,4 -> [this+0x14]; 5 -> [this+0x18]; 6 -> [this+0x1C]; 7 -> [this+0x20]; 11 -> [this+0x24]; default (0..2, 8..10, > 11) -> [this+0x10]
// The `jmp [eax*4+0x485E98]` jump table (12 entries) is written as a C++ switch. The virtual call is made through a naked preload thunk (callee-EAX rule: the switch value IS the
// callee's EAX, so a callee that leaves EAX untouched yields the vtable pointer, i.e. the default entry). Verified in tests/lab/ZActionChamberItem_GetChamberAnim.cpp.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](template) ; mov eax,[ecx] ; call [eax+0x310]
__declspec(naked) uint32_t __stdcall ZActionChamberItem_GetChamberAnim_Call196(void* /*tmpl*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x310]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZActionChamberItem_GetChamberAnim(void* self, void* /*edx*/, void* weaponTemplate) {
    const uint32_t t = ZActionChamberItem_GetChamberAnim_Call196(weaponTemplate);
    switch (t) {
        case 3:
        case 4: return h2::rd<uint32_t>(self, 0x14);
        case 5: return h2::rd<uint32_t>(self, 0x18);
        case 6: return h2::rd<uint32_t>(self, 0x1C);
        case 7: return h2::rd<uint32_t>(self, 0x20);
        case 11: return h2::rd<uint32_t>(self, 0x24);
        default: return h2::rd<uint32_t>(self, 0x10);
    }
}

} // namespace h2::impl
