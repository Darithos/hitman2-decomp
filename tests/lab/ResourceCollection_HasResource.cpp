// Differential test: ResourceCollection_HasResource (0x0042A990, RET 4): null table at +4 -> EAX = 0 (no call); otherwise 0x0042A870(name, table) (__thiscall, two stack arguments, RET 8;
// mocked at its site 0x0042A9A2, the log records ECX = this and both arguments) and EAX = (r & 0xFFFFFF00) | (r != 0), compared in full. The mock returns 0 about half of the time.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ResourceCollection_HasResource.cpp"

LAB_TEST(0x0042A990, 31, ResourceCollection_HasResource) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x0042A990;
    lab::CallMocks cm;
    cm.mock(0x0042A870, (void*)&lab::MockZ<0x0042A870, const char*, uint32_t>::fn);
    cm.sites({0x0042A9A2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 4, 0);
        const char* name = reinterpret_cast<const char*>(c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name); }, [&] { return h2::impl::ResourceCollection_HasResource(self, nullptr, name); });
    }
}
