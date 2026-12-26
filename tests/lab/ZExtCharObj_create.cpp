// Differential test: ZExtCharObj_create (0x004C04C0) against the original code. The factory forwards the caller's ECX/EDX and its first stack argument to the constructor 0x004BB050; the allocator
// (0x0043EE60 with a tag / 0x0043EE00 without, both cdecl) is mocked to return NULL (the failure path: EAX = 0) or one of two test blocks. Constructor mock: thiscall, three arguments
// (a1, ecx, edx) logged, scripted result, writes the first two dwords of the new object (the vtable store of the derived class must come after the base constructor).
// The MSVC 6 exception frame of the original is not reproduced. The original is called as __fastcall(ecx, edx, a1, a2) (RET 8).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZExtCharObj_create.cpp"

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
    lab::rec(0x004BB050, self, a, b, d);
    lab::put32(self, 0, lab::ret32());                          // the constructor writes the first dwords; the derived vtable store must come AFTER it
    lab::put32(self, 4, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C04C0, 206, ZExtCharObj_create) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C04C0;
    lab::CallMocks cm;
    cm.mock(0x0043EE60, (void*)&MAllocTag);
    cm.mock(0x0043EE00, (void*)&MAlloc);
    cm.mock(0x004BB050, (void*)&MCtor);
    cm.sites({0x004C04EB, 0x004C0534, 0x004C050E, 0x004C0557});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecx, edx, a1, a2); }, [&] { return h2::impl::ZExtCharObj_create(ecx, edx, a1, a2); });
    }
}
