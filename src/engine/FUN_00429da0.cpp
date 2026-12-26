// FUN_00429da0 -- 0x00429DA0 -- geombuffer.cpp: find a key in a packed dword run list and (optionally) take it out of the list.
//
//   uint32_t __thiscall FUN_00429da0(void* this, uint32_t idx, uint32_t key, uint32_t take /*only the low byte is read*/);   // RET 12
//   EAX: 1 = key not found; 0 = found and `take` == 0, or found single entry removed by marking; 4 = found single entry closed by 0x00429FD0;
//        0 or 2 = found inside a range entry that was split (2 when a side of the range became shorter than 0x150 and its bit 1 was cleared). All of EAX on every path.
//
//   list = [this+0x1D] + 4 + idx*4. Each dword: bits 3..31 = value, bit 0 = end of list, bit 1 = "range" (the entry and the NEXT dword form [lo, hi]).
//   walk: single entry: value == key -> found, else next dword. range: lo <= key <= hi -> found, else the end bit is the one of the hi dword, skip both.
//   stops at found or after an entry whose end bit is set.
//   found single, take: bit 0 clear -> 0x00429FD0(p) (stdcall RET 4, shifts the following dwords down), return 4;
//                       bit 0 set   -> the previous dword gets bit 0 (or, when p is the first dword, *p = 1), return 0.
//   found range, take: split [lo, hi] at key: the shorter side keeps its end, the other side is moved by 0x70 past the key; every 0x70 step of the
//                      cut-out part is handed to 0x00429B60(this, idx, step) (__thiscall RET 8).
//
// The result variable lives in the caller's 3rd argument slot and `return 4` writes the 1st argument slot first (writes own arg slot; RET 12, callee-pop).
// pad 00429DBD(3 bytes, executed: `lea ecx,[ecx]` before the loop head), 00429F19(7 bytes, executed: `lea esp,[esp]` before the call loop): not reproduced.
// The `test al,al ; jz` at 0x00429F44 is reached only with the found byte = 0 (it is 0 or 1), so its fall-through to 0x00429F48 is taken only from 0x00429E1F.
// Verified in the function lab (tests/lab/FUN_00429da0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t Ld(uint32_t addr) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(addr)), 0); }
inline uint8_t Ld8(uint32_t addr) { return h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(addr)), 0); }
inline void St(uint32_t addr, uint32_t v) { h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(addr)), 0, v); }
} // namespace

uint32_t __fastcall FUN_00429da0(void* self, void* /*edx*/, uint32_t idx, uint32_t key, uint32_t take) {
    const uint32_t first = h2::rd<uint32_t>(self, 0x1D) + idx * 4 + 4;
    uint32_t p = first;
    bool found = false;
    uint32_t range;
    uint8_t end;
    do {
        const uint32_t d = Ld(p);
        end = static_cast<uint8_t>(d & 1u);
        range = (d >> 1) & 1u;
        const uint32_t v = d & 0xFFFFFFF8u;
        if (range == 0) {
            if (v == key) found = true;
            else p += 4;
        } else if (v <= key && key <= (Ld(p + 4) & 0xFFFFFFF8u)) {
            found = true;
        } else {
            end = static_cast<uint8_t>(Ld8(p + 4) & 1u);
            p += 8;
        }
    } while (end == 0 && !found);

    if (!found) return 1u;
    if ((take & 0xFFu) == 0) return 0u;

    if (range == 0) {
        if ((Ld8(p) & 1u) == 0) {
            h2::callThis<uint32_t>(0x00429FD0, self, p);
            return 4u;
        }
        if (first >= p) St(p, 1u);
        else St(p - 4, Ld(p - 4) | 1u);
        return 0u;
    }

    uint32_t res = 0;
    const uint32_t lo = Ld(p);
    const uint32_t hi = Ld(p + 4);
    const uint32_t dHi = (hi & 0xFFFFFFF8u) - key;
    const uint32_t dLo = key - (lo & 0xFFFFFFF8u);
    uint32_t from, to;
    if (dLo < dHi) {                                         // the low side is shorter: the range now starts at key + 0x70
        if (dHi - 0x70u < 0xE0u) { St(p, lo & 0xFFFFFFFDu); res = 2; }
        St(p, (key + 0x70u) | (Ld(p) & 7u));
        from = lo & 0xFFFFFFF8u;
        to = key - 0x70u;
    } else {                                                 // the high side is shorter: the range now ends at key - 0x70
        from = key + 0x70u;
        if (dLo - 0x70u < 0xE0u) { St(p, lo & 0xFFFFFFFDu); res = 2; }
        if (dLo == 0x70u) {
            to = 0;
        } else {
            St(p + 4, (hi & 7u) | (key - 0x70u));
            to = hi & 0xFFFFFFF8u;
        }
    }
    for (uint32_t s = from; s <= to; s += 0x70u)
        h2::callThis<uint32_t>(0x00429B60, self, idx, s);
    return res;
}

} // namespace h2::impl
