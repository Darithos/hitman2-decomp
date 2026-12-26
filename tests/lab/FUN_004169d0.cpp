// Differential test: FUN_004169d0 (0x004169D0) against the original code: scalar-deleting destructor shape. 0x004169F0 (__thiscall, no stack args) and 0x004029D0 (__cdecl, one
// argument, the caller pops) are mocked at their call sites; EAX must be `this` on both flag values (the free result is overwritten by `mov eax,esi`).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004169d0.cpp"

namespace {
uint32_t __cdecl MFree(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004169D0, 30, FUN_004169d0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004169D0;
    lab::CallMocks cm;
    cm.mock(0x004169F0, (void*)&lab::MockU32<0x004169F0>::fn);
    cm.mock(0x004029D0, (void*)&MFree);
    cm.sites({0x004169D3, 0x004169E0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t flags = c.rng.u32();
        if ((i & 3) == 0) flags &= ~1u;           // bit 0 clear, other bits set
        if ((i & 3) == 1) flags |= 1u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_004169d0(self, nullptr, flags); });
    }
}
