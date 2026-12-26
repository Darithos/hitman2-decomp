// FUN_004b55d0 -- 0x004B55D0 -- fixed-point accumulate helper (MatPosAnim FrameUpdate / EvaluateFuzzy): *acc += *src; *out = *acc << 10; returns out.
//
//   void* __fastcall FUN_004b55d0(void* out /*ECX*/, int32_t* acc /*EDX*/, const int32_t* src /*stack*/);   // RET 4: true register convention, ECX AND EDX are inputs
//
//   v = *src;                       // `mov ecx,[esp+4] ; mov ecx,[ecx]`   (read first)
//   s = *acc + v;                   // `mov esi,[edx] ; add esi,ecx`
//   *acc = s;                       // `mov [edx],esi`
//   *out = s << 10;                 // `mov edx,esi ; shl edx,0xA ; mov [eax],edx`   (eax = out, copied from ECX at entry)
//   return out;                     // EAX = ECX at entry, all of EAX
//
// Convention (from both callers, 0x004B518D in FrameUpdate and 0x005739F4 in EvaluateFuzzy): `push <src> ; mov edx,<acc> ; lea ecx,<out> ; call`, the result EAX is read afterwards. ECX is
// the out pointer, EDX the accumulator pointer, one stack argument, RET 4. The memory accesses keep the original's order (read *src, read *acc, write *acc, write *out), so aliased
// pointers (out == acc, src == acc, src == out) behave as in the original.
// Verified in the function lab (tests/lab/FUN_004b55d0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

void* __fastcall FUN_004b55d0(void* out, void* acc, const void* src) {
    const uint32_t v = rd<uint32_t>(src, 0);
    const uint32_t s = rd<uint32_t>(acc, 0) + v;
    wr<uint32_t>(acc, 0, s);
    wr<uint32_t>(out, 0, s << 10);
    return out;
}

} // namespace h2::impl
