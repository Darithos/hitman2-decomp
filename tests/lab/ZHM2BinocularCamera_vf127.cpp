// Differential test: ZHM2BinocularCamera_vf127 (0x004EED90) against the original code. Lab v2: both direct calls are mocked: 0x004F3410 (__thiscall, no stack args, plain RET; a
// `jmp 0x004300E0` thunk) and 0x0043EE40 (__cdecl, one stack arg, the caller pops it). Neither result may reach EAX: the original returns `this` (the full 32 bits are compared).
// Only bit 0 of the flags argument matters (`test byte ptr [esp+8],1`); the other bits and bytes are random.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2BinocularCamera_vf127.cpp"

namespace {
uint32_t __fastcall MockDtorBody(void* self, void*) {
    lab::rec(0x004F3410, self);
    lab::put32(self, 0, lab::ret32());                                                // like the real one: writes the vtable pointer of the object
    return lab::ret32();
}
uint32_t __cdecl MockFree(void* p) {
    lab::rec(0x0043EE40, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004EED90, 30, ZHM2BinocularCamera_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004EED90;
    lab::CallMocks cm;
    cm.mock(0x004F3410, (void*)&MockDtorBody);
    cm.mock(0x0043EE40, (void*)&MockFree);
    cm.sites({0x004EED93, 0x004EEDA0});                                               // the two calls inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x40];
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    static const uint32_t special[] = {0u, 1u, 2u, 3u, 0xFFFFFFFEu, 0xFFFFFFFFu, 0x100u, 0x101u, 0x80000000u, 0x80000001u};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self[0], sizeof self[0]);
        lab::fill(c.rng, self[1], sizeof self[1]);
        void* const obj = self[c.rng.u32() & 1];
        const uint32_t flags = (i % 3 == 0) ? special[c.rng.below(sizeof special / sizeof special[0])] : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, flags); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZHM2BinocularCamera_vf127(obj, nullptr, flags); });
    }
}
