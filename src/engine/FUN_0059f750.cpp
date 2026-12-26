// FUN_0059f750 -- 0x0059F750 -- timeslicing.h: shorten the "next" links of a chain of 0x15-byte records: for each record of the chain starting at `key`, find the
// farthest record ahead that 0x0059B920 still accepts (gallop: 1, 2, 4 ... steps while it accepts, then halve back down) and link the record straight to it.
//
//   uint32_t __thiscall FUN_0059f750(void* this, uint32_t key /*only the low word is tested; the full dword is the EAX of the first exit*/);   // RET 4
//   (caller FUN_0059DDB0 0x0059E96D: `push ecx (movzx word) ; mov ecx,ebx ; call`, EAX not used afterwards)
//
//   records: base = dword[this+0x93] (odd offset); record i at base + i*0x15: word next at +0xE, byte flags at +0x14 (bit 0 = stop).
//   flag = 0; while (key & 0xFFFF) {
//     r = 0x0059EBF0(this, key, flag)              (__thiscall RET 8: AX = key when flag bit 0 is clear, else a word of this+0x99; only AX is written on the first path)
//     node = rec(r & 0xFFFF); best = node->next; if best == 0: return r
//     step = 1; gallop: walk `step` links from best (stop at a 0 link; a record with bit 0 set ends the gallop), ask 0x0059B920(this, rec, node, 0) (__thiscall RET 12),
//       accepted: best = that record, step *= 2; then halve: step /= 2 while > 1, walk `step` links from best, accepted: best = that record.
//     (no gallop / halving when flag bit 0 or best's bit 0 is set); if neither flag bit 0 nor best's bit 0: node->next = best
//     flag = node->flags; key = node->next; }
//   return 0 (the zero-extended last next word).
//
// EAX: key (the full argument dword) when its low word is 0; r when the first record has no next link: r's bits 16..31 are then the bits the ORIGINAL had in EAX when it
// called 0x0059EBF0 (`mov eax,[esp+0x14] ; push eax`: an uninitialised local whose low byte is the flag) -- undefined stack bytes, not reproducible; this version returns
// whatever the call leaves (the test compares only AX on that path); 0 otherwise. Only the low byte of the flag local is pushed defined: ours pushes the zero-extended byte
// (the callee reads only that byte). The best-record flag byte lives in the original's own argument slot ([esp+0x28]: writes own arg slot, RET 4 callee-pop).
// pad 0059F7BC(4 bytes, executed: `lea esp,[esp]` before the gallop loop head), 0059F7EE(2 bytes, executed: `mov edi,edi`): not reproduced.
// The `jbe` at 0x0059F7BA (flags of `test si,si` with SI != 0), the key tests at 0x0059F7C6 / 0x0059F852 (key is non-zero there) and `jle` at 0x0059F892 (step >= 1 after
// halving a step > 1) are never taken; written as the straight code.
// Verified in the function lab (tests/lab/FUN_0059f750.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint16_t Ld16(uint32_t a) { return h2::rd<uint16_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), 0); }
inline uint8_t Ld8(uint32_t a) { return h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), 0); }
inline void St16(uint32_t a, uint16_t v) { h2::wr<uint16_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(a)), 0, v); }
inline uint32_t Rec(uint32_t base, uint16_t i) { return static_cast<uint32_t>(i) * 0x15u + base; }
} // namespace

uint32_t __fastcall FUN_0059f750(void* self, void* /*edx*/, uint32_t key) {
    if (static_cast<uint16_t>(key) == 0) return key;
    uint8_t flag = 0;
    for (;;) {
        const uint32_t r = h2::callThis<uint32_t>(0x0059EBF0, self, key, static_cast<uint32_t>(flag));
        const uint32_t node = Rec(h2::rd<uint32_t>(self, 0x93), static_cast<uint16_t>(r));
        uint8_t curf = Ld8(node + 0x14);
        uint16_t cur = Ld16(node + 0xE);
        if (cur == 0) return r;
        int32_t step = 1;
        uint16_t best = cur;
        uint8_t bestf = curf;

        // gallop: 1, 2, 4 ... links ahead while 0x0059B920 accepts
        while ((flag & 1u) == 0 && (curf & 1u) == 0) {
            const uint32_t base = h2::rd<uint32_t>(self, 0x93);
            uint32_t e = Rec(base, cur);
            bool stop = false;
            for (int32_t i = 0; i < step; ++i) {
                cur = Ld16(e + 0xE);
                curf = Ld8(e + 0x14);
                if (cur == 0) break;
                if (curf & 1u) { stop = true; break; }
                e = Rec(base, cur);
            }
            if (stop || (curf & 1u) || cur == 0) break;
            if (h2::callThis<uint32_t>(0x0059B920, self, e, node, 0u) == 0) break;
            best = cur;
            bestf = curf;
            step = static_cast<int32_t>(static_cast<uint32_t>(step) * 2u);
        }
        cur = best;
        curf = bestf;

        bool skipStore = false;
        if (cur != 0) {
            if (flag & 1u) {
                skipStore = true;
            } else if ((curf & 1u) == 0 && step > 1) {
                do {                                                     // halve back down
                    step /= 2;
                    const uint32_t base = h2::rd<uint32_t>(self, 0x93);
                    uint32_t e = Rec(base, cur);
                    bool fail = false;
                    for (int32_t i = 0; i < step; ++i) {
                        cur = Ld16(e + 0xE);
                        curf = Ld8(e + 0x14);
                        if (cur == 0) { fail = true; break; }
                        if (curf & 1u) break;
                        e = Rec(base, cur);
                    }
                    if (!fail && cur != 0 && (curf & 1u) == 0 && h2::callThis<uint32_t>(0x0059B920, self, e, node, 0u) != 0) {
                        best = cur;
                        bestf = curf;
                    } else {
                        cur = best;
                        curf = bestf;
                    }
                } while (step > 1);
            }
        }
        if (!skipStore && (flag & 1u) == 0 && (curf & 1u) == 0) St16(node + 0xE, best);

        flag = Ld8(node + 0x14);
        key = Ld16(node + 0xE);
        if (key == 0) return 0u;
    }
}

} // namespace h2::impl
