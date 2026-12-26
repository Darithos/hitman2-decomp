// Differential test: ZExplosive_create (0x005059A0) against the original code. The factory forwards the caller's ECX/EDX and its first stack argument to the constructor 0x00504220; the allocator
// (0x0043EE60 with a tag / 0x0043EE00 without, both cdecl) is mocked to return NULL (the failure path: EAX = 0) or one of two test blocks. Constructor mock: thiscall, three arguments
// (a1, ecx, edx) logged, scripted result (this is the EAX of the function).
// The MSVC 6 exception frame of the original is not reproduced. The original is called as __fastcall(ecx, edx, a1, a2) (RET 8).
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZExplosive_create.cpp"

namespace {
uint32_t __cdecl MAllocTag(uint32_t size, uint32_t tag) {
    lab::rec(0x0043EE60, nullptr, size, tag);
    return lab::u32Of(lab::retPtr());
}
uint32_t __cdecl MAlloc(uint32_t size) {
    lab::rec(0x0043EE00, nullptr, size);
    return lab::u32Of(lab::retPtr());
}
uint32_t __fastcall MCtor(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x00504220, self, a, b, d);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005059A0, 176, ZExplosive_create) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005059A0;
    lab::CallMocks cm;
    cm.mock(0x0043EE60, (void*)&MAllocTag);
    cm.mock(0x0043EE00, (void*)&MAlloc);
    cm.mock(0x00504220, (void*)&MCtor);
    cm.sites({0x005059C7, 0x00505A02, 0x005059E8, 0x00505A23});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t blk[2][0x140];
    lab::Scene sc;
    sc.add(blk[0], sizeof blk[0]);
    sc.add(blk[1], sizeof blk[1]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, blk[0], sizeof blk[0]);
        lab::fill(c.rng, blk[1], sizeof blk[1]);
        lab::g_retPtrs = {nullptr, blk[0], blk[1]};
        const uint32_t ecx = c.rng.u32(), edx = c.rng.u32(), a1 = c.rng.u32();
        const uint32_t a2 = (c.rng.u32() & 1) ? c.rng.u32() | 1u : 0u;         // 0 = untagged allocator, else tag
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecx, edx, a1, a2); }, [&] { return h2::impl::ZExplosive_create(ecx, edx, a1, a2); });
    }
}
