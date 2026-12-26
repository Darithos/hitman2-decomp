// Differential test: CDoorBase_dtor_CDoorBase (0x004CD5E0, scalar deleting destructor) against the original code. Both callees are mocked: 0x004CD600 (__thiscall, no stack argument, ECX logged)
// and 0x004029D0 (operator delete, __cdecl, one argument logged). The flag bit 0 is driven both ways (and bit 8 alone: only a byte test is made); EAX = this is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CDoorBase_dtor_CDoorBase.cpp"

namespace {
uint32_t __cdecl CDoorBase_dtor_Delete(void* p) {          // plain RET: the original does `add esp,4` itself
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004CD5E0, 30, CDoorBase_dtor_CDoorBase) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004CD5E0;
    lab::CallMocks cm;
    cm.mock(0x004CD600, (void*)&lab::MockU32<0x004CD600>::fn);
    cm.mock(0x004029D0, (void*)&CDoorBase_dtor_Delete);
    cm.sites({0x004CD5E3, 0x004CD5F0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        uint32_t flags = c.rng.u32();
        switch (i & 7) {
            case 0: flags = 0; break;
            case 1: flags = 1; break;
            case 2: flags = 0xFFFFFFFEu; break;
            case 3: flags = 0xFFFFFFFFu; break;
            case 4: flags = 0x00000100u; break;
            case 5: flags = 0x00000101u; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::CDoorBase_dtor_CDoorBase(self, nullptr, flags); });
    }
}
