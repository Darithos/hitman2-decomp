// FUN_004280d0 -- 0x004280D0 -- geombuffer.cpp: release element `a` (0x00428320), then either clear its 0x08000000 state through 0x005BBFA0 or, when the flag is not set, let the global
// render/debug object [0x006A8C58] colour it through virtual slot 18.
//
//   uint32_t __thiscall FUN_004280d0(void* this, void* a);   // RET 4; EAX = the callee / virtual call result in full
//
//   0x00428320(this, a);                                                      // __thiscall, RET 4; result unused
//   if ([a+0x3C] & 0x08000000) return 0x005BBFA0(a, 0x04000000, 0);           // __thiscall (ECX = a), RET 8 (pushed 0 then 0x04000000); writes EAX on every path (0x005BBFFB)
//   0x00428670([this+0x14], a, 0x70);                                         // __thiscall, ECX = [this+0x14], two stack arguments (it tail-jumps to 0x00428650 -> 0x005B06D0); result unused
//   g = [0x006A8C58];  return g->vf18(a, 0x70, 0x007F007F);                   // call [[g]+0x48]: THREE stack arguments (pushed 0x7F007F, 0x70, a); result = EAX
//
// Virtual call: slot 18 (= 0x48/4) of the object in the global 0x006A8C58 (receiver class not visible: receiver unknown slot 18; the original pushes 3 arguments and fixes nothing up, so its
// real receivers pop 3). Its result is the function's EAX, so it goes through a naked preload thunk with EAX = the vtable pointer, as the original (`mov eax,[ecx]` before the pushes).
// Global: 0x006A8C58 (read, object pointer). Verified in the function lab (tests/lab/FUN_004280d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov eax,[ecx] ; push c ; push b ; push a ; call [eax+0x48] ; ret 16    (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F80D0_V18(void* /*obj*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [eax + 48h]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_004280d0(void* self, void* /*edx*/, void* a) {
    h2::callThis<uint32_t>(0x00428320, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a)));
    if (h2::rd<uint32_t>(a, 0x3C) & 0x08000000u) return h2::callThis<uint32_t>(0x005BBFA0, a, 0x04000000u, 0u);
    h2::callThis<uint32_t>(0x00428670, h2::rdp(self, 0x14), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a)), 0x70u);
    return F80D0_V18(h2::gp(0x006A8C58), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a)), 0x70u, 0x007F007Fu);
}

} // namespace h2::impl
