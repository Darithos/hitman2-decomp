// Differential test: ZItem_vf087 (0x004747D0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; only +0x98 is used). Lab v2: 0x00424310 (ref),
// 0x00424330 (ref -> object: returns one of two "g" objects, four "item" objects or null) and the fallback 0x0043E7D0 (RET 8) are mocked; the virtual methods of the writer object Y,
// the list (slot 21 = "next": a naked mock that returns 0, a node, or its ENTRY EAX unchanged = the list's vtable pointer), the g / item objects (slot 180 is a naked mock returning
// its entry EAX or a scripted value, to prove the EAX preload) are mocks that log every argument. T (the 12-byte iterator local) is written by the list mocks and logged.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItem_vf087.cpp"

namespace {
uint32_t __cdecl HNext(void* ecxv, uint32_t eaxIn, uint32_t* T, uint32_t* node0, uint32_t* node1) {
    lab::rec(21, ecxv);
    T[0] = lab::ret32(); T[1] = lab::ret32(); T[2] = lab::ret32();
    lab::g_env.log.push_back(T[0]);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: return 0u;
    case 1: return eaxIn;                                          // returns without writing EAX
    case 2: return (uint32_t)(uintptr_t)node0;
    default: return (uint32_t)(uintptr_t)node1;
    }
}
uint32_t g_node0[4], g_node1[4];
__declspec(naked) void MNext() {                                   // list slot 21: __thiscall(ecx, T), RET 4
    __asm {
        push offset g_node1
        push offset g_node0
        push dword ptr [esp + 12]
        push eax
        push ecx
        call HNext
        add  esp, 20
        ret  4
    }
}
uint32_t __fastcall MStart(void* self, void*, uint32_t* T) { lab::rec(18, self); T[0] = lab::ret32(); T[1] = lab::ret32(); T[2] = lab::ret32(); return lab::ret32(); }
uint32_t __fastcall MRemove(void* self, void*, uint32_t* T) { lab::rec(17, self, T[0], T[1], T[2]); return lab::ret32(); }
uint32_t __cdecl H180(void* ecxv, uint32_t eaxIn) {
    lab::rec(180, ecxv);
    const uint32_t r = lab::ret32();
    if (r % 4 == 0) return eaxIn;                                  // returns without writing EAX (EAX = the object pointer)
    if (r % 4 == 1) return 0u;
    return lab::ret32();
}
__declspec(naked) void M180() {                                    // __thiscall(ecx), no stack args
    __asm {
        push eax
        push ecx
        call H180
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004747D0, 472, ZItem_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004747D0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, void*>::fn);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x0043E7D0, (void*)&lab::MockU32<0x0043E7D0, uint32_t, void*>::fn);
    cm.sites({0x00474804, 0x00474824, 0x0047489F, 0x00474962, 0x0047499A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100], Y[0x40], list[0x40], o70[0x40], gb[2][0x40], it[4][0x40], cls[4][0x40];
    alignas(16) char names[4][32];
    lab::SysIf sys;
    lab::MockVT vtY, vtList, vtG;
    vtY.set(19, (void*)&lab::MockU32<19, void*, uint32_t>::fn);
    vtY.set(34, (void*)&lab::MockU32<34, void*, void*>::fn);
    vtY.set(21, (void*)&lab::MockU32<21, void*, uint32_t>::fn);
    vtList.set(18, (void*)&MStart);
    vtList.set(17, (void*)&MRemove);
    vtList.set(21, (void*)&MNext);
    vtG.set(178, (void*)&lab::MockBool<178, void*>::fn);
    vtG.set(182, (void*)&lab::MockBool<182, uint32_t, void*>::fn);
    vtG.set(177, (void*)&lab::MockU32<177, void*>::fn);
    vtG.set(180, (void*)&M180);
    vtG.set(127, (void*)&lab::MockU32<127, uint32_t>::fn);
    vtG.set(16, (void*)&lab::MockU32<16, uint32_t>::fn);
    vtG.set(189, (void*)&lab::MockU32<189>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(Y, sizeof Y); sc.add(list, sizeof list); sc.add(o70, sizeof o70);
    for (int k = 0; k < 2; ++k) sc.add(gb[k], sizeof gb[k]);
    for (int k = 0; k < 4; ++k) { sc.add(it[k], sizeof it[k]); sc.add(cls[k], sizeof cls[k]); sc.add(names[k], sizeof names[k]); }
    sc.add(g_node0, sizeof g_node0);
    sc.add(g_node1, sizeof g_node1);
    sys.declare(sc);
    lab::g_retPtrs = {gb[0], gb[1], it[0], it[1], it[2], it[3], nullptr, gb[0], it[1]};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, Y, sizeof Y);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, o70, sizeof o70);
        for (int k = 0; k < 2; ++k) { lab::fill(c.rng, gb[k], sizeof gb[k]); lab::putp(gb[k], 0, vtG.slot); lab::putp(gb[k], 4, names[k]); lab::putp(gb[k], 0xC, cls[k]); }   // (the lookup mock may return a g object where an item is expected)
        for (int k = 0; k < 4; ++k) {
            lab::fill(c.rng, it[k], sizeof it[k]);
            lab::fill(c.rng, cls[k], sizeof cls[k]);
            lab::fill(c.rng, names[k], sizeof names[k]);
            lab::putp(it[k], 0, vtG.slot);
            lab::putp(it[k], 4, c.rng.below(4) == 0 ? nullptr : (void*)names[k]);
            lab::putp(it[k], 0xC, cls[k]);
            lab::put32(cls[k], 0x23, c.rng.below(2) ? (lab::get32(cls[k], 0x23) | 0x400000u) : (lab::get32(cls[k], 0x23) & ~0x400000u));
        }
        for (int k = 0; k < 4; ++k) { g_node0[k] = c.rng.u32(); g_node1[k] = c.rng.u32(); }
        sys.fill(c.rng);
        lab::putp(Y, 0, vtY.slot);
        lab::putp(list, 0, vtList.slot);
        lab::putp(o70, 0, vtG.slot);
        lab::putp(self, 0, vtG.slot);
        lab::putp(self, 0x6C, c.rng.below(6) == 0 ? nullptr : (void*)list);
        lab::putp(self, 0x70, o70);
        if (c.rng.below(8) == 0) lab::put32(self, 0x60, 0);
        else if (lab::get32(self, 0x60) == 0) lab::put32(self, 0x60, 0x77);
        if (c.rng.below(3) == 0) lab::put32(self, 0x5C, 3);
        const uint32_t sel = c.rng.below(10);
        uint32_t id = c.rng.u32();
        const uint16_t w7c = (uint16_t)lab::get32(self, 0x7C), w7e = (uint16_t)lab::get32(self, 0x7E);
        if (sel < 5) id = (id & 0xFFFF0000u) | w7c;
        else if (sel < 8) id = (id & 0xFFFF0000u) | w7e;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, Y); }, [&] { return h2::impl::ZItem_vf087(self, nullptr, id, Y); });
    }
}
