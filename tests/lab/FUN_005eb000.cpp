// Differential test: FUN_005eb000 (0x005EB000, scalar deleting destructor, RET 4) against the original code. Both callees are mocked: 0x005EB020 (the destructor body, __thiscall, no
// stack argument; logs ECX) and 0x005F4400 (the delete helper, __cdecl, one argument; logs it). EAX = this is compared in full; the flag byte's bit 0 is driven both ways (other bits random).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005eb000.cpp"

namespace {
uint32_t __cdecl MDelete(void* p) {
    lab::rec(0x005F4400, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005EB000, 30, FUN_005eb000) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005EB000;
    lab::CallMocks cm;
    cm.mock(0x005EB020, (void*)&lab::MockU32<0x005EB020>::fn);
    cm.mock(0x005F4400, (void*)&MDelete);
    cm.sites({0x005EB003, 0x005EB010});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_005eb000(self, nullptr, flags); });
    }
}
