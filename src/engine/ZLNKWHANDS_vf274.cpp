// ZLNKWHANDS::vf274 -- 0x00481A00 -- clamp the sub-object's window and re-apply it.
//
//   uint32_t __thiscall ZLNKWHANDS_vf274(ZLNKWHANDS* this, void* sub);                                // RET 4; EAX = the result of the LAST call (sub.vf205), callers may use it
//
// r1 = this.vf330(sub);  r2 = sub.vf208();  r3 = sub.vf206();                                            // all int32
// t = min(r2, r1 + r3) (signed);  u = t - r3;
// this.vf331(sub, r1 - u);  sub.vf207(u + r3);  return sub.vf205(1);                                    // 32-bit wrap-around arithmetic
// (It was `void` until 2026-10-11: the original ends in `call [edx+0x334]; pop edi; pop esi; pop ebp; pop ebx; ret 4`, so a caller that returns or tests this function's EAX saw junk.)
//
// EAX AT THE RET: the result of sub.vf205(1). Right before that call the original's EAX is the result of sub.vf207 (only `mov edx,[esi]` sits between them), and before the vf207
// call it is sub's vtable pointer (`mov eax,[esi]`). A callee that returns without writing EAX hands its entry EAX back, so the chain can run through both: a C++ call cannot choose
// EAX, the two calls go through a small naked thunk that loads ECX (= sub), EAX and the one stack argument first (ZLNKWHANDS_vf274_CallEax1). The results of the earlier calls are
// values (r1, r2, r3) and are read with ordinary virtual calls; they do not reach EAX at the RET except through the arguments the thunked calls receive.
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf274.cpp), full EAX compared. Not hooked into the game.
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
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   -- an original __thiscall method with ONE stack argument (the callee pops it, RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf274_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf274(void* self, void* /*edx*/, void* sub) {
    const int32_t r1 = h2::vcall<int32_t>(self, 330, sub);
    const int32_t r2 = h2::vcall<int32_t>(sub, 208);
    const int32_t r3 = h2::vcall<int32_t>(sub, 206);
    const int32_t sum = static_cast<int32_t>(static_cast<uint32_t>(r1) + static_cast<uint32_t>(r3));
    const int32_t t = (r2 < sum) ? r2 : sum;
    const uint32_t u = static_cast<uint32_t>(t) - static_cast<uint32_t>(r3);
    h2::vcall<void>(self, 331, static_cast<const void*>(sub), static_cast<uint32_t>(r1) - u);
    const uint32_t subEcx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sub));
    const uint32_t vt1 = rd<uint32_t>(sub, 0);                                                                       // mov eax,[esi]
    const uint32_t r207 = ZLNKWHANDS_vf274_CallEax1(reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(vt1))[207], subEcx, vt1, u + static_cast<uint32_t>(r3));
    const uint32_t vt2 = rd<uint32_t>(sub, 0);                                                                       // mov edx,[esi]
    return ZLNKWHANDS_vf274_CallEax1(reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(vt2))[205], subEcx, r207, 1u);   // EAX at the call = vf207's result
}

} // namespace h2::impl
