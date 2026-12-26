// ConstrainedParticleSystem::CopyFrom -- 0x004E00F0 -- deep copy of the three particle/constraint arrays of another system into this one.
//
//   uint32_t __thiscall ConstrainedParticleSystem_CopyFrom(void* this, void* src);   // RET 4 (the MSVC SEH frame of the original is not reproduced)
//
// All offsets are unaligned (packed struct): counts at +0x28 / +0x2C / +0x30 / +0x34 are copied from src first; then for each of the three arrays
//   (ptr at +0x0F, count +0x28, element 0x34 bytes, element initialiser 0x004DEF20 __thiscall)
//   (ptr at +0x13, count +0x2C, element 0x0C bytes, element initialiser 0x004DF140 __thiscall)
//   (ptr at +0x17, count +0x30, element 0x0C bytes, element initialiser 0x004DF140 __thiscall)
// count == 0: the pointer is set to 0; else: free the old array (0x004029D0, cdecl, if non-null), allocate count*size (0x004DFA10, cdecl, result in EAX; null stays null),
// run the initialiser on each element when the allocation succeeded and count-1 >= 0 (signed), store the pointer, then copy count*size bytes from src's array with
// `rep movsd` (+ `rep movsb` for the 0 remaining bytes). A null allocation therefore makes the real game fault in `rep movsd` (page 0): the copy is done with the same
// instructions so the lab can skip that one instruction for both sides.
//
// EAX at the ret: the third array's byte count, count3*12 (`mov eax,ecx` after `lea ecx,[ebx+ebx*2]; shl ecx,2`), or 0 when count3 == 0 (EAX = the loaded count).
// The initialiser 0x004DF140 keeps EDX intact (the original loop counts in EDX across the call); it is mocked in the lab by a naked EDX-preserving mock.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_CopyFrom.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// rep movsd / rep movsb exactly as the original does (the lab skips a faulting rep movsd to a null destination)
void CopyFrom_Rep(uint32_t dst, uint32_t src, uint32_t bytes) {
    const uint32_t d = bytes >> 2, r = bytes & 3u;
    __asm {
        mov edi, dst
        mov esi, src
        mov ecx, d
        rep movsd
        mov ecx, r
        rep movsb
    }
}
uint32_t CopyFrom_Array(void* self, void* src, uint32_t cntOff, uint32_t ptrOff, uint32_t elem, uintptr_t init, bool lastArray, uint32_t* byteCount) {
    (void)lastArray;
    const uint32_t oldp = h2::rd<uint32_t>(self, ptrOff);
    if (oldp) h2::callCdecl<uint32_t>(0x004029D0, oldp);
    const uint32_t n = h2::rd<uint32_t>(self, cntOff);
    uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, n * elem);
    if (p != 0) {
        if (static_cast<int32_t>(n - 1u) >= 0) {
            uint32_t e = p;
            for (uint32_t k = n; k != 0; --k) { h2::callThis<uint32_t>(init, reinterpret_cast<const void*>(static_cast<uintptr_t>(e))); e += elem; }
        }
    }
    const uint32_t n2 = h2::rd<uint32_t>(self, cntOff);
    const uint32_t bytes = n2 * elem;
    h2::wr<uint32_t>(self, ptrOff, p);
    const uint32_t s = h2::rd<uint32_t>(src, ptrOff);
    CopyFrom_Rep(p, s, bytes);
    *byteCount = bytes;
    return p;
}
} // namespace

uint32_t __fastcall ConstrainedParticleSystem_CopyFrom(void* self, void* /*edx*/, void* src) {
    h2::wr<uint32_t>(self, 0x28, h2::rd<uint32_t>(src, 0x28));
    h2::wr<uint32_t>(self, 0x2C, h2::rd<uint32_t>(src, 0x2C));
    h2::wr<uint32_t>(self, 0x30, h2::rd<uint32_t>(src, 0x30));
    h2::wr<uint32_t>(self, 0x34, h2::rd<uint32_t>(src, 0x34));
    uint32_t bytes = 0;
    if (h2::rd<uint32_t>(self, 0x28) == 0) h2::wr<uint32_t>(self, 0x0F, 0u);
    else CopyFrom_Array(self, src, 0x28, 0x0F, 0x34, 0x004DEF20, false, &bytes);
    if (h2::rd<uint32_t>(self, 0x2C) == 0) h2::wr<uint32_t>(self, 0x13, 0u);
    else CopyFrom_Array(self, src, 0x2C, 0x13, 0x0C, 0x004DF140, false, &bytes);
    if (h2::rd<uint32_t>(self, 0x30) == 0) {
        h2::wr<uint32_t>(self, 0x17, 0u);
        return 0u;                                           // EAX = the loaded count (0)
    }
    CopyFrom_Array(self, src, 0x30, 0x17, 0x0C, 0x004DF140, true, &bytes);
    return bytes;                                            // EAX = count3 * 12
}

} // namespace h2::impl
