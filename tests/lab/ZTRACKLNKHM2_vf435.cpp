// Differential test: ZTRACKLNKHM2_vf435 (0x0050CD10) against the original code. Global fixture: 0x006A8C64 (lab::SysIf). 0x00424330 is mocked (always one of two mock objects: used unchecked).
// The objects' vf130 (NO stack argument, RET 0) is a naked EAX pass-through that sometimes returns its entry EAX (= the object) unchanged / writes only AL. A zero reference returns 0xFFFFFFFF.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf435.cpp"

namespace {
uint32_t Out(uint32_t eaxIn) {
    switch (lab::ret32() % 6) {
        case 0: return eaxIn;
        case 1: return eaxIn & 0xFFFFFF00u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (1u + lab::ret32() % 255u);
        case 3: return 0u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl HV0(void* ecxv, uint32_t eaxIn, uint32_t /*edxIn*/, uint32_t id) {
    lab::rec(id, ecxv);
    return Out(eaxIn);
}
__declspec(naked) void M130() { __asm { push 130
                                       push edx
                                       push eax
                                       push ecx
                                       call HV0
                                       add  esp, 16
                                       ret } }
} // namespace

LAB_TEST(0x0050CD10, 44, ZTRACKLNKHM2_vf435) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0050CD10;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x0050CD24});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t objA[0x80];
    alignas(16) uint8_t objB[0x80];
    lab::MockVT vt;
    vt.set(130, (void*)&M130);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    lab::g_retPtrs = {objA, objB};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        lab::putp(objA, 0, vt.slot);
        lab::putp(objB, 0, vt.slot);
        const uint32_t a = c.rng.below(4) == 0 ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZTRACKLNKHM2_vf435(self, nullptr, a); });
    }
    lab::g_retPtrs.clear();
}
