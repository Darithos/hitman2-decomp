// FUN_005e3060 -- 0x005E3060 -- opaquetype_usertype.cpp: unique insert into a red-black-style tree (std::set/map::insert of a byte-range key), returning {iterator, inserted}.
//
//   pair* __thiscall FUN_005e3060(void* this, pair* out, range* key);   // RET 8; ECX = this; out = {+0 node, +4 byte inserted}; key = {+0 start, +4 end}
//
//   head = [this]; y = head; x = [head+1] (root); lt = true;          // node layout (packed, byte offsets): +1 parent, +5 left, +9 right, +0xD key start, +0x11 key end
//   while (x) { y = x; lt = 0x005DD350(ecx = key[0], edx = key[4], [x+0xD], [x+0x11]) < 0; x = lt ? [x+5] : [x+9]; }
//   it = y;
//   if (lt) { if (y == [[this]+5]) goto insert; 0x005DD610(&it) (iterator decrement); }
//   if (0x005DD350(ecx = [it+0xD], edx = [it+0x11], key[0], key[4]) >= 0) { out = {it, 0}; return out; }   // key already present
// insert:
//   if (y == [this] || x || 0x005DE070(ecx = key, edx = y+0xD) (AL != 0)) {   // insert as the left child
//       n = 0x005DE360(1) (node allocation, ECX = this); 0x005E3250(ecx = n+0xD, edx = key) (copy the key); [y+5] = n;
//       h = [this]; if (y == h) { [h+1] = n; [[this]+9] = n; } else if (y == [h+5]) [h+5] = n;
//   } else {                                                                   // insert as the right child
//       n = 0x005E31E0(key) (allocation + key copy, ECX = this); [y+9] = n; h = [this]; if (y == [h+9]) [h+9] = n;
//   }
//   [n+1] = y; [n+5] = 0; [n+9] = 0; 0x005DD660(ecx = n, edx = [this]+1) (rebalance); [this+4]++; out = {n, 1}; return out;
// EAX = out (full) on both returns.
//
// Written as C++. The callees 0x005DD350 (ECX, EDX + two stack args, RET 8), 0x005DE070 (ECX, EDX, RET, result in AL only), 0x005E3250 (ECX, EDX, RET) and
// 0x005DD660 (ECX, EDX, RET) take TRUE register inputs: they are called as __fastcall functions through h2::resolveCall (the compiler loads ECX and EDX right at the
// call; the original never reads EDX after a call, every use reloads it). 0x005DE360 and 0x005E31E0 are RET 4 with one stack argument; the original loads ECX = this
// before both, so they are called as __thiscall. 0x005DD610 decrements the iterator in place (ECX = its address). The original keeps the iterator in its own second
// argument slot ([esp+0x18]: writes own arg slot, RET 8 so the caller's slot is popped by the callee); here it is a local. After the descent x is always 0, so the
// `x != 0` test (the original's `test ebp,ebp ; jnz`) never decides; it is kept.
// Sibling of FUN_005e3060 (first of the set), FUN_005e6280: same instruction sequence, only the jump targets and the two callees 0x005E31E0 / 0x005E3250 differ.
// Verified in the function lab (tests/lab/FUN_005e3060.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e3060(void* self, void* /*edx*/, void* out, void* key) {
    typedef int(__fastcall * CmpFn)(uint32_t, uint32_t, uint32_t, uint32_t);
    typedef uint8_t(__fastcall * LessFn)(void*, uint32_t);
    typedef void(__fastcall * RegFn)(uint32_t, uint32_t);
    auto P = [](uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); };

    uint32_t y = h2::rd<uint32_t>(self, 0);
    uint32_t x = h2::rd<uint32_t>(P(y), 1);
    bool lt = true;
    while (x != 0) {
        const uint32_t b = h2::rd<uint32_t>(P(x), 0x11);
        const uint32_t a = h2::rd<uint32_t>(P(x), 0xD);
        const uint32_t k0 = h2::rd<uint32_t>(key, 0);
        const uint32_t k1 = h2::rd<uint32_t>(key, 4);
        y = x;
        lt = reinterpret_cast<CmpFn>(h2::resolveCall(0x005DD350))(k0, k1, a, b) < 0;
        x = lt ? h2::rd<uint32_t>(P(x), 5) : h2::rd<uint32_t>(P(x), 9);
    }
    uint32_t it = y;
    bool doInsert = false;
    if (lt) {
        if (y == h2::rd<uint32_t>(P(h2::rd<uint32_t>(self, 0)), 5)) {
            doInsert = true;
        } else {
            h2::callThis<void>(0x005DD610, &it);
        }
    }
    if (!doInsert) {
        const uint32_t k1 = h2::rd<uint32_t>(key, 4);
        const uint32_t ib = h2::rd<uint32_t>(P(it), 0x11);
        const uint32_t ia = h2::rd<uint32_t>(P(it), 0xD);
        const uint32_t k0 = h2::rd<uint32_t>(key, 0);
        if (reinterpret_cast<CmpFn>(h2::resolveCall(0x005DD350))(ia, ib, k0, k1) >= 0) {
            h2::wr<uint32_t>(out, 0, it);
            h2::wr<uint8_t>(out, 4, 0);
            return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
        }
    }
    uint32_t n;
    if (y == h2::rd<uint32_t>(self, 0) || x != 0 ||
        reinterpret_cast<LessFn>(h2::resolveCall(0x005DE070))(key, y + 0xD) != 0) {
        n = h2::callThis<uint32_t>(0x005DE360, self, 1u);
        reinterpret_cast<RegFn>(h2::resolveCall(0x005E3250))(n + 0xD, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key)));
        h2::wr<uint32_t>(P(y), 5, n);
        const uint32_t h = h2::rd<uint32_t>(self, 0);
        if (y == h) {
            h2::wr<uint32_t>(P(h), 1, n);
            h2::wr<uint32_t>(P(h2::rd<uint32_t>(self, 0)), 9, n);
        } else if (y == h2::rd<uint32_t>(P(h), 5)) {
            h2::wr<uint32_t>(P(h), 5, n);
        }
    } else {
        n = h2::callThis<uint32_t>(0x005E31E0, self, key);
        h2::wr<uint32_t>(P(y), 9, n);
        const uint32_t h = h2::rd<uint32_t>(self, 0);
        if (y == h2::rd<uint32_t>(P(h), 9)) h2::wr<uint32_t>(P(h), 9, n);
    }
    h2::wr<uint32_t>(P(n), 1, y);
    h2::wr<uint32_t>(P(n), 5, 0u);
    h2::wr<uint32_t>(P(n), 9, 0u);
    reinterpret_cast<RegFn>(h2::resolveCall(0x005DD660))(n, h2::rd<uint32_t>(self, 0) + 1);
    h2::wr<uint32_t>(self, 4, h2::rd<uint32_t>(self, 4) + 1);
    h2::wr<uint32_t>(out, 0, n);
    h2::wr<uint8_t>(out, 4, 1);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
}

} // namespace h2::impl
