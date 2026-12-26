// FUN_005e5d60 -- 0x005E5D60 -- glacierhost.cpp: insert with a position hint into a red-black tree keyed by a byte range (std::map::insert(iterator hint, const value&)).
//
//   iterator* __thiscall FUN_005e5d60(void* this, iterator* out, iterator hint, range* key);   // RET 0xC; ECX = this = {+0 head node, +4 count}
//
//   node layout (packed, byte offsets): +1 parent, +5 left, +9 right, +0xD key; head+5 = leftmost (begin), head+9 = rightmost.  less(a, b) = 0x005DE070(ecx = a, edx = b) (AL).
//   it = hint (copied by 0x005E5F20(ecx = &it, &hint)); h = [this];
//   if (it == [h+5]) {                                              // hint == begin()
//       if ([this+4] != 0 && less(key, it+0xD)) {                   // inlined _Insert(it, it, key)
//           if (it == [this] || it != 0 || less(key, 0xD)) { n = 0x005E6400(key); [it+5] = n; h = [this];
//               if (it == h) { [h+1] = n; [[this]+9] = n; } else if (it == [h+5]) [h+5] = n; }
//           else { n = 0x005E6400(key); [it+9] = n; h = [this]; if (it == [h+9]) [h+9] = n; }
//           [n+1] = it; [n+5] = 0; [n+9] = 0; 0x005DD660(ecx = n, edx = [this]+1) (rebalance); [this+4]++; *out = n; return out;
//       }
//       *out = *0x005E6280(&pair, key); return out;                // plain insert
//   }
//   if (it == h) {                                                  // hint == end()
//       if (less([h+9]+0xD, key)) { 0x005E60E0(out, 0, [[this]+9], key); return out; }
//       *out = *0x005E6280(&pair, key); return out;
//   }
//   prev = it; 0x005DD610(ecx = &prev) (--prev);
//   if (less(prev+0xD, key) && less(key, it+0xD)) {
//       if ([prev+9] == 0) 0x005E60E0(out, 0, prev, key); else 0x005E60E0(out, it, it, key); return out;
//   }
//   *out = *0x005E6280(&pair, key); return out;
// EAX = out (full) on every return (`mov eax,edi` / `mov eax,[esp+..]`; no callee result reaches EAX).
//
// Written as C++. Register-convention callees (TRUE ECX and EDX inputs) are called as __fastcall through h2::resolveCall: 0x005DE070 (RET, result in AL only, only AL
// tested), 0x005DD660 (RET). 0x005E5F20 (ECX = &it, one stack arg = &hint, RET 4), 0x005DD610 (ECX = &prev, RET) take the addresses of locals: here locals of the same
// meaning; 0x005E6400 / 0x005E6280 (RET 4 / RET 8) and 0x005E60E0 (RET 0x10) are __thiscall with ECX = this. The original passes 0x005E6280 its out pair at two different
// frame slots (esp+0x0C: 16 bytes of room; esp+0x17: 5 bytes, exactly what 0x005E6280 writes: dword node + byte); here one 16-byte local. The original never reads EDX after
// a call. The `it == 0` path of the inlined _Insert (`test ebx,ebx`) stores through node 0 ([0+9] / [0+5]): kept as written (the lab skips that one page-0 store on both sides;
// the original's +0x71..+0x7C after the skipped `mov [ebx+9],edi` run but are not recorded by the coverage tracer after a resumed exception).
// No global touched. Size 435; no padding inside. Sibling of FUN_005dd450 0x005DD450 (set 005DD450: the same instruction sequence, only the operands at +0x67, +0x80, +0xFB, +0x111, +0x171, +0x187, +0x19E differ),
// generated from it by script. Verified in the function lab (tests/lab/FUN_005e5d60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e5d60(void* self, void* /*edx*/, void* out, uint32_t hint, void* key) {
    typedef uint8_t(__fastcall * LessFn)(uint32_t, uint32_t);
    typedef void(__fastcall * RegFn)(uint32_t, uint32_t);
    auto P = [](uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); };
    const uint32_t k = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key));
    const uint32_t outA = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
    auto less = [](uint32_t a, uint32_t b) { return reinterpret_cast<LessFn>(h2::resolveCall(0x005DE070))(a, b) != 0; };

    uint32_t it = 0;
    h2::callThis<uint32_t>(0x005E5F20, &it, &hint);
    alignas(4) uint8_t pair[16];
    const uint32_t pairA = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pair));
    const uint32_t h = h2::rd<uint32_t>(self, 0);
    if (it == h2::rd<uint32_t>(P(h), 5)) {                       // hint == begin()
        if (h2::rd<uint32_t>(self, 4) != 0 && less(k, it + 0xD)) {
            uint32_t n;
            const uint32_t h0 = h2::rd<uint32_t>(self, 0);
            if (it == h0 || it != 0 || less(k, 0xD)) {
                n = h2::callThis<uint32_t>(0x005E6400, self, k);
                h2::wr<uint32_t>(P(it), 5, n);
                const uint32_t h1 = h2::rd<uint32_t>(self, 0);
                if (it == h1) {
                    h2::wr<uint32_t>(P(h1), 1, n);
                    h2::wr<uint32_t>(P(h2::rd<uint32_t>(self, 0)), 9, n);
                } else if (it == h2::rd<uint32_t>(P(h1), 5)) {
                    h2::wr<uint32_t>(P(h1), 5, n);
                }
            } else {
                n = h2::callThis<uint32_t>(0x005E6400, self, k);
                h2::wr<uint32_t>(P(it), 9, n);
                const uint32_t h1 = h2::rd<uint32_t>(self, 0);
                if (it == h2::rd<uint32_t>(P(h1), 9)) h2::wr<uint32_t>(P(h1), 9, n);
            }
            h2::wr<uint32_t>(P(n), 1, it);
            h2::wr<uint32_t>(P(n), 5, 0u);
            h2::wr<uint32_t>(P(n), 9, 0u);
            reinterpret_cast<RegFn>(h2::resolveCall(0x005DD660))(n, h2::rd<uint32_t>(self, 0) + 1);
            h2::wr<uint32_t>(self, 4, h2::rd<uint32_t>(self, 4) + 1);
            h2::wr<uint32_t>(out, 0, n);
            return outA;
        }
    } else if (it == h) {                                        // hint == end()
        if (less(h2::rd<uint32_t>(P(h), 9) + 0xD, k)) {
            h2::callThis<uint32_t>(0x005E60E0, self, outA, 0u, h2::rd<uint32_t>(P(h2::rd<uint32_t>(self, 0)), 9), k);
            return outA;
        }
    } else {
        uint32_t prev = it;
        h2::callThis<void>(0x005DD610, &prev);
        if (less(prev + 0xD, k) && less(k, it + 0xD)) {
            if (h2::rd<uint32_t>(P(prev), 9) == 0) h2::callThis<uint32_t>(0x005E60E0, self, outA, 0u, prev, k);
            else h2::callThis<uint32_t>(0x005E60E0, self, outA, it, it, k);
            return outA;
        }
    }
    const uint32_t r = h2::callThis<uint32_t>(0x005E6280, self, pairA, k);   // plain insert: {node, inserted}
    h2::wr<uint32_t>(out, 0, h2::rd<uint32_t>(P(r), 0));
    return outA;
}

} // namespace h2::impl
