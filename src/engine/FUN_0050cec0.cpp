// FUN_0050cec0 -- 0x0050CEC0 -- release the storage of a dword vector (begin pointer at +0, end pointer at +8): when the vector holds at least one element, free it with 0x005C93B0(begin,
// byte count). Called only from SEH unwind funclets (Unwind@00633F88, ... `mov ecx,[ebp-x] ; call 0x0050CEC0`), plus one more list of such sites.
//
//   uint32_t __thiscall FUN_0050cec0(void* this);          // plain RET, no stack argument; EAX = 0 when the vector is empty, else the result of 0x005C93B0 (all of EAX)
//
//   begin = [this]; end = [this+8];
//   n = (int)(end - begin) >> 2;                           // sar eax,2 : ARITHMETIC shift of the byte difference (a negative difference gives a negative, non-zero n)
//   if (n == 0) return 0;                                  // `test eax,eax ; jz ret` : EAX = n = 0
//   return 0x005C93B0(begin, (uint32_t)n << 2);            // __stdcall, two stack arguments (RET 8; pushed byte count first, then begin), ECX not read
//
// Callee-EAX: 0x005C93B0 (`mov eax,[0x6643CC] ; mov ecx,[eax] ; ...`) writes EAX before anything else on every path, so a plain call keeps its result; the callee does not read ECX or EDX.
// Verified in the function lab (tests/lab/FUN_0050cec0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0050cec0(void* self, void* /*edx*/) {
    const uint32_t begin = h2::rd<uint32_t>(self, 0);
    const uint32_t end = h2::rd<uint32_t>(self, 8);
    const int32_t n = static_cast<int32_t>(end - begin) >> 2;
    if (n == 0) return 0u;
    return h2::callStd<uint32_t>(0x005C93B0, begin, static_cast<uint32_t>(n) << 2);
}

} // namespace h2::impl
