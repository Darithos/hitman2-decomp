// Differential test: ZOffsetAlloc_ZOffsetAlloc (0x005B0570) against the original code. thiscall, three stack arguments (a1, a2, a3), RET 12; EAX = this. Mocks: the allocator (global 0x006A8C58
// through the .rdata constant 0x006643CC) slot 1 (one stack argument, RET 4) or, when that global is null, the CRT alloc 0x005A0D7B (cdecl, 1 argument, site 0x005B059F); both return a scripted
// buffer. The handler global 0x006A8C88 (through the constant 0x006643D4) holds a mock handler (plain call, no arguments, site: `call eax` at 0x005B05C8) called when a2 <= a1 (unsigned).
// The null-handler INT3 path is not driven.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZOffsetAlloc_ZOffsetAlloc.cpp"

namespace {
alignas(16) uint8_t sth_oa_buf[0x40];
uint32_t __cdecl sth_oa_Crt(uint32_t size) {
    lab::rec(0x005A0D7Bu, nullptr, size);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sth_oa_buf));
}
uint32_t __fastcall sth_oa_Slot1(void* self, void*, uint32_t size) {
    lab::rec(1, self, size);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sth_oa_buf));
}
void __cdecl sth_oa_Handler() { lab::rec(0xCB000002u, nullptr); }
} // namespace

LAB_TEST(0x005B0570, 121, ZOffsetAlloc_ZOffsetAlloc) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B0570;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&sth_oa_Crt);
    cm.sites({0x005B059F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT avt;
    avt.set(1, (void*)&sth_oa_Slot1);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t alloc[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sth_oa_buf, sizeof sth_oa_buf);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::fill(c.rng, sth_oa_buf, sizeof sth_oa_buf);
        lab::putp(alloc, 0, avt.slot);
        if (c.rng.coin()) sc.globalPtr(0x006A8C58, alloc, sizeof alloc); else sc.globalPtr(0x006A8C58, nullptr, 0);
        sc.setG<uint32_t>(0x006A8C88, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&sth_oa_Handler)));
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = (c.rng.below(3) == 0) ? a1 : (c.rng.below(2) ? a1 + 1u + c.rng.below(100) : a1 - c.rng.below(100));   // above / equal / below (unsigned)
        const uint32_t a3 = c.rng.u32();                                                    // size = a3 << 3 (the CRT path masks it)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZOffsetAlloc_ZOffsetAlloc(self, nullptr, a1, a2, a3); });
    }
}
