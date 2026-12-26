// Differential test: FUN_005df630 (0x005DF630, __thiscall(String* str), RET 4, assign the C string at [this+0xC] to str) against the original code. str = {+0 begin, +4 end,
// +8 capacity end} over a 0x80-byte buffer block; the source string is in its own block (length 0..40) or, 1 case in 8, inside the buffer (overlapping copy).
// Sizes and capacities drive every branch: len <= size (with and without the NUL move), len > size with the copy ending at the string end, in-place append, and growth
// (with an old buffer and with begin = end = 0, which skips the free). Mocks: 0x005A1EF0 (memmove, __cdecl, 3 args, logs only), 0x005D6320 (alloc, RET 4, logs ECX and
// the size, returns the new-buffer block), 0x005D67F0 (copy, ECX / EDX inputs + 1 arg, RET 4, logs all, returns new block + 0..31), 0x005D6340 (free, RET 8, logs ECX and
// both args). EAX compared in full (AL = 1 over the path's value). this, str, the buffer, the string and the new block are compared.
// LIMIT: the real memmove / allocator / copy are not run (their effects on the buffers are not reproduced).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005df630.cpp"

namespace {
uint8_t* k5df630_nb;
void __cdecl k5df630_Move(uint32_t a, uint32_t b, uint32_t n) { lab::rec(0x005A1EF0, nullptr, a, b, n); }
uint32_t __fastcall k5df630_Alloc(uint32_t ecx, uint32_t, uint32_t n) { lab::rec(0x005D6320, nullptr, ecx, n); return (uint32_t)(uintptr_t)k5df630_nb; }
uint32_t __fastcall k5df630_Copy(uint32_t ecx, uint32_t edx, uint32_t a) { lab::rec(0x005D67F0, nullptr, ecx, edx, a); return (uint32_t)(uintptr_t)k5df630_nb + lab::ret32() % 32u; }
void __fastcall k5df630_Free(uint32_t ecx, uint32_t, uint32_t a, uint32_t b) { lab::rec(0x005D6340, nullptr, ecx, a, b); }
}

LAB_TEST(0x005DF630, 350, FUN_005df630) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x005DF630;
    lab::CallMocks cm;
    cm.mock(0x005A1EF0, (void*)&k5df630_Move);
    cm.mock(0x005D6320, (void*)&k5df630_Alloc);
    cm.mock(0x005D67F0, (void*)&k5df630_Copy);
    cm.mock(0x005D6340, (void*)&k5df630_Free);
    cm.sites({0x005DF686, 0x005DF6FA, 0x005DF709, 0x005DF717, 0x005DF735, 0x005DF764});
    if (!cm.ok()) c.fail("call mocks not set up");
    alignas(16) static uint8_t self[0x20], str[0x10], buf[0x80], sb[0x40], nb[0x100];
    k5df630_nb = nb;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(str, sizeof str); sc.add(buf, sizeof buf); sc.add(sb, sizeof sb); sc.add(nb, sizeof nb);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, str, sizeof str); lab::fill(c.rng, buf, sizeof buf); lab::fill(c.rng, sb, sizeof sb); lab::fill(c.rng, nb, sizeof nb);
        const uint32_t mode = c.rng.below(8);
        uint8_t* s;
        uint32_t len;
        if (mode == 0) {                                                  // source inside the buffer
            const uint32_t so = c.rng.below(0x30);
            len = c.rng.below(0x30);
            buf[so + len] = 0;
            for (uint32_t k = 0; k < len; ++k) if (buf[so + k] == 0) buf[so + k] = 1;
            s = buf + so;
        } else {
            len = c.rng.below(41);
            sb[len] = 0;
            for (uint32_t k = 0; k < len; ++k) if (sb[k] == 0) sb[k] = 0x41;
            s = sb;
        }
        lab::putp(self, 0xC, s);
        const uint32_t sel = c.rng.below(6);
        if (sel == 0 && len > 0) {                                        // empty, unallocated string: growth without a free
            lab::put32(str, 0, 0); lab::put32(str, 4, 0); lab::put32(str, 8, 1 + c.rng.below(len));
        } else {
            const uint32_t off = c.rng.below(8);
            uint32_t size = c.rng.below(24);
            if (sel == 1) size = len;                                     // len == size
            if (sel == 2 && len > 0) size = len - 1 - c.rng.below(len < 4 ? len : 4);
            const uint32_t extra = c.rng.below(0x80 - off - size);
            const uint32_t b = (uint32_t)(uintptr_t)buf + off;
            lab::put32(str, 0, b); lab::put32(str, 4, b + size); lab::put32(str, 8, b + size + extra);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, str); }, [&] { return h2::impl::FUN_005df630(self, nullptr, str); });
    }
}
