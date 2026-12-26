// Differential test: FUN_005e5ae0 (0x005E5AE0, __thiscall(const char* s), RET 4, string assign from a C string) against the original code. this = {+0 begin, +4 end,
// +8 capacity end} over a 0x80-byte buffer block; s is a NUL-terminated string in its own block (length 0..40) or, 1 case in 8, inside the buffer (overlapping copy).
// Sizes and capacities are chosen to drive every branch: len <= size (with and without the NUL move), len > size with the copy ending at the string end, in-place
// append, and growth (with an old buffer and with begin = end = 0, which skips the free). Mocks: 0x005A1EF0 (memmove, __cdecl, 3 args, logs only),
// 0x005D6320 (alloc, RET 4, logs ECX and the size, returns the new-buffer block), 0x005D67F0 (copy, ECX/EDX inputs + 1 arg, RET 4, logs all, returns
// new block + 0..31), 0x005D6340 (free, RET 8, logs ECX and both args). EAX = this (full); this, the buffer, the string and the new block are compared.
// LIMIT: the real memmove / allocator / copy are not run (their effects on the buffers are not reproduced).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e5ae0.cpp"

namespace {
uint8_t* k5e5ae0_nb;
void __cdecl k5e5ae0_Move(uint32_t a, uint32_t b, uint32_t n) { lab::rec(0x005A1EF0, nullptr, a, b, n); }
uint32_t __fastcall k5e5ae0_Alloc(uint32_t ecx, uint32_t, uint32_t n) { lab::rec(0x005D6320, nullptr, ecx, n); return (uint32_t)(uintptr_t)k5e5ae0_nb; }
uint32_t __fastcall k5e5ae0_Copy(uint32_t ecx, uint32_t edx, uint32_t a) { lab::rec(0x005D67F0, nullptr, ecx, edx, a); return (uint32_t)(uintptr_t)k5e5ae0_nb + lab::ret32() % 32u; }
void __fastcall k5e5ae0_Free(uint32_t ecx, uint32_t, uint32_t a, uint32_t b) { lab::rec(0x005D6340, nullptr, ecx, a, b); }
}

LAB_TEST(0x005E5AE0, 349, FUN_005e5ae0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, const char*);
    const Fn original = (Fn)0x005E5AE0;
    lab::CallMocks cm;
    cm.mock(0x005A1EF0, (void*)&k5e5ae0_Move);
    cm.mock(0x005D6320, (void*)&k5e5ae0_Alloc);
    cm.mock(0x005D67F0, (void*)&k5e5ae0_Copy);
    cm.mock(0x005D6340, (void*)&k5e5ae0_Free);
    cm.sites({0x005E5B35, 0x005E5BA9, 0x005E5BB8, 0x005E5BC6, 0x005E5BE4, 0x005E5C13});
    if (!cm.ok()) c.fail("call mocks not set up");
    alignas(16) static uint8_t self[0x10], buf[0x80], str[0x40], nb[0x100];
    k5e5ae0_nb = nb;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(buf, sizeof buf); sc.add(str, sizeof str); sc.add(nb, sizeof nb);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, buf, sizeof buf); lab::fill(c.rng, str, sizeof str); lab::fill(c.rng, nb, sizeof nb);
        const uint32_t mode = c.rng.below(8);
        const char* s;
        uint32_t len;
        if (mode == 0) {                                                  // source inside the buffer
            const uint32_t so = c.rng.below(0x30);
            len = c.rng.below(0x30);
            buf[so + len] = 0;
            for (uint32_t k = 0; k < len; ++k) if (buf[so + k] == 0) buf[so + k] = 1;
            s = (const char*)buf + so;
        } else {
            len = c.rng.below(41);
            str[len] = 0;
            for (uint32_t k = 0; k < len; ++k) if (str[k] == 0) str[k] = 0x41;
            s = (const char*)str;
        }
        const uint32_t sel = c.rng.below(6);
        if (sel == 0 && len > 0) {                                        // empty, unallocated string: growth without a free
            lab::put32(self, 0, 0); lab::put32(self, 4, 0); lab::put32(self, 8, 1 + c.rng.below(len));
        } else {
            const uint32_t off = c.rng.below(8);
            uint32_t size = c.rng.below(24);
            if (sel == 1) size = len;                                     // len == size
            if (sel == 2 && len > 0) size = len - 1 - c.rng.below(len < 4 ? len : 4);
            const uint32_t extra = c.rng.below(0x80 - off - size);
            const uint32_t b = (uint32_t)(uintptr_t)buf + off;
            lab::put32(self, 0, b); lab::put32(self, 4, b + size); lab::put32(self, 8, b + size + extra);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, s); }, [&] { return h2::impl::FUN_005e5ae0(self, nullptr, s); });
    }
}
