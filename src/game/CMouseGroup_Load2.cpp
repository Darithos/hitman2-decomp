// CMouseGroup_Load2 -- 0x004BE370 -- CMouseGroup::Load2() (winsys.cpp; slot 7 of the vtable 0x0064FF40 that the constructor 0x004BE66F stores into [this]: (0x0064FF5C-0x0064FF40)/4):
// ask the object for its DBREAD through virtual slot 9 and hand it to CMouseGroup::Setup (0x004BE390).
//
//   uint32_t __thiscall CMouseGroup_Load2(void* this);          // plain RET, no stack argument; EAX = the result of Setup (the last call), see below
//
//   r = this.vf9();                    // call [vt+0x24], no stack argument (vtable 0x0064FF40 slot 9 = 0x00422720 `lea eax,[ecx+0x34] ; ret`), ECX = this, EAX = the vtable pointer at the call
//   return 0x004BE390(this, r);        // __thiscall, one stack argument (RET 4); EAX = r at the call (`push eax`)
//
// Callee-EAX: both calls go through naked preload thunks. The slot-9 target of CMouseGroup writes EAX in full, but a subclass can override it, so EAX = the vtable pointer is preloaded like the
// original; 0x004BE390 ends with the result of a virtual call (any class) and may leave EAX untouched, so EAX = r is preloaded at its call too. The lab mocks both as naked pass-throughs.
// Verified in the function lab (tests/lab/CMouseGroup_Load2.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0x24]   (EAX = the vtable pointer at the call; the slot takes no stack argument)
__declspec(naked) uint32_t __stdcall CMouseGroup_Load2_Call9(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x24]
        ret  4
    }
}
// mov ecx, ecxv ; mov eax, v ; push eax ; call fn   -- an original __thiscall callee with ONE stack argument (RET 4) entered with EAX = the argument.
__declspec(naked) uint32_t __stdcall CMouseGroup_Load2_Call4(uintptr_t fn, uint32_t ecxv, uint32_t v) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push eax
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall CMouseGroup_Load2(void* self, void* /*edx*/) {
    const uint32_t r = CMouseGroup_Load2_Call9(self);
    return CMouseGroup_Load2_Call4(h2::resolveCall(0x004BE390), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), r);
}

} // namespace h2::impl
