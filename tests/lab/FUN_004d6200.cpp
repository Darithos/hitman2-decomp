// Differential test: FUN_004d6200 (0x004D6200; thiscall, two stack arguments (a word id + an unused dword), RET 8) against the original. Global fixture: g_pSysInterface (lab::SysIf).
// Direct callees mocked (all __thiscall): 0x004D5D30 (ECX = this, one argument = the state byte, RET 4), 0x004D6310 and 0x004D6350 (ECX = this, RET 0), 0x00424330 (ECX = engine object, one argument, RET 4;
// returns the geom object or 0). The object at [this+0x6E] has a mock vtable whose slot 72 ([[o]+0x120], THREE stack arguments: geom, word, byte) logs them. The callees sometimes rewrite the state byte,
// the [+0x8D] flag and the ids (the original reads each field right before its use). The id argument equals each of the three ids in turn, or none (high 16 bits random: only the word is compared).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004d6200.cpp"

namespace {
alignas(16) uint8_t g_self_4d6200[0xA0];
alignas(16) uint8_t g_obj_4d6200[0x20], g_geom_4d6200[0x20];
bool g_scribble_4d6200 = false;
void scribble() {
    if (!g_scribble_4d6200) return;
    const uint32_t r = lab::ret32();
    switch (r & 7) {
        case 0: g_self_4d6200[0x76] = (uint8_t)(r >> 8); break;
        case 1: g_self_4d6200[0x8D] = (uint8_t)((r >> 8) & 1); break;
        case 2: lab::put32(g_self_4d6200, 0x7B, lab::get32(g_self_4d6200, 0x7B) ^ (r >> 8)); break;
        default: break;
    }
}
uint32_t __fastcall M5D30_4d6200(void* self, void*, uint32_t st) { lab::rec(0x004D5D30, self, st); scribble(); return lab::ret32(); }
uint32_t __fastcall M6310_4d6200(void* self, void*) { lab::rec(0x004D6310, self); scribble(); return lab::ret32(); }
uint32_t __fastcall M6350_4d6200(void* self, void*) { lab::rec(0x004D6350, self); scribble(); return lab::ret32(); }
uint32_t __fastcall M424330_4d6200(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    return (lab::ret32() & 3) == 0 ? 0u : (uint32_t)(uintptr_t)g_geom_4d6200;
}
} // namespace

LAB_TEST(0x004D6200, 264, FUN_004d6200) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004D6200;
    lab::MockVT ovt;
    ovt.set(72, (void*)&lab::MockU32<72, uint32_t, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_self_4d6200, sizeof g_self_4d6200);
    sc.add(g_obj_4d6200, sizeof g_obj_4d6200);
    sc.add(g_geom_4d6200, sizeof g_geom_4d6200);
    sys.declare(sc);
    lab::CallMocks cm;
    cm.mock(0x004D5D30, (void*)&M5D30_4d6200);
    cm.mock(0x004D6310, (void*)&M6310_4d6200);
    cm.mock(0x004D6350, (void*)&M6350_4d6200);
    cm.mock(0x00424330, (void*)&M424330_4d6200);
    cm.sites({0x004D6235, 0x004D6246, 0x004D6260, 0x004D6296, 0x004D62A7, 0x004D62B4, 0x004D62D3, 0x004D62FC});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_env.log.reserve(1 << 16);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self_4d6200, sizeof g_self_4d6200);
        lab::fill(c.rng, g_obj_4d6200, sizeof g_obj_4d6200);
        lab::fill(c.rng, g_geom_4d6200, sizeof g_geom_4d6200);
        sys.fill(c.rng);
        lab::putp(g_obj_4d6200, 0, ovt.slot);
        lab::putp(g_self_4d6200, 0x6E, g_obj_4d6200);
        g_self_4d6200[0x8D] = (uint8_t)(c.rng.below(3) == 0 ? 0 : (uint8_t)c.rng.u32());
        const uint16_t a = (uint16_t)c.rng.u32(), b = (uint16_t)c.rng.u32(), cc = (uint16_t)c.rng.u32();
        const uint32_t m = c.rng.below(10);
        const uint16_t wa = (m == 0) ? b : a;                       // m == 0: a == b ... forced equalities below
        lab::put32(g_self_4d6200, 0x77, 0); memcpy(g_self_4d6200 + 0x77, &wa, 2); memcpy(g_self_4d6200 + 0x79, &b, 2); memcpy(g_self_4d6200 + 0x7B, &cc, 2);
        uint16_t id;
        switch (c.rng.below(7)) {
            case 0: id = wa; break;
            case 1: id = b; break;
            case 2: id = cc; break;
            case 3: id = (uint16_t)c.rng.u32(); break;
            case 4: id = b; memcpy(g_self_4d6200 + 0x7B, &id, 2); break;          // id == b == c
            case 5: id = wa; memcpy(g_self_4d6200 + 0x7B, &id, 2); break;          // id == a == c
            default: id = cc; memcpy(g_self_4d6200 + 0x79, &id, 2); break;         // id == b == c
        }
        g_scribble_4d6200 = (i & 1) != 0;
        const uint32_t arg = (c.rng.u32() & 0xFFFF0000u) | id;
        const uint32_t k = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self_4d6200, arg, k); }, [&] { return h2::impl::FUN_004d6200(g_self_4d6200, nullptr, arg, k); });
    }
}
