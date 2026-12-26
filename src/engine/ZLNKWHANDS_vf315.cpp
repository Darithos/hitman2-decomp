// ZLNKWHANDS::vf315 -- 0x004810E0 -- hand `a` (and 0) to vf171 of the object vf308 returns, if any.
//
//   uint32_t __thiscall ZLNKWHANDS_vf315(ZLNKWHANDS* this, uint32_t a);                                         // RET 4; EAX: 0 / the result of r.vf171, see below
//
// r = this.vf308();  if (!r) return 0;  return r.vf171(a, 0);
//
// EAX AT THE RET (it was declared void until 2026-10-11, and this function is hooked in the played set):
//   r == 0: EAX = r = 0 (the `TEST EAX,EAX / JZ` path returns the register as vf308 left it, which is exactly 0);
//   r != 0: EAX = the result of `CALL [EDX+0x2ac]` (vf171), the last instruction before the RET.
// vf308 (0x00481060, the only implementation) loads EAX before it does anything else, so a plain virtual call is exact for it. The object r can be of several classes whose vf171 are
// different functions (about twenty implementations of slot 171 exist; the ones I read, 0x00471800 / 0x004746C0 / 0x00477F50, all start with a write to EAX), and a callee that
// returns after a byte write would hand back its entry EAX, so the EAX vf171 is ENTERED with is reproduced as in the original: EAX = r (`MOV EDX,[EAX]` / `MOV ECX,EAX` do not
// touch it). A C++ call cannot choose EAX, so that call goes through a small naked thunk that loads ECX and EAX and pushes the two arguments (CallEax2).
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf315.cpp, full EAX compared, mock of vf171 sometimes returns only AL like such a callee). Hooked in the played set.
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
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf315_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a, uint32_t b) {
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

uint32_t __fastcall ZLNKWHANDS_vf315(void* self, void* /*edx*/, uint32_t a) {
    void* const r = h2::vcall<void*>(self, 308);
    if (r == nullptr) return 0u;
    const uint32_t rp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(r));
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(r, 0)));
    return ZLNKWHANDS_vf315_CallEax2(reinterpret_cast<uintptr_t>(vt[171]), rp, rp, a, 0u);
}

} // namespace h2::impl
