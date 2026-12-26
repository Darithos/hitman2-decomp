// Differential test: FUN_00549e50 (0x00549E50) against the original code. Global fixture: g_pSysInterface (0x006A8C64, pointer) via lab/sysif.h. The direct call 0x00424330 (GeomRefToPtr,
// __thiscall, one stack argument, full EAX) is mocked and returns null or one of two geom objects (mock vtables); their slot 187 (0x2EC) is a NAKED mock that logs ECX and its entry EAX
// (= the geom pointer) and returns that EAX unchanged / with only AL replaced / random, with 1 and 0 forced often so the `== 1` result is driven both ways; full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00549e50.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 7) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        case 3: return 1u;
        case 4: return 0u;
        case 5: return (lab::ret32() & 0xFFFFFF00u) | 1u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H0(uint32_t slot, uint32_t eaxIn, void* self) {
    lab::rec(slot, self, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M187() {         // __thiscall, no stack argument
    __asm {
        push ecx
        push eax
        push 187
        call H0
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x00549E50, 53, FUN_00549e50) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00549E50;
    lab::MockVT gvt;
    gvt.set(187, (void*)&M187);
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x00549E63});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t ref[8];
    alignas(16) uint8_t geoms[2][0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ref, sizeof ref);
    sc.add(geoms, sizeof geoms);
    sys.declare(sc);
    lab::g_retPtrs = {nullptr, geoms[0], geoms[1], geoms[0]};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ref, sizeof ref);
        lab::fill(c.rng, geoms, sizeof geoms);
        for (auto& g : geoms) lab::putp(g, 0, gvt.slot);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref); }, [&] { return h2::impl::FUN_00549e50(self, nullptr, ref); });
    }
    lab::g_retPtrs.clear();
}
