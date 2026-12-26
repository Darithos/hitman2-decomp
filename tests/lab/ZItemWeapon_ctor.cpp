// Differential test: ZItemWeapon_ctor (0x004759D0) against the original code. g_pSysInterface (0x006A8C64) is driven between two sysif fixtures; the 0x004206E0 mock re-points the global and [g+0x98] (ECX of each lookup = the engine object, logged: the original re-reads both before every lookup).
// Mocked: 0x004732E0 (base ctor, 3 args: logs this + args, then OVERWRITES the whole `this` block with scripted bytes so the order of the ctor against the field stores is checked and every
// store of the original must land on the same byte), 0x004206E0 (RET 16, 4 args: the address-of constants and line numbers are logged; returns a random FULL EAX: only AX may be stored, as a
// word), 0x004DFA10 (__cdecl allocator, returns 0 a quarter of the time or random non-zero bits), 0x005ADE50 (RET 8; random result stored in this+0xBB).
// The `this` block is 0x110 bytes (random before the call); the post-state compare covers every byte.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZItemWeapon_ctor.cpp"

namespace {
lab::SysIf* g_sysA = nullptr;
lab::SysIf* g_sysB = nullptr;
lab::Scene* g_sc = nullptr;
uint32_t B(const void* p) { return (uint32_t)(uintptr_t)p; }
void Perturb() {                                              // re-point the global and [g+0x98]: the original re-reads both before every lookup
    const uint32_t k = lab::ret32();
    if (k & 1) g_sc->setG<uint32_t>(0x006A8C64, B((k & 2) ? g_sysB->blk : g_sysA->blk));
    if (k & 4) { lab::putp(g_sysA->blk, 0x98, (k & 8) ? g_sysB->engine : g_sysA->engine); lab::putp(g_sysB->blk, 0x98, (k & 0x10) ? g_sysA->engine : g_sysB->engine); }
}
uint32_t __fastcall M4206E0(void* self, void*, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x004206E0, self, a0, a1, a2, a3);
    const uint32_t r = lab::ret32();
    Perturb();
    return r;
}
uint32_t __fastcall M4732E0(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x004732E0, self, a1, a2, a3);
    uint8_t* p = static_cast<uint8_t*>(self);
    for (int i = 0; i < 0x110; i += 4) lab::put32(p, i, 0xC3C3C3C3u + (uint32_t)i * 0x01010101u);
    for (int i = 0; i < 16; ++i) lab::put32(p, lab::ret32() % 0x10D, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl M4DFA10(uint32_t size) {
    lab::rec(0x004DFA10, nullptr, size);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (lab::ret32() | 1u);
}
} // namespace

LAB_TEST(0x004759D0, 508, ZItemWeapon_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004759D0;
    lab::SysIf sysA, sysB;
    g_sysA = &sysA; g_sysB = &sysB;
    lab::CallMocks cm;
    cm.mock(0x004732E0, (void*)&M4732E0);
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x005ADE50, (void*)&lab::MockU32<0x005ADE50, uint32_t, uint32_t>::fn);
    cm.sites({0x004759FF, 0x00475ADE, 0x00475B05, 0x00475B2D, 0x00475B55, 0x00475B7C, 0x00475B8A, 0x00475BA4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x110];
    lab::Scene sc;
    g_sc = &sc;
    sc.add(self, sizeof self);
    sc.add(sysB.blk, sizeof sysB.blk);
    sc.add(sysB.engine, sizeof sysB.engine);
    sysA.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sysA.fill(c.rng);
        sysB.fill(c.rng);
        sc.setG<uint32_t>(0x006A8C64, B(sysA.blk));
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZItemWeapon_ctor(self, nullptr, a1, a2, a3); });
    }
}
