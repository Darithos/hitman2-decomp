// FUN_005ebd90 -- 0x005EBD90 -- (runtime_signature) copy the signature buffer of the runtime state object into a freshly allocated block and report its length.
//
//   uint32_t __thiscall FUN_005ebd90(void* this, uint32_t* outLen);   // RET 4, ECX = this, one stack argument (the output length pointer)
//
//   st  = [this+0x4A00];                                  // the state object
//   p   = 0x005D4FD0([st+0x136A]);                        // __cdecl, plain RET, one argument = the length read BEFORE the call (the engine allocator: size -> block)
//   n   = [st+0x136A];  src = [st+0x136E];                // both RE-READ after the call (`mov ecx,[ebx+0x136a] ; mov esi,[ebx+0x136e]`)
//   copy n bytes src -> p: n/4 dwords, then n%4 bytes, both ascending (`rep movsd` then `rep movsb`)
//   *outLen = [st+0x136A];                                // a third read, after the copy
//   return p;                                             // EAX = the allocator's result, untouched since the call
//
// EAX: the allocator 0x005D4FD0 writes EAX first (`mov eax,[0x006643CC]`) on every path, so a plain call is exact (no entry-EAX dependence). The copy is a plain forward loop because the
// block may overlap the source in the game only by a bug (the lab keeps them apart); `rep movsd/movsb` with DF = 0 is exactly an ascending dword then byte loop.
// Callers: not looked up (convention from the asm: ECX read first, `ret 4`). Size 70 as in the assignment (no filler). Verified in the function lab (tests/lab/FUN_005ebd90.cpp). Not hooked.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ebd90(void* self, void* /*edx*/, uint32_t* outLen) {
    void* const st = h2::rdp(self, 0x4A00);
    const uint32_t p = h2::callCdecl<uint32_t>(0x005D4FD0, h2::rd<uint32_t>(st, 0x136A));
    const uint32_t n = h2::rd<uint32_t>(st, 0x136A);
    const uint8_t* const src = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(h2::rd<uint32_t>(st, 0x136E)));
    uint8_t* const dst = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(p));
    uint32_t i = 0;
    for (uint32_t k = n >> 2; k != 0; --k, i += 4) {
        uint32_t w;
        std::memcpy(&w, src + i, 4);
        std::memcpy(dst + i, &w, 4);
    }
    for (uint32_t k = n & 3u; k != 0; --k, ++i) dst[i] = src[i];
    *outLen = h2::rd<uint32_t>(st, 0x136A);
    return p;
}

} // namespace h2::impl
