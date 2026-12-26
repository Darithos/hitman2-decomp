// Differential test: ZLINEOBJ_vf149 (0x004C0810) against the original code. Mocks: direct cdecl calls 0x004029D0 (free, 1 arg, only when this+0x128 != 0) and 0x004DFA10 (alloc,
// 1 arg = strlen + 1, returns a pointer into test memory), virtual slot 153 (no stack arg, full random EAX = the function's EAX). The string op: `repne scasb` (length incl. NUL: 0..40)
// and the byte copy loop that copies up to and including the NUL. The allocation may be a separate buffer, the very source string, or overlap it BEHIND the source (dst < src: fine) or
// beyond its NUL (dst > src + len). A dst inside (src, src+len] makes the original loop forever (every byte it reads was just written non-zero): such a case is not testable and does not occur.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLINEOBJ_vf149.cpp"

namespace {
uint32_t g_alloc = 0;
uint32_t __cdecl FreeMock(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
uint32_t __cdecl AllocMock(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    return g_alloc;
}
} // namespace

LAB_TEST(0x004C0810, 88, ZLINEOBJ_vf149) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);                              // RET 4
    const Fn original = (Fn)0x004C0810;
    lab::MockVT vt;
    vt.set(153, (void*)&lab::MockU32<153>::fn);
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&FreeMock);
    cm.mock(0x004DFA10, (void*)&AllocMock);
    cm.sites({0x004C081E, 0x004C0838});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) static uint8_t arena[0x300];
    alignas(16) static uint8_t sep[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arena, sizeof arena);
    sc.add(sep, sizeof sep);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, sep, sizeof sep);
        if (c.rng.coin()) lab::put32(self, 0x128, 0);                                    // nothing to free
        else if (lab::get32(self, 0x128) == 0) lab::put32(self, 0x128, 0x12345678u);
        for (int k = 0; k < (int)sizeof arena; ++k) if (arena[k] == 0) arena[k] = 'q';
        uint32_t len = c.rng.u32() % 41;
        if ((i & 7) == 0) len = c.rng.u32() % 4;
        uint8_t* const str = arena + 0x100 + (c.rng.u32() & 3);
        str[len] = 0;
        uint8_t* dst;
        switch (c.rng.u32() % 5) {
        case 0: dst = sep + (c.rng.u32() & 7); break;                                    // separate buffer
        case 1: dst = str; break;                                                        // copy onto itself
        case 2: dst = str - 1 - (c.rng.u32() % 20); break;                               // behind the source: overlap, copy runs ahead of the writes
        case 3: dst = str + len + 1 + (c.rng.u32() % 20); break;                         // starts beyond the NUL
        default: dst = (len == 0) ? str + 1 + (c.rng.u32() % 8) : sep + 0x20; break;     // empty string: any overlap is fine
        }
        g_alloc = (uint32_t)(uintptr_t)dst;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, (const char*)str); }, [&] { return h2::impl::ZLINEOBJ_vf149(self, nullptr, (const char*)str); });
    }
}
