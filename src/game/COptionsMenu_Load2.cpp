// COptionsMenu_Load2 -- 0x0054F220 -- COptionsMenu::Load2() (source file optionsmenu.cpp): ask the object itself for its input stream (virtual call) and read the options from it.
//
//   uint32_t __thiscall COptionsMenu_Load2(void* this);   // plain RET, no stack argument, reads ECX; EAX = the result of 0x0054F1E0 (all of EAX, see below)
//
//   r = this->vf9();                          // `mov eax,[esi] ; call [eax+0x24]`: __thiscall, no stack argument; vtable offset 0x24 = slot 9 of the vtable the COptionsMenu constructor
//                                             // stores (0x0065C248, ctor 0x00551FB0: slot 9 = 0x0065C26C = 0x00422720, `lea eax,[ecx+0x34] ; ret`: returns this+0x34, writes all of EAX)
//   return 0x0054F1E0(this, r);               // COptionsMenu::ReadInput: __thiscall, ONE stack argument (RET 4); its result stays in EAX
//
// Callee-EAX: the virtual call is made through a naked preload thunk that enters the callee with EAX = the vtable pointer (`mov eax,[esi]`), like the original: a subclass could override
// slot 9 with a body that leaves EAX alone. The direct callee 0x0054F1E0 ends in 0x005C1430's result, which is written in full on every path (see COptionsMenu_ReadInput).
// Referenced only from a vtable slot (data 0x0065C264 = slot 7 of that vtable): no direct caller, the convention comes from the asm (`push esi ; mov esi,ecx`, plain `ret`).
// Verified in the function lab (tests/lab/COptionsMenu_Load2.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx   -- a __thiscall virtual method with NO stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall COptionsMenu_Load2_CallEax0(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
uintptr_t COptionsMenu_Load2_slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
uint32_t COptionsMenu_Load2_bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall COptionsMenu_Load2(void* self, void* /*edx*/) {
    const uint32_t vt = h2::rd<uint32_t>(self, 0);                     // mov eax,[esi]: EAX at the call = the vtable pointer
    const uint32_t r = COptionsMenu_Load2_CallEax0(COptionsMenu_Load2_slotFn(self, 9), COptionsMenu_Load2_bits(self), vt);
    return h2::callThis<uint32_t>(0x0054F1E0, self, r);
}

} // namespace h2::impl
