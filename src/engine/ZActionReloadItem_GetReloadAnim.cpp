// ZActionReloadItem_GetReloadAnim -- 0x00485950 -- pick the reload animation for a weapon template: ask the template (slot 196 = +0x310) for its weapon type and map it to one of the
// animation pointers stored in this+0x10 .. +0x20. A vtable method of ZActionReloadItem (data xref 0x0064B44C; PS2 `GetReloadAnim(ZItemTemplateWeapon*)`).
//
//   uint32_t __thiscall ZActionReloadItem_GetReloadAnim(void* this, void* weaponTemplate);    // RET 4; EAX = one of the fields below (all of EAX)
//
//   t = weaponTemplate.vf196();                    // `call [vtable+0x310]`, ECX = the template, NO stack argument; EAX at the call = the template's vtable pointer
//   switch (t) { case 3, 4: a = [this+0x14]; case 5: a = [this+0x18]; case 6: a = [this+0x1C]; case 7: a = [this+0x20];
//                default (0, 1, 2 and every t > 7): return [this+0x10] }                       // jump table 0x00485988 (8 entries, unsigned `cmp eax,7 ; ja`)
//   return a ? a : [this+0x10];                    // `test eax,eax ; jnz` falls back to [this+0x10]; the fields are read AFTER the call
//
// Callee-EAX rule: the slot is called through a naked preload thunk that enters with EAX = the template's vtable pointer like the original. The slot targets read (ZItemTemplateWeapon
// 0x00475750 and ZItemTemplateAmmo 0x004787D0: `mov eax,[ecx+0xB8 / +0x8C] ; ret`, plain RET, no argument) write all of EAX, but the receiver is a pointer argument whose class is not
// fixed, and a result that is neither 0..7 selects the default path whatever it is (so a callee that left the vtable pointer in EAX gives [this+0x10]). The final EAX is always a field
// loaded in full (no partial write on any path).
// Verified in the function lab (tests/lab/ZActionReloadItem_GetReloadAnim.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+8](template) ; mov eax,[ecx] ; call [eax+0x310]     (EAX = the vtable pointer at the call; no stack argument)
__declspec(naked) uint32_t __stdcall ZActionReloadItem_GetReloadAnim_Call196(void* /*tmpl*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x310]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZActionReloadItem_GetReloadAnim(void* self, void* /*edx*/, void* weaponTemplate) {
    const uint32_t t = ZActionReloadItem_GetReloadAnim_Call196(weaponTemplate);
    uint32_t a;
    switch (t) {
        case 3:
        case 4: a = h2::rd<uint32_t>(self, 0x14); break;
        case 5: a = h2::rd<uint32_t>(self, 0x18); break;
        case 6: a = h2::rd<uint32_t>(self, 0x1C); break;
        case 7: a = h2::rd<uint32_t>(self, 0x20); break;
        default: return h2::rd<uint32_t>(self, 0x10);
    }
    if (a == 0u) a = h2::rd<uint32_t>(self, 0x10);
    return a;
}

} // namespace h2::impl
