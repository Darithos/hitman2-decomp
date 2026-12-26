// Differential test: ZParticleTemplate_ctor (0x00445BF0) against the original code. Mocked direct calls: the base constructor 0x00455100 (thiscall, 3 stack args, RET 12, site 0x00445C20)
// which scribbles random data over the vtable word and the five fields the constructor clears (so a reimplementation that clears them BEFORE the base constructor fails), the template list
// lookup 0x00445D90 (cdecl, no args, site 0x00445C46: returns the mock list object), and 0x00424310 (thiscall, one stack arg, site 0x00445C5B) which, besides returning a random value,
// switches the list object's vtable pointer to a second vtable AFTER the original has read it into EBX: the original still calls slot 1 of the OLD vtable (mock id 1); a version that
// re-reads the vtable calls the other one (mock id 101) and the logs differ. g_pSysInterface is the SysIf fixture (dword +0x98 = the engine object passed as ECX to 0x00424310).
// EAX must be `this`.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZParticleTemplate_ctor.cpp"

namespace {
lab::MockVT g_vtOld, g_vtNew;
uint8_t* g_list = nullptr;
uint32_t __fastcall BaseCtor(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00455100, self, a1, a2, a3);
    lab::put32(self, 0x00, lab::ret32());
    lab::put32(self, 0xD8, lab::ret32() | 1u);
    lab::put32(self, 0x50, lab::ret32() | 1u);
    lab::put32(self, 0x44, lab::ret32() | 1u);
    lab::put32(self, 0xE8, lab::ret32() | 1u);
    lab::put32(self, 0x48, lab::ret32() | 1u);
    return lab::ret32();
}
uint32_t __cdecl FindList() { lab::rec(0x00445D90, nullptr); return (uint32_t)(uintptr_t)g_list; }
uint32_t __fastcall MakeRef(void* eng, void*, uint32_t a) {
    lab::rec(0x00424310, eng, a);
    lab::putp(g_list, 0, g_vtNew.slot);                                      // the vtable the original already holds in EBX is the OLD one
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00445BF0, 140, ZParticleTemplate_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00445BF0;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&BaseCtor);
    cm.mock(0x00445D90, (void*)&FindList);
    cm.mock(0x00424310, (void*)&MakeRef);
    cm.sites({0x00445C20, 0x00445C46, 0x00445C5B});
    if (!cm.ok()) c.fail("call mock setup failed");
    g_vtOld.set(1, (void*)&lab::MockU32<1, uint32_t>::fn);
    g_vtNew.set(1, (void*)&lab::MockU32<101, uint32_t>::fn);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t list[0x40];
    g_list = list;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::putp(list, 0, g_vtOld.slot);
        sys.fill(c.rng);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZParticleTemplate_ctor(self, nullptr, a1, a2, a3); });
    }
}
