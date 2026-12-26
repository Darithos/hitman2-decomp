// Differential test: ZEngineDataBase_ConnectGates (0x0041CE80) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h); sys->0x98 (the engine block) holds at
// +0xAD8 a collection object `col` (vtable slot 21 = "next node", +8 = the first node). Nodes are mock blocks whose +0x54 points at a mock sub-object (vtable slot 129).
// Direct call 0x005BDB40 (AL result) is mocked. The result of slot 21 reaches EAX: its naked mock logs (entry EAX - &slot) and returns it plus a scripted value or an AL-only value
// (the original's EAX at the call is the ADDRESS of its stack slot, which differs between the two runs, so the mock turns it into a delta: the reimplementation must preload EAX = &slot).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_ConnectGates.cpp"

namespace {
uint8_t* g_nodes[4];
uint32_t __cdecl H21(void* ecxv, uint32_t eaxIn, uint32_t* out) {
    lab::rec(21, ecxv, *out);
    const uint32_t r = lab::ret32();
    *out = (r % 4 == 0) ? 0u : (uint32_t)(uintptr_t)g_nodes[(r >> 8) % 4];      // the next node (the chain ends with probability 1/4 per step)
    const uint32_t delta = eaxIn - (uint32_t)(uintptr_t)out;                    // 0 when the caller preloaded EAX = &slot
    lab::g_env.log.push_back(delta);
    const uint32_t r2 = lab::ret32();
    if (r2 & 1) return delta + lab::ret32();                                    // "returns without writing EAX"
    if (r2 & 2) return (delta & 0xFFFFFF00u) | (lab::ret32() & 0xFF);           // writes only AL
    return lab::ret32();
}
__declspec(naked) void M21() {                                                  // __thiscall(ecx, 1 stack arg), RET 4: H21(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H21
        add  esp, 12
        ret  4
    }
}
}

LAB_TEST(0x0041CE80, 98, ZEngineDataBase_ConnectGates) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041CE80;
    lab::CallMocks cm;
    cm.mock(0x005BDB40, (void*)&lab::MockBool<0x005BDB40, uint32_t>::fn);
    cm.sites({0x0041CEA5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtCol, vtSub;
    vtCol.set(21, (void*)&M21);
    vtSub.set(129, (void*)&lab::MockU32<129>::fn);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t col[0x100];
    alignas(16) uint8_t nodes[4][0x80];
    alignas(16) uint8_t subs[4][0x40];
    for (int k = 0; k < 4; ++k) g_nodes[k] = nodes[k];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(col, sizeof col);
    sc.add(nodes, sizeof nodes);
    sc.add(subs, sizeof subs);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, col, sizeof col);
        lab::fill(c.rng, nodes, sizeof nodes);
        lab::fill(c.rng, subs, sizeof subs);
        lab::putp(col, 0, vtCol.slot);
        for (int k = 0; k < 4; ++k) {
            lab::putp(subs[k], 0, vtSub.slot);
            lab::putp(nodes[k], 0x54, subs[c.rng.below(4)]);
        }
        const uint32_t first = c.rng.below(5);                                  // 4 = no node at all
        lab::putp(col, 0x08, first < 4 ? (void*)nodes[first] : nullptr);
        sys.fill(c.rng);
        lab::putp(sys.engine, 0xAD8, col);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_ConnectGates(self, nullptr); });
    }
}
