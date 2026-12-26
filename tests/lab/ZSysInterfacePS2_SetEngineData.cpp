// Differential test: ZSysInterfacePS2_SetEngineData (0x00418080) against the original code. [this+0x98] (the old engine) is null / non-null; the direct callees are mocked at their sites:
// 0x0041C050 (~ZEngineDataBase, thiscall, RET 0, at 0x00418090) and 0x004029D0 (operator delete, __cdecl, one argument, at 0x00418096). Their results are overwritten by the original
// (`mov eax,[esp+0x10]`), so plain mocks are right. The original is entered with a chosen EAX (lab::EaxThunk): the null-old path returns it. Full EAX and the block are compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/game/ZSysInterfacePS2_SetEngineData.cpp"

namespace {
uint32_t __cdecl MDelete(void* p) {                       // __cdecl, one stack argument, plain RET (the caller pops)
    lab::rec(0x004029D0, (void*)nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00418080, 60, ZSysInterfacePS2_SetEngineData) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x00418080);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0041C050, (void*)&lab::MockU32<0x0041C050>::fn);
    cm.mock(0x004029D0, (void*)&MDelete);
    cm.sites({0x00418090, 0x00418096});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t oldEngine[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(oldEngine, sizeof oldEngine);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, oldEngine, sizeof oldEngine);
        if (c.rng.below(3) == 0) lab::put32(self, 0x98, 0);
        else lab::putp(self, 0x98, oldEngine);
        void* engine = c.rng.below(6) == 0 ? nullptr : (void*)(uintptr_t)c.rng.u32();
        uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, engine); }, [&] { return h2::impl::ZSysInterfacePS2_SetEngineData(self, k, engine); });
    }
}
