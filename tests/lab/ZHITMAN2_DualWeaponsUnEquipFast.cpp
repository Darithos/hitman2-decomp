// Differential test: ZHITMAN2_DualWeaponsUnEquipFast (0x00519580, __thiscall, plain RET) against the original code. Global g_pSysInterface (lab::SysIf; engine block +0xAD8 read). Objects: self
// (slots 239 (1 arg, AL 0/1), 309 / 308 (a weapon or null), 325 / 324 (2 args)), this+0x11C3 = the dual object D (0 in some cases; slots 207 (1 arg), 205 (1 arg)), the weapons W1 / W2 (slots
// 206, 204, 179 (3 args), 127 (1 arg)), the names object N returned by 0x00422270 (slot 34: 2 args, writes a random id into the out pointer), the object O returned by 0x00424330 (or null;
// slot 58 (1 arg) returns Q or null), Q (slot 52, 1 arg). Direct callees 0x00422270 (thiscall RET 0) and 0x00424330 (thiscall RET 4) are mocked and log ECX. The vf204 mock sometimes moves
// this+0x11C3 to a second dual object D2 (with another vtable), so the original's re-reads (and the vtable read before vf204) are checked. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZHITMAN2_DualWeaponsUnEquipFast.cpp"

namespace {
uint8_t *gUef_self = nullptr, *gUef_w1 = nullptr, *gUef_w2 = nullptr, *gUef_n = nullptr, *gUef_o = nullptr, *gUef_q = nullptr, *gUef_d2 = nullptr;
uint32_t __fastcall uef_A239(void* s, void*, uint32_t a) { lab::rec(239, s, a); const uint32_t r = lab::ret32(); return (r & 0x100u) ? (r & 0xFFFFFF00u) : (r | 1u); }
void* __fastcall uef_A309(void* s, void*) { lab::rec(309, s); return (lab::ret32() & 7u) == 0 ? nullptr : gUef_w1; }
void* __fastcall uef_A308(void* s, void*) { lab::rec(308, s); return (lab::ret32() & 7u) == 0 ? nullptr : gUef_w2; }
uint32_t __fastcall uef_W204(void* s, void*) {
    lab::rec(204, s);
    if ((lab::ret32() & 3u) == 0) lab::putp(gUef_self, 0x11C3, gUef_d2);
    return lab::ret32();
}
void* __fastcall uef_N34(void* s, void*, uint32_t a, uint32_t* out) { lab::rec(34, s, a, *out);   /* the out pointer is a stack local (address differs between the runs): its content (cleared to 0 first) is logged */ *out = lab::ret32(); return (void*)(uintptr_t)lab::ret32(); }
void* __fastcall uef_M2270(void* s, void*) { lab::rec(0x00422270, s); return gUef_n; }
void* __fastcall uef_M4330(void* s, void*, uint32_t a) { lab::rec(0x00424330, s, a); return (lab::ret32() & 3u) == 0 ? nullptr : gUef_o; }
void* __fastcall uef_O58(void* s, void*, uint32_t a) { lab::rec(58, s, a); return (lab::ret32() & 3u) == 0 ? nullptr : gUef_q; }
} // namespace

LAB_TEST(0x00519580, 398, ZHITMAN2_DualWeaponsUnEquipFast) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00519580;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&uef_M2270);
    cm.mock(0x00424330, (void*)&uef_M4330);
    cm.sites({0x005196AB, 0x005196D8});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT vtA, vtD, vtD2, vtW, vtN, vtO, vtQ;
    vtA.set(239, (void*)&uef_A239); vtA.set(309, (void*)&uef_A309); vtA.set(308, (void*)&uef_A308);
    vtA.set(325, (void*)&lab::MockU32<325, uint32_t, uint32_t>::fn); vtA.set(324, (void*)&lab::MockU32<324, uint32_t, uint32_t>::fn);
    vtD.set(207, (void*)&lab::MockU32<207, uint32_t>::fn); vtD.set(205, (void*)&lab::MockU32<205, uint32_t>::fn);
    vtD2.set(207, (void*)&lab::MockU32<1207, uint32_t>::fn); vtD2.set(205, (void*)&lab::MockU32<1205, uint32_t>::fn);
    vtW.set(206, (void*)&lab::MockU32<206>::fn); vtW.set(204, (void*)&uef_W204);
    vtW.set(179, (void*)&lab::MockU32<179, uint32_t, uint32_t, uint32_t>::fn); vtW.set(127, (void*)&lab::MockU32<127, uint32_t>::fn);
    vtN.set(34, (void*)&uef_N34);
    vtO.set(58, (void*)&uef_O58);
    vtQ.set(52, (void*)&lab::MockU32<52, uint32_t>::fn);
    alignas(16) static uint8_t self[0x1200], d[0x20], d2[0x20], w1[0x20], w2[0x20], n[0x20], o[0x20], q[0x20];
    gUef_self = self; gUef_w1 = w1; gUef_w2 = w2; gUef_n = n; gUef_o = o; gUef_q = q; gUef_d2 = d2;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(d, sizeof d); sc.add(d2, sizeof d2); sc.add(w1, sizeof w1); sc.add(w2, sizeof w2);
    sc.add(n, sizeof n); sc.add(o, sizeof o); sc.add(q, sizeof q);
    sys.declare(sc);
    lab::g_env.log.reserve(1 << 16);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, d, sizeof d); lab::fill(c.rng, d2, sizeof d2); lab::fill(c.rng, w1, sizeof w1);
        lab::fill(c.rng, w2, sizeof w2); lab::fill(c.rng, n, sizeof n); lab::fill(c.rng, o, sizeof o); lab::fill(c.rng, q, sizeof q);
        sys.fill(c.rng);
        lab::putp(self, 0, vtA.slot); lab::putp(d, 0, vtD.slot); lab::putp(d2, 0, vtD2.slot); lab::putp(w1, 0, vtW.slot); lab::putp(w2, 0, vtW.slot);
        lab::putp(n, 0, vtN.slot); lab::putp(o, 0, vtO.slot); lab::putp(q, 0, vtQ.slot);
        if (c.rng.below(8) == 0) lab::put32(self, 0x11C3, 0u); else lab::putp(self, 0x11C3, d);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHITMAN2_DualWeaponsUnEquipFast(self, nullptr); });
    }
}
