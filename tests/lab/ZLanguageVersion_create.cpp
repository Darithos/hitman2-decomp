// Differential test: ZLanguageVersion_create (0x0054A790) against the original code. The allocators 0x0043EE60 (cdecl, 2 args) / 0x0043EE00 (cdecl, 1 arg) and the base constructor
// 0x0043EFB0 (thiscall, 3 stack args, RET 12) are mocked. The allocators return 0 about half of the time, otherwise a pointer into one of four mock blocks (the factory stores the
// vtable pointer 0x0065B988 at +0 of the result, so the result must be real test memory; the Scene compares the blocks afterwards). The constructor mock writes a random dword at +0
// of the object and returns a random EAX: the original stores the vtable AFTER the constructor (an earlier store would be overwritten by the mock's write) and returns the allocation
// result, not the constructor's EAX. ECX/EDX at entry are random and reach the constructor as its 2nd/3rd argument. The MSVC 6 exception frame (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLanguageVersion_create.cpp"

namespace {
alignas(16) uint8_t g_blk[4][0x60];
void* pick(uint32_t r) { return g_blk[(r >> 1) & 3]; }
uint32_t __cdecl AllocTag(uint32_t n, uint32_t tag) {
    lab::rec(0x0043EE60, nullptr, n, tag);
    const uint32_t r = lab::ret32();
    return (r & 1) ? lab::u32Of(pick(r)) : 0u;
}
uint32_t __cdecl AllocDef(uint32_t n) {
    lab::rec(0x0043EE00, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 1) ? lab::u32Of(pick(r)) : 0u;
}
uint32_t __fastcall M43EFB0(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x0043EFB0, self, a, b, d);
    lab::put32(self, 0, lab::ret32());
    lab::put32(self, 4, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0054A790, 200, ZLanguageVersion_create) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0054A790;
    lab::CallMocks cm;
    cm.mock(0x0043EE60, (void*)&AllocTag);
    cm.mock(0x0043EE00, (void*)&AllocDef);
    cm.mock(0x0043EFB0, (void*)&M43EFB0);
    cm.sites({0x0054A7B8, 0x0054A7DB, 0x0054A7FE, 0x0054A821});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::Scene sc;
    for (auto& b : g_blk) sc.add(b, sizeof b);
    for (int i = 0; i < 4000; ++i) {
        for (auto& b : g_blk) lab::fill(c.rng, b, sizeof b);
        const uint32_t e = c.rng.u32(), d = c.rng.u32(), a1 = c.rng.u32();
        const uint32_t a2 = (c.rng.u32() & 3) == 0 ? 0u : c.rng.u32();      // 0 = default allocator
        lab::Both(c, sc, c.rng.u32(), [&] { return original(e, d, a1, a2); }, [&] { return h2::impl::ZLanguageVersion_create(e, d, a1, a2); });
    }
}
