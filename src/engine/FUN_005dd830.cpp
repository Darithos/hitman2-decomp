// FUN_005dd830 -- 0x005DD830 -- scriptengine.cpp: lower-bound search in a binary tree keyed by a byte range; stores the found node (or the header) through an out pointer.
//
//   uint32_t __thiscall FUN_005dd830(void* this, uint32_t* out, const void* key);       // RET 8; ECX = this (pointer to the header pointer); EAX = out
//
//   hdr = [this];  best = hdr;  x = [hdr+1];                       // root pointer at the odd offset +1
//   while (x) {                                                    // node: left [x+5], right [x+9], key begin [x+0xD], key end [x+0x11]
//       kb = [key]; nb = [x+0xD]; nlen = [x+0x11]-nb; klen = [key+4]-kb;
//       n = (klen < nlen) ? klen : nlen (signed);  r = 0x006191A0(nb, kb, n);          // memcmp: __cdecl, 3 arguments
//       if (r != 0) right = ((int)r < 0);  else right = (nlen < klen);                // signed length compare
//       if (right) x = [x+9]; else { best = x; x = [x+5]; }
//   }
//   [out] = best;  return out;
//   (the original also uses its own stack slots [esp+0x14]/[esp+0x20] as scratch for the two lengths: not observable, the argument slots are popped by RET 8)
//
// Verified in the function lab (tests/lab/FUN_005dd830.cpp, memcmp mocked at site 0x005DD871). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dd830(void* self, void* /*edx*/, uint32_t out, uint32_t key) {
    void* const hdr = h2::rdp(self, 0);
    uint32_t best = reinterpret_cast<uint32_t>(hdr);
    uint32_t x = h2::rd<uint32_t>(hdr, 1);
    if (x != 0) {
        const void* const k = reinterpret_cast<const void*>(static_cast<uintptr_t>(key));
        do {
            const void* const node = reinterpret_cast<const void*>(static_cast<uintptr_t>(x));
            const uint32_t kb = h2::rd<uint32_t>(k, 0);
            const uint32_t nb = h2::rd<uint32_t>(node, 0xd);
            const int32_t nlen = static_cast<int32_t>(h2::rd<uint32_t>(node, 0x11) - nb);
            const int32_t klen = static_cast<int32_t>(h2::rd<uint32_t>(k, 4) - kb);
            const int32_t n = (klen < nlen) ? klen : nlen;
            const uint32_t r = h2::callCdecl<uint32_t>(0x006191A0, nb, kb, static_cast<uint32_t>(n));
            const bool right = (r != 0) ? (static_cast<int32_t>(r) < 0) : (nlen < klen);
            if (right) {
                x = h2::rd<uint32_t>(node, 9);
            } else {
                best = x;
                x = h2::rd<uint32_t>(node, 5);
            }
        } while (x != 0);
    }
    h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(out)), 0, best);
    return out;
}

} // namespace h2::impl
