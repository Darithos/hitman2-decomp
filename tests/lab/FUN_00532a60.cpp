// Differential test: FUN_00532a60 (0x00532A60), __thiscall, one stack argument (a byte flag, RET 4).
// Mocks: this->vf33 (+0x84) returns the object O (vf181 +0x2D4 MockU32; vf180 +0x2D0 1 argument: NAKED pass-through that logs its entry EAX and returns it / AL changed / random);
// the embedded list at this+0x180 (its own vtable): vf18 / vf20 (+0x48 / +0x50, 1 argument) write the whole 12-byte cursor, vf20 ends the loop a third of the time and returns ids that never map to null;
// the direct calls 0x00424310 (site 0x00532A8F) and 0x00424330 (sites 0x00532AD1 0x00532B15 0x00532B2F 0x00532B48 0x00532BA3) are thiscall RET 4 mocks on DB = [S+0x98]:
// 0x00424330 maps an id to null when (id & 3) == 0, else to one of three geoms G0..G2; each geom has vf175 (+0x2BC, MockU32) and vf176 (+0x2C0: NAKED pass-through logging its entry EAX).
// The flag byte is 0 / 1 / random with junk in the upper argument bytes; the three ref fields this+0x254 / +0x258 / +0x25C are null or non-null ids in every combination.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00532a60.cpp"

namespace {
alignas(16) uint8_t f532_self[0x280], f532_o[0x20], f532_g[3][0x20], f532_sys[0x100], f532_db[0x20];
lab::MockVT f532_selfvt, f532_ovt, f532_listvt, f532_gvt;

void* __fastcall f532_V33(void* self, void*) { lab::rec(33u, self); return f532_o; }
uint32_t __fastcall f532_V18(void* self, void*, uint32_t* p) {
    lab::rec(18u, self);
    p[0] = (lab::ret32() % 4 == 0) ? 0u : (lab::ret32() | 1u);
    p[1] = lab::ret32(); p[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall f532_V20(void* self, void*, uint32_t* p) {
    lab::rec(20u, self, p[0], p[1], p[2]);
    p[0] = (lab::ret32() % 3 == 0) ? 0u : (lab::ret32() | 1u);
    p[1] = lab::ret32(); p[2] = lab::ret32();
    return lab::ret32() | 1u;                     // never a null-mapping id: the loop dereferences the lookup unchecked
}
void* __fastcall f532_M4330(void* self, void*, uint32_t id) {
    lab::rec(0x00424330u, self, id);
    if ((id & 3) == 0) return nullptr;
    return f532_g[id % 3];
}
uint32_t pick532(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl f532_H176(void* self, uint32_t eaxIn) { lab::rec(176u, self, eaxIn); return pick532(eaxIn); }
uint32_t __cdecl f532_H180(void* self, uint32_t eaxIn, uint32_t a) { lab::rec(180u, self, eaxIn, a); return pick532(eaxIn); }
__declspec(naked) void f532_V176() {
    __asm {
        push eax
        push ecx
        call f532_H176
        add  esp, 8
        ret
    }
}
__declspec(naked) void f532_V180() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call f532_H180
        add  esp, 12
        ret  4
    }
}
uint32_t f532_ref(lab::Rng& r) { return (r.u32() % 3 == 0) ? (r.u32() & ~3u) : (r.u32() | 1u); }
} // namespace

LAB_TEST(0x00532A60, 400, FUN_00532a60) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00532A60;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310u, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&f532_M4330);
    cm.sites({0x00532A8F, 0x00532AD1, 0x00532B15, 0x00532B2F, 0x00532B48, 0x00532BA3});
    if (!cm.ok()) { c.fail("callmock setup"); return; }
    f532_selfvt.set(33, (void*)&f532_V33);
    f532_ovt.set(181, (void*)&lab::MockU32<181u>::fn);
    f532_ovt.set(180, (void*)&f532_V180);
    f532_listvt.set(18, (void*)&f532_V18);
    f532_listvt.set(20, (void*)&f532_V20);
    f532_gvt.set(175, (void*)&lab::MockU32<175u>::fn);
    f532_gvt.set(176, (void*)&f532_V176);
    lab::Scene sc;
    sc.add(f532_self, sizeof f532_self);
    sc.add(f532_o, sizeof f532_o);
    for (auto& g : f532_g) sc.add(g, sizeof g);
    sc.add(f532_db, sizeof f532_db);
    sc.globalPtr(0x006A8C64, f532_sys, sizeof f532_sys);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, f532_self, sizeof f532_self);
        lab::fill(c.rng, f532_o, sizeof f532_o);
        for (auto& g : f532_g) { lab::fill(c.rng, g, sizeof g); lab::putp(g, 0, f532_gvt.slot); }
        lab::fill(c.rng, f532_sys, sizeof f532_sys);
        lab::fill(c.rng, f532_db, sizeof f532_db);
        lab::putp(f532_self, 0, f532_selfvt.slot);
        lab::putp(f532_self, 0x180, f532_listvt.slot);
        lab::putp(f532_o, 0, f532_ovt.slot);
        lab::putp(f532_sys, 0x98, f532_db);
        sc.globalPtr(0x006A8C64, f532_sys, 0);
        lab::put32(f532_self, 0x254, f532_ref(c.rng));
        lab::put32(f532_self, 0x258, f532_ref(c.rng));
        lab::put32(f532_self, 0x25C, f532_ref(c.rng));
        const uint32_t k = c.rng.below(4);
        const uint32_t flag = k == 0 ? 0u : k == 1 ? 1u : k == 2 ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(f532_self, flag); }, [&] { return h2::impl::FUN_00532a60(f532_self, nullptr, flag); });
    }
}
