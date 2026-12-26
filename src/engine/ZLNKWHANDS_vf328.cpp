// ZLNKWHANDS::vf328 -- 0x00481400 -- vf324(0, 0) then vf325(0, 0).
//
//   uint32_t __thiscall ZLNKWHANDS_vf328(ZLNKWHANDS* this);                                           // RET; EAX = the result of vf325 (full register), see below
//
// this.vf324(0, 0);  return this.vf325(0, 0);
//
// EAX AT THE RET (it was declared void until 2026-10-11): `CALL [EDX+0x514]` (vf325) is the last instruction before POP ESI / RET, so its result is the result of this function.
// The slots have several implementations (324: 0x00481180 / 0x0045F480; 325: 0x004812C0 / 0x0045F510 / 0x0051F560); each of them starts with a write to EAX (`MOV EAX,[ESI]`) or
// hands EAX on from another virtual call, so none of the ones I read returns the EAX it was entered with. To be exact anyway (a callee that returns after a byte write would hand
// back its entry EAX), the EAX each call is ENTERED with is reproduced as the original has it:
//   vf324: EAX = the vtable pointer (`MOV EAX,[ESI]` just before the call);   vf325: EAX = the result of vf324 (nothing between the two calls touches EAX; the vtable is re-read into EDX).
// A C++ call cannot choose EAX, so both calls go through a small naked thunk that loads ECX and EAX and pushes the two zero arguments (CallEax2).
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf328.cpp, full EAX compared, mocks that sometimes return only AL like such a callee). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push b ; push a ; call fn   -- __thiscall original with two stack arguments (a is the first), EAX preloaded (the callee pops both).
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf328_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a, uint32_t b) {
    __asm {
        mov  edx, [esp + 4]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf328(void* self, void* /*edx*/) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    uint32_t vtp = rd<uint32_t>(self, 0);                                                     // MOV EAX,[ESI]
    const uint32_t r324 = ZLNKWHANDS_vf328_CallEax2(reinterpret_cast<uintptr_t>(reinterpret_cast<void**>(static_cast<uintptr_t>(vtp))[324]), me, vtp, 0u, 0u);
    vtp = rd<uint32_t>(self, 0);                                                              // MOV EDX,[ESI]  (re-read after the call)
    return ZLNKWHANDS_vf328_CallEax2(reinterpret_cast<uintptr_t>(reinterpret_cast<void**>(static_cast<uintptr_t>(vtp))[325]), me, r324, 0u, 0u);
}

} // namespace h2::impl
