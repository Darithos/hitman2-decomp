// Differential test: ZWINOBJSPRITEHOLDER_vf026 (0x005AE660) against the original code (allocate + 0x22-fill, or return this+0x1C).
//  * this->0x04 is zero a quarter of the time (returns this+0x1C);
//  * the allocator global 0x006A8C58 (through the .rdata constant 0x006643CC) is a pointer fixture, null a third of the time (cdecl malloc 0x005A0D7B, size masked);
//  * the allocation mocks return the scratch block and rewrite this->0x10 (a small count) half of the time, so the RE-READ after the call is observable; a huge count is
//    used so that the 0x1FFFFFFF mask changes the logged size.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf026.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_buf = nullptr;
uint32_t __cdecl HAlloc(void* ecxv, uint32_t n) {
    lab::rec(0xA1u, ecxv, n);
    const uint32_t r = lab::ret32();
    if ((r & 1) || lab::get32(g_self, 0x10) >= 0x08000000u) lab::put32(g_self, 0x10, (r >> 8) % 17u);
    return (uint32_t)(uintptr_t)g_buf;
}
__declspec(naked) void MAlloc() {           // allocator slot 1: __thiscall, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        call HAlloc
        add  esp, 8
        ret  4
    }
}
uint32_t __cdecl HMalloc(uint32_t n) {
    lab::rec(0x005A0D7B, nullptr, n);
    const uint32_t r = lab::ret32();
    if ((r & 1) || lab::get32(g_self, 0x10) >= 0x08000000u) lab::put32(g_self, 0x10, (r >> 8) % 17u);
    return (uint32_t)(uintptr_t)g_buf;
}
__declspec(naked) void MMalloc() {          // __cdecl, one stack argument
    __asm {
        push dword ptr [esp + 4]
        call HMalloc
        add  esp, 4
        ret
    }
}
} // namespace

LAB_TEST(0x005AE660, 98, ZWINOBJSPRITEHOLDER_vf026) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005AE660;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&MMalloc);
    cm.sites({0x005AE693});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT avt;
    avt.set(1, (void*)&MAlloc);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t buf[0x100];
    alignas(16) uint8_t alloc[0x40];
    g_self = self;
    g_buf = buf;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    sc.add(alloc, sizeof alloc);
    sc.globalPtr(0x006A8C58, alloc, 0);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, avt.slot);
        sc.globalPtr(0x006A8C58, c.rng.below(3) == 0 ? nullptr : alloc, 0);
        if (c.rng.below(4) == 0) lab::put32(self, 4, 0);
        else if (lab::get32(self, 4) == 0) lab::put32(self, 4, 1);
        const uint32_t k = c.rng.below(4);
        uint32_t cnt;
        if (k == 0) cnt = 0x08000000u + c.rng.below(0x1000);     // size >= 0x20000000: the malloc mask matters; the mock rewrites the count
        else cnt = c.rng.below(17);
        lab::put32(self, 0x10, cnt);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf026(self, nullptr); });
    }
}
