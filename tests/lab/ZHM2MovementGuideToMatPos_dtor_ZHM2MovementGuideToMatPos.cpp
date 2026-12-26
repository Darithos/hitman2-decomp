// Differential test: ZHM2MovementGuideToMatPos_dtor_ZHM2MovementGuideToMatPos (0x0052B930, scalar deleting destructor) against the original code. Both callees are mocked: 0x0052B950
// (__thiscall, no stack argument; the call log records ECX) and 0x004029D0 (operator_delete, __cdecl, one argument; the mock logs it). EAX = this is compared in full; the flag bit 0 is driven both ways.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2MovementGuideToMatPos_dtor_ZHM2MovementGuideToMatPos.cpp"

namespace {
void __cdecl MDelete(void* p) { lab::rec(0x004029D0, nullptr, p); }
} // namespace

LAB_TEST(0x0052B930, 30, ZHM2MovementGuideToMatPos_dtor_ZHM2MovementGuideToMatPos) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0052B930;
    lab::CallMocks cm;
    cm.mock(0x0052B950, (void*)&lab::MockU32<0x0052B950>::fn);          // __thiscall, plain RET
    cm.mock(0x004029D0, (void*)&MDelete);                               // __cdecl
    cm.sites({0x0052B933, 0x0052B940});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZHM2MovementGuideToMatPos_dtor_ZHM2MovementGuideToMatPos(self, nullptr, flags); });
    }
}
