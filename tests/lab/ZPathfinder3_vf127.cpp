// Differential test: ZPathfinder3_vf127 (0x0059A850) against the original code. Lab v2: both direct calls are mocked: 0x0059A870 (__thiscall, no stack args, plain RET; the real one is the
// destructor body with an SEH frame) and 0x0043EE40 (__cdecl, one stack arg, the caller pops it). Neither result may reach EAX: the original returns `this` (the full 32 bits
// are compared). Only bit 0 of the flags argument matters (`test byte ptr [esp+8],1`); the other bits and bytes are random, plus fixed flag values that set only upper bits.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZPathfinder3_vf127.cpp"

namespace {
uint32_t __fastcall MockDtorBody(void* self, void*) {
    lab::rec(0x0059A870, self);
    lab::put32(self, 0, lab::ret32());                                                // like the real one: writes the vtable pointer of the object
    return lab::ret32();
}
uint32_t __cdecl MockFree(void* p) {
    lab::rec(0x0043EE40, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0059A850, 30, ZPathfinder3_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0059A850;
    lab::g_env.log.reserve(1u << 14);                                          // pre-size the mock log: a heap growth (syscall) inside the single-stepped original can kill the lab host
    lab::CallMocks cm;
    cm.mock(0x0059A870, (void*)&MockDtorBody);
    cm.mock(0x0043EE40, (void*)&MockFree);
    cm.sites({0x0059A853, 0x0059A860});                                               // the two calls inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    static const uint32_t kFlags[] = {0u, 1u, 2u, 0x100u, 0x101u, 0xFFFFFF00u, 0xFFFFFFFFu, 0x80000001u, 0x00010000u};
    alignas(16) uint8_t obj[2][0x40];                                                 // two different `this` objects: EAX must follow the pointer
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t flags = (i & 1) ? c.rng.u32() : kFlags[c.rng.below(sizeof kFlags / sizeof kFlags[0])];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZPathfinder3_vf127(self, nullptr, flags); });
    }
}
