// CLevelControl63_HitmanHoldingOperationWeapon -- 0x00501930 -- CLevelControl63::HitmanHoldingOperationWeapon() (caller: CLevelControl63::FrameUpdate 0x00501842, `mov ecx,esi ; call`): true when the item the
// player (the object at this+0x293) currently holds is named "CloseCombatScalpel" (case-insensitive compare, "<NONAME>" when the name pointer is null).
//
//   uint32_t __thiscall CLevelControl63_HitmanHoldingOperationWeapon(void* this);   // plain RET, no stack argument; EAX = see below
//
//   player = this->ptr[0x293];
//   item = player->vf309();                      // `mov eax,[ecx] ; call [eax+0x4D4]`, no stack argument; entered with EAX = the player's vtable pointer
//   if (item == 0) return 0;                     // `xor al,al` with EAX already 0: all of EAX is 0
//   info = item->vf177();                        // `mov edx,[eax] ; mov ecx,eax ; call [edx+0x2C4]`, no stack argument; entered with EAX = ECX = item
//   name = *(const char**)(info+4);  if (!name) name = 0x00684A94 /*"<NONAME>"*/;
//   r = 0x00619070(name, 0x0068D6C4 /*"CloseCombatScalpel"*/);      // __cdecl (plain RET, `add esp,8`): the CRT case-insensitive compare, writes all of EAX (movsx / sbb eax,eax)
//   return ((0 - r) & 0xFFFFFF00) | (r == 0 ? 1 : 0);              // `neg eax ; sbb al,al ; inc al` : only AL is derived from the flag, bits 8..31 stay the NEGATED compare result
//
// EAX (R1): the full EAX has junk in bits 8..31 on the non-null path (the negated compare result), reproduced. Both virtual calls go through naked preload thunks (EAX as the original has it at
// the call) because the receivers are loaded pointers (any class) and their results are used as pointers; the item-info pointer's low byte matters too.
// Verified in the function lab (tests/lab/CLevelControl63_HitmanHoldingOperationWeapon.cpp): both slots are naked EAX pass-through mocks; 0x00619070 is a __cdecl mock. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0x4D4]   -- virtual slot 309 without stack argument, entered with EAX = the vtable pointer
__declspec(naked) uint32_t __stdcall CLC63_VCall309(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 4D4h]
        ret  4
    }
}
// mov ecx,obj ; mov eax,ecx ; mov edx,[eax] ; call [edx+0x2C4]   -- virtual slot 177 without stack argument, entered with EAX = ECX = obj
__declspec(naked) uint32_t __stdcall CLC63_VCall177(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [eax]
        call dword ptr [edx + 2C4h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall CLevelControl63_HitmanHoldingOperationWeapon(void* self, void* /*edx*/) {
    void* const player = h2::rdp(self, 0x293);
    void* const item = reinterpret_cast<void*>(CLC63_VCall309(player));
    if (item == nullptr) return 0u;
    void* const info = reinterpret_cast<void*>(CLC63_VCall177(item));
    void* name = h2::rdp(info, 4);
    if (name == nullptr) name = h2::gaddr(0x00684A94);
    const uint32_t r = h2::callCdecl<uint32_t>(0x00619070, name, h2::gaddr(0x0068D6C4));
    return ((0u - r) & 0xFFFFFF00u) | (r == 0u ? 1u : 0u);
}

} // namespace h2::impl
