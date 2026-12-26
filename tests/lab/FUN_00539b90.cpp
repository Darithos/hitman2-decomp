// Differential test: FUN_00539b90 (0x00539B90) against the original code. __thiscall, no stack argument, plain RET; EAX = the full result of the last 0x00424310 call, or 0.
// Mocked: 0x00424330 __thiscall(engine = [g+0x98], ref) RET 4 (site 00539BA1): returns the fake object or null; 0x00424310 __thiscall(engine, value) RET 4 (sites 00539BD6, 00539BF5): returns
// 0 about half the time, else a random full value; the object's virtual slots 115 (one stack argument, popped by it; AL tested), 309 and 308 (no stack argument) are NAKED pass-throughs that
// return their entry EAX unchanged / with only AL replaced / random / zero: the original enters them with EAX = the lookup result (115), the vtable pointer (309) and the failed 0x00424310
// result 0 (308), so the reimplementation's preload thunks are proven by the compare. Global g_pSysInterface (0x006A8C64) is the lab::SysIf fixture.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00539b90.cpp"

namespace {
alignas(16) uint8_t g_o539[0x40];
bool g_null539 = false;
void* __fastcall M539_lookup(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    (void)lab::ret32();
    return g_null539 ? nullptr : static_cast<void*>(g_o539);
}
uint32_t __fastcall M539_conv(void* self, void*, uint32_t v) {
    lab::rec(0x00424310, self, v);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : lab::ret32();
}
uint32_t M539_pick(uint32_t eaxIn) {
    switch (lab::ret32() % 5) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32();
        case 3: return 0u;
        default: return lab::ret32() & 0xFFFFFF00u;
    }
}
uint32_t __cdecl M539_H115(uint32_t eaxIn, void* ecxIn, uint32_t a) { lab::rec(115, ecxIn, a); return M539_pick(eaxIn); }
uint32_t __cdecl M539_H309(uint32_t eaxIn, void* ecxIn) { lab::rec(309, ecxIn); return M539_pick(eaxIn); }
uint32_t __cdecl M539_H308(uint32_t eaxIn, void* ecxIn) { lab::rec(308, ecxIn); return M539_pick(eaxIn); }
__declspec(naked) void M539_V115() { __asm { push dword ptr [esp + 4]
                                             push ecx
                                             push eax
                                             call M539_H115
                                             add  esp, 12
                                             ret  4 } }
__declspec(naked) void M539_V309() { __asm { push ecx
                                             push eax
                                             call M539_H309
                                             add  esp, 8
                                             ret } }
__declspec(naked) void M539_V308() { __asm { push ecx
                                             push eax
                                             call M539_H308
                                             add  esp, 8
                                             ret } }
} // namespace

LAB_TEST(0x00539B90, 114, FUN_00539b90) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00539B90;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M539_lookup);
    cm.mock(0x00424310, (void*)&M539_conv);
    cm.sites({0x00539BA1, 0x00539BD6, 0x00539BF5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(115, (void*)&M539_V115);
    vt.set(309, (void*)&M539_V309);
    vt.set(308, (void*)&M539_V308);
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_o539, sizeof g_o539);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_o539, sizeof g_o539);
        lab::putp(g_o539, 0, vt.slot);
        sys.fill(c.rng);
        g_null539 = (i % 7) == 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00539b90(self, nullptr); });
    }
}
