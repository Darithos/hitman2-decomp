// Differential test: ZSIGTE_SetPointer (0x004A26B0, __thiscall, one stack argument, RET 4) against the original code. Global g_pSysInterface = lab::SysIf fixture.
// Mocked: 0x00424330 (__thiscall(engine, id), RET 4, sites 004A26D2 / 004A26FD) returns one of two fake geom objects or null (scripted); slot 48 of the geoms (ONE stack arg, NAKED
// pass-through: returns its entry EAX (= the object) or 0 or a random value, logs entry EAX - object so a missing preload fails); 0x004A2660 (one stack arg = the geom, RET 4, site
// 004A2717; the original passes ECX = this, the mock logs it) returns a random full EAX. Cases: new id == old id (early exit, EAX = old), old == 0, old lookup null / found, new == 0,
// new lookup null / found. EAX and the stored id at this+0xE5 compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSIGTE_SetPointer.cpp"

namespace {
alignas(16) uint8_t t_geom[2][0x40];
uint32_t __fastcall T_Lookup(void* self, void*, uint32_t id) {
    lab::rec(0x00424330, self, id);
    const uint32_t r = lab::ret32() % 5;
    if (r == 0) return 0u;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(t_geom[r & 1]));
}
uint32_t __cdecl T_H48(uint32_t eaxIn, void* self, uint32_t a1) {
    lab::rec(48, self, eaxIn - static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), a1);
    const uint32_t x = lab::ret32() % 4;
    if (x == 0) return eaxIn;
    if (x == 1) return 0u;
    return lab::ret32();
}
__declspec(naked) void T_M48() { __asm { push dword ptr [esp + 4]
                                         push ecx
                                         push eax
                                         call T_H48
                                         add  esp, 12
                                         ret  4 } }
} // namespace

LAB_TEST(0x004A26B0, 113, ZSIGTE_SetPointer) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004A26B0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&T_Lookup);
    cm.mock(0x004A2660, (void*)&lab::MockU32<0x004A2660, uint32_t>::fn);
    cm.sites({0x004A26D2, 0x004A26FD, 0x004A2717});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(48, (void*)&T_M48);
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(t_geom[0], sizeof t_geom[0]);
    sc.add(t_geom[1], sizeof t_geom[1]);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, t_geom[0], sizeof t_geom[0]);
        lab::fill(c.rng, t_geom[1], sizeof t_geom[1]);
        lab::putp(t_geom[0], 0, vt.slot);
        lab::putp(t_geom[1], 0, vt.slot);
        sys.fill(c.rng);
        uint32_t old = c.rng.below(4) == 0 ? 0u : c.rng.u32();
        uint32_t nw = c.rng.below(4) == 0 ? 0u : c.rng.u32();
        if (c.rng.below(6) == 0) nw = old;
        lab::put32(self, 0xE5, old);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nw); }, [&] { return h2::impl::ZSIGTE_SetPointer(self, nullptr, nw); });
    }
}
