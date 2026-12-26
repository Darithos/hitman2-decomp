// Differential test: FUN_005c1b20 (0x005C1B20, __thiscall (a, b, c, d), RET 0x10; EAX = the allocator's result) against the original code.
//  * allocator = g_pAlloc 0x006A8C58 (read through the .rdata constant 0x006643CC): a mock object whose slot 1 (`call [vtable+4]`, RET 4, ECX = the object, EAX = the entry value) is a naked mock;
//    with a null allocator the cdecl fallback 0x005A0D7B (site 0x005C1B68, mocked) is used.
//  * both mocks return a pointer into the test block `wbuf` when this->8 (the word count b) > 0 (the loop then writes b words there), otherwise (loop skipped) their entry EAX / a random value:
//    that drives the callee-EAX preload (a missing preload returns the compiler's EAX instead of n).
//  * b in {-3..100, random}; the loop count is capped at 100 words.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005c1b20.cpp"

namespace {
uint8_t* g_wbuf_1b20 = nullptr;
int32_t g_cnt_1b20 = 0;
uint32_t __cdecl H1b20(uint32_t eaxIn, void* ecxIn, uint32_t n) {
    lab::rec(0x5C1B21u, ecxIn, n, eaxIn);
    const uint32_t r = lab::ret32();
    if (g_cnt_1b20 > 0) return (uint32_t)(uintptr_t)g_wbuf_1b20;
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M1b20() {     // __thiscall, 1 stack arg, RET 4, EAX = entry value
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call H1b20
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl M1b20Malloc(uint32_t n) {
    lab::rec(0x005A0D7Bu, nullptr, n);
    const uint32_t r = lab::ret32();
    if (g_cnt_1b20 > 0) return (uint32_t)(uintptr_t)g_wbuf_1b20;
    return r;
}
} // namespace

LAB_TEST(0x005C1B20, 113, FUN_005c1b20) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005C1B20;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&M1b20Malloc);
    cm.sites({0x005C1B68});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t alloc[0x40];
    alignas(16) uint8_t wbuf[0x240];
    g_wbuf_1b20 = wbuf;
    lab::MockVT avt;
    avt.set(1, (void*)&M1b20);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(wbuf, sizeof wbuf);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::fill(c.rng, wbuf, sizeof wbuf);
        lab::putp(alloc, 0, avt.slot);
        if (c.rng.below(3) != 0) sc.globalPtr(0x006A8C58, alloc, sizeof alloc); else sc.globalPtr(0x006A8C58, nullptr, 0);
        const uint32_t sel = c.rng.below(6);
        const int32_t b = sel == 0 ? (int32_t)c.rng.u32() : sel == 1 ? -(int32_t)c.rng.below(4) : sel == 2 ? 0 : sel == 3 ? 1 : (int32_t)c.rng.below(101);
        g_cnt_1b20 = b > 100 ? 0 : b;
        if (sel == 0) g_cnt_1b20 = b > 0 ? 0 : b;      // a huge positive count would run the loop: not drivable
        const uint32_t a = c.rng.u32(), cc = c.rng.u32(), d = c.rng.u32();
        const bool run = b > 0 && b <= 100;
        if (b > 0 && !run) continue;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, (uint32_t)b, cc, d); }, [&] { return h2::impl::FUN_005c1b20(self, nullptr, a, (uint32_t)b, cc, d); });
    }
}
