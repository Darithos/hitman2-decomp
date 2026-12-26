// Differential test: ZBloodSplatters_vf127 (0x0044D780) against the original code. Lab v2: both direct calls are mocked: 0x0044D7A0 (__thiscall, no stack args, plain RET; in the exe a
// `mov [ecx],0x645448 ; jmp 0x0044C020` stub) and 0x0043EE40 (__cdecl, one stack arg, the caller pops it). Neither result may reach EAX: the original returns `this` (the full 32 bits are
// compared). Only bit 0 of the flags argument matters (`test byte ptr [esp+8],1`); the other bits and bytes are random, plus fixed flag values that set only upper bits.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBloodSplatters_vf127.cpp"

namespace {
uint32_t __fastcall MockDtorBody(void* self, void*) {
    lab::rec(0x0044D7A0, self);
    lab::put32(self, 0, lab::ret32());                                                // like the real one: writes the vtable pointer of the object
    return lab::ret32();
}
uint32_t __cdecl MockFree(void* p) {
    lab::rec(0x0043EE40, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0044D780, 30, ZBloodSplatters_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0044D780;
    lab::CallMocks cm;
    cm.mock(0x0044D7A0, (void*)&MockDtorBody);
    cm.mock(0x0043EE40, (void*)&MockFree);
    cm.sites({0x0044D783, 0x0044D790});                                               // the two calls inside the original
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZBloodSplatters_vf127(self, nullptr, flags); });
    }
}
