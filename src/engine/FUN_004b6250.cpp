// FUN_004b6250 -- 0x004B6250 -- fixed-point helper (MatPosAnim FrameUpdate / EvaluateFuzzy): *out = *acc - ftol(f * [0x0063BC20]); returns out.
//
//   void* __fastcall FUN_004b6250(void* out /*ECX*/, const int32_t* acc /*EDX*/, float f /*stack, as bits*/);   // RET 4: true register convention, ECX AND EDX are inputs
//
//   n = __ftol(f * [0x0063BC20]);   // `fld [esp+4] ; fmul [0x63BC20] ; call 0x005A145C`: the real __ftol (truncating FISTP, EAX = the low 32 bits), ST0 consumed
//   *out = *acc - n;                // `mov ecx,[edi] ; sub ecx,eax ; mov [esi],ecx`: *acc is read AFTER the call (a callee could change it), *out written last
//   return out;                     // EAX = ESI = ECX at entry, all of EAX
//
// Convention (from the callers 0x004B60DA in FrameUpdate and 0x005731C8, 0x0057323B, 0x0057327D, 0x005732FD, 0x005735B2 in EvaluateFuzzy: `push <float bits> ; lea edx,<acc> ; lea ecx,<out> ;
// call`, then EAX is read as a pointer): ECX = out, EDX = acc, one stack argument (the float), RET 4. The constant 0x0063BC20 is in .rdata (real in the lab and in the game).
// x87: the FLD / FMUL / __ftol sequence is executed by the same instructions as the original's, in a naked helper (a signalling NaN is quieted by FLD, the sticky exception flags and
// the live precision control behave as in the game); __ftol itself is the real original code (a pure FISTP helper), called through h2::resolveCall.
// Verified in the function lab (tests/lab/FUN_004b6250.cpp), full EAX compared, FNLAB_PC 24 and 53. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

namespace {
// n = fnFtol(f * [0x0063BC20]): FLD m32 ; FMUL m32 ; call fnFtol (ST0 in, EAX out).
__declspec(naked) uint32_t __stdcall F6250_Ftol(uintptr_t /*fnFtol*/, uint32_t /*bits*/) {
    __asm {
        fld  dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 4]
        fmul dword ptr ds:[0063BC20h]
        call eax
        ret  8
    }
}
} // namespace

void* __fastcall FUN_004b6250(void* out, void* acc, uint32_t fbits) {
    const uint32_t n = F6250_Ftol(h2::resolveCall(0x005A145C), fbits);
    const uint32_t r = rd<uint32_t>(acc, 0) - n;
    wr<uint32_t>(out, 0, r);
    return out;
}

} // namespace h2::impl
