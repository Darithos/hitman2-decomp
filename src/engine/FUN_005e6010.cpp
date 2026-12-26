// FUN_005e6010 -- 0x005E6010 -- glacierhost.cpp: lookup in a red-black-style tree (std::map::find) keyed by a byte range: `*out = (node found) ? node : head; return out`.
//
//   void* __thiscall FUN_005e6010(void* this, void** out, void* range);   // RET 8; ECX = this (`mov ebx,ecx`), a1 = out (the iterator result slot), a2 = range = {+0 start, +4 end} of the search key
//
//   head = [this]; cand = head; node = [head+1] (root);       // node layout (packed, byte offsets): +5 left, +9 right, +0xD key start, +0x11 key end
//   while (node) { c = 0x005DD350(ecx = [node+0xD], edx = [node+0x11], range[0], range[4]);     // lower-bound compare, TRUE register convention (ECX and EDX inputs) + two stack args, RET 8
//                  if (c < 0) node = [node+9]; else { cand = node; node = [node+5]; } }
//   if (cand != [this]) {                                                                         // found a candidate: the key must not sort before it
//       klen = range[4] - range[0];  nlen = [cand+0x11] - [cand+0xD];  n = min(klen, nlen) (signed);
//       r = 0x006191A0(range[0], [cand+0xD], n);                                                  // memcmp-style, __cdecl, 3 arguments (plain RET, caller pops)
//       found = (r == 0) ? !(klen < nlen) : !(r < 0);
//       if (found) { *out = cand; return out; }
//   }
//   *out = [this];  return out;                                                                   // not found: the head (end) is stored; EAX = out in both cases
// (the original's `setg al ; test eax,eax ; jl` after an equal memcmp can never jump: EAX is 0 or 1 there.)
//
// Written as C++ (loop, ifs). 0x005DD350 reads EDX as an input (its first instruction is `sub edx,ecx`): it is called as a __fastcall(ecx, edx, a, b) function through h2::resolveCall, which hands
// it both registers and keeps the original's stack depth. 0x006191A0 is a plain-RET cdecl (`add esp,0xC` after the call). EDX is not read after any call by the original (every use reloads).
// Verified in the function lab (tests/lab/FUN_005e6010.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e6010(void* self, void* /*edx*/, void* out, void* range) {
    typedef int(__fastcall * CmpFn)(uint32_t, uint32_t, uint32_t, uint32_t);
    const uint32_t head0 = h2::rd<uint32_t>(self, 0);
    uint32_t cand = head0;
    uint32_t node = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(cand)), 1);
    while (node != 0) {
        void* const n = reinterpret_cast<void*>(static_cast<uintptr_t>(node));
        const uint32_t kend = h2::rd<uint32_t>(range, 4);
        const uint32_t kstart = h2::rd<uint32_t>(range, 0);
        const uint32_t nend = h2::rd<uint32_t>(n, 0x11);
        const uint32_t nstart = h2::rd<uint32_t>(n, 0xD);
        const int c = reinterpret_cast<CmpFn>(h2::resolveCall(0x005DD350))(nstart, nend, kstart, kend);
        if (c < 0) {
            node = h2::rd<uint32_t>(n, 9);
        } else {
            cand = node;
            node = h2::rd<uint32_t>(n, 5);
        }
    }
    if (cand != h2::rd<uint32_t>(self, 0)) {
        void* const cn = reinterpret_cast<void*>(static_cast<uintptr_t>(cand));
        const uint32_t kstart = h2::rd<uint32_t>(range, 0);
        const uint32_t nstart = h2::rd<uint32_t>(cn, 0xD);
        const int klen = static_cast<int>(h2::rd<uint32_t>(range, 4) - kstart);
        const int nlen = static_cast<int>(h2::rd<uint32_t>(cn, 0x11) - nstart);
        const int len = (nlen < klen) ? nlen : klen;
        const int r = h2::callCdecl<int>(0x006191A0, kstart, nstart, static_cast<uint32_t>(len));
        const bool found = (r == 0) ? !(klen < nlen) : !(r < 0);
        if (found) {
            h2::wr<uint32_t>(out, 0, cand);
            return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
        }
    }
    h2::wr<uint32_t>(out, 0, h2::rd<uint32_t>(self, 0));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
}

} // namespace h2::impl
