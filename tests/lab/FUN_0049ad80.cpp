// Differential test: FUN_0049ad80 (0x0049AD80), __thiscall (ECX never read), plain RET, EAX = 0. g_pSysInterface (0x006A8C64) is the lab::SysIf pointer fixture; the object at [sys+0x170C] is a
// block `L` whose vtable slot 33 (the index -> id walker) is a NAKED pass-through mock: it logs the entry EAX (sys at the first call, the 0x00424330 result afterwards) and sometimes returns it
// unchanged, so a missing EAX preload fails the log. Direct callee 0x00424330 (__thiscall on [sys+0x98], RET 4, site 0x0049ADAC) is mocked: ids 1..4 map to four engine objects (flag word at +0x44),
// other ids to one of them or to null (never null for the first id, the original dereferences it).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0049ad80.cpp"

namespace {
uint8_t g_EO[4][0x80];
void* ssf9AD80_map(uint32_t id) {
    if (id >= 1 && id <= 4) return g_EO[id - 1];
    if (id & 8) return g_EO[(id >> 4) & 3];
    return nullptr;
}
void* __fastcall ssf9AD80_Ref(void* self, void*, uint32_t id) {
    lab::rec(0x00424330, self, id);
    return ssf9AD80_map(id);
}
uint32_t __cdecl ssf9AD80_H(uint32_t eaxIn, void* self, uint32_t idx) {
    lab::rec(33, self, idx, eaxIn);
    const uint32_t r = lab::ret32();
    if (idx == 0) return (r % 4 == 0) ? 0u : 1u + (r >> 8) % 4;               // the first id is a valid object id (or 0 = empty list)
    switch (r % 6) {
        case 0: return eaxIn;
        case 1: return 0u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 3: return lab::ret32() & 0xFFFFu;
        default: return 1u + (r >> 8) % 4;
    }
}
__declspec(naked) void ssf9AD80_M33() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               call ssf9AD80_H
                                               add  esp, 12
                                               ret  4 } }
} // namespace

LAB_TEST(0x0049AD80, 114, FUN_0049ad80) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0049AD80;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&ssf9AD80_Ref);
    cm.sites({0x0049ADAC});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT lvt;
    lvt.set(33, (void*)&ssf9AD80_M33);
    alignas(16) uint8_t L[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sys.declare(sc);
    sc.add(L, sizeof L);
    for (auto& e : g_EO) sc.add(e, sizeof e);
    for (int i = 0; i < 6000; ++i) {
        sys.fill(c.rng);
        lab::fill(c.rng, L, sizeof L);
        lab::putp(L, 0, lvt.slot);
        lab::putp(sys.blk, 0x170C, L);
        for (auto& e : g_EO) lab::fill(c.rng, e, sizeof e);
        void* const ecx = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecx); }, [&] { return h2::impl::FUN_0049ad80(ecx, nullptr); });
    }
}
