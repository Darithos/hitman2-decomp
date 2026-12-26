// Differential test: ZGROUP_vf159 (0x00440480) against the original code, with the g_pSysInterface fixture (0x006A8C64) read twice per path.
// Mocked direct callees: 0x004246B0 (__thiscall, no stack args, only AL is tested: AL == 0 / != 0 with random junk above; it also RE-POINTS g_pSysInterface between two
// system-interface fixtures so that the original's re-reads are visible: the ECX of the next call is logged), 0x00422BD0 (GetClassInfo, RET 4, returns a pointer to a
// mock record that the original dereferences unchecked).
// Virtual: slot 158 / 156 of `this`; slot 7 of the object at [[g]+0x98]+4 is a NAKED pass-through mock that logs ECX and the EAX it is entered with (= the vtable pointer in the
// original) and about half of the time returns that EAX unchanged (a callee that does not write EAX): the reimplementation must preload EAX like the original, then the non-zero
// "result" is the vtable pointer and is passed on (slot 156) and dereferenced (+0x54).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGROUP_vf159.cpp"

namespace {
lab::Scene* g_sc;
lab::SysIf* g_sys[2];

void churn() {
    const uint32_t r = lab::ret32();
    if (r & 3) g_sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)g_sys[(r >> 4) & 1]->blk);
}
uint32_t __fastcall M4246B0(void* self, void*) {
    lab::rec(0x004246B0, self);
    const uint32_t r = lab::ret32();
    const uint32_t al = (r & 1) ? (1u + ((r >> 1) % 255u)) : 0u;
    churn();
    return (r & 0xFFFFFF00u) | al;
}
uint32_t g_ci[3][8];
uint32_t __fastcall M422BD0(void* self, void*, uint32_t a) {
    lab::rec(0x00422BD0, self, a);
    return (uint32_t)(uintptr_t)g_ci[lab::ret32() % 3];
}
uint32_t __cdecl H7(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(id, ecxv, eaxIn, a1, a2, a3);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    return (uint32_t)(uintptr_t)lab::retPtr();                     // an object or null
}
__declspec(naked) void M7() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push 7
        push eax
        push ecx
        call H7
        add esp, 24
        ret 12
    }
}
} // namespace

LAB_TEST(0x00440480, 154, ZGROUP_vf159) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00440480;
    lab::MockVT vtSelf, vtE4;
    vtSelf.set(158, (void*)&lab::MockU32<158, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vtSelf.set(156, (void*)&lab::MockU32<156, uint32_t, uint32_t, uint32_t>::fn);
    vtE4.set(7, (void*)&M7);
    lab::CallMocks cm;
    cm.mock(0x004246B0, (void*)&M4246B0);
    cm.mock(0x00422BD0, (void*)&M422BD0);
    cm.sites({0x0044048F, 0x004404A9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], E4[2][0x20], obj[3][0x80];
    lab::SysIf sys, sys2;
    g_sys[0] = &sys; g_sys[1] = &sys2;
    lab::g_retPtrs = {obj[0], obj[1], obj[2], nullptr, nullptr};
    lab::Scene sc;
    g_sc = &sc;
    sc.add(self, sizeof self);
    for (auto& b : E4) sc.add(b, sizeof b);
    for (auto& b : obj) sc.add(b, sizeof b);
    sc.add(g_ci, sizeof g_ci);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vtSelf.slot);
        for (auto& b : E4) { lab::fill(c.rng, b, sizeof b); lab::putp(b, 0, vtE4.slot); }
        for (auto& b : obj) lab::fill(c.rng, b, sizeof b);
        lab::fill(c.rng, g_ci, sizeof g_ci);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        lab::putp(sys.engine, 4, E4[0]);
        lab::putp(sys2.engine, 4, E4[1]);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                                    // the mock re-points it: reset every case
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); }, [&] { return h2::impl::ZGROUP_vf159(self, nullptr, a1, a2, a3, a4, a5); });
    }
    lab::g_retPtrs.clear();
}
