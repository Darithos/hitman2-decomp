// Differential test: ZScrollArea_vf207 (0x004C20F0) against the original code. Lab v2 + the g_pSysInterface fixture (0x006A8C64, sysif.h).
//   Early returns: this->0xA8 == 0 (EAX = 0) and this->0xBC != 0 (EAX = this->0xA8). Full path: the UI object at [sys+0x170C] (mock vtable: slot 34 = RET 4 one argument, slot 31 = RET 8:
//   the object and the float bits of `fild dword [obj+0x48]`), this's own slots 170 (RET 0, returns the child object), 205 (RET 4), 211 (NAKED pass-through, RET 0, returns its ENTRY EAX, i.e. the
//   vtable pointer, half of the time) and the child's slot 196 (RET 4: this->0xA8 re-read). The slot-34 and slot-205 mocks CHANGE this->0xA8 and the UI pointer [sys+0x170C] (the original
//   re-reads the global, +0x170C and this->0xA8 after each call), so the log shows every re-read. [obj+0x48] is random, with int values around 2^24 / 2^31 (float rounding).
//   Full EAX compared; the global 0x006A8C64 is declared (pointer fixture).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZScrollArea_vf207.cpp"

namespace {
alignas(16) uint8_t g_self[0x100];
alignas(16) uint8_t g_objA[0x80];
alignas(16) uint8_t g_objB[0x80];
alignas(16) uint8_t g_ui[2][0x40];
alignas(16) uint8_t g_child[0x40];
lab::MockVT g_vtSelf, g_vtUi[2], g_vtChild;
lab::SysIf* g_sys = nullptr;

uint32_t __fastcall S34(void* self, void*, uint32_t a1) {
    lab::rec(34u, self, a1);
    const uint32_t r = lab::ret32();
    if (r & 1) lab::putp(g_self, 0xA8, g_objB);
    if (r & 2) lab::putp(g_sys->blk, 0x170C, g_ui[1]);
    return lab::ret32();
}
uint32_t __fastcall S31(void* self, void*, uint32_t a1, uint32_t fbits) {
    lab::rec(31u, self, a1, fbits);
    return lab::ret32();
}
uint32_t __fastcall S205(void* self, void*, uint32_t a1) {
    lab::rec(205u, self, a1);
    const uint32_t r = lab::ret32();
    if (r & 1) lab::putp(g_self, 0xA8, (r & 2) ? (void*)g_objB : (void*)g_objA);
    return lab::ret32();
}
uint32_t __fastcall S196(void* self, void*, uint32_t a1) {
    lab::rec(196u, self, a1);
    return lab::ret32();
}
uint32_t __cdecl H211(void* self, uint32_t eaxIn) {
    lab::rec(211u, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock211() {
    __asm {
        push eax
        push ecx
        call H211
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004C20F0, 133, ZScrollArea_vf207) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C20F0;
    lab::SysIf sys;
    g_sys = &sys;
    g_vtSelf.set(170, (void*)&lab::MockPtr<170>::fn);
    g_vtSelf.set(205, (void*)&S205);
    g_vtSelf.set(211, (void*)&Mock211);
    g_vtChild.set(196, (void*)&S196);
    g_vtUi[0].set(34, (void*)&S34);
    g_vtUi[0].set(31, (void*)&S31);
    g_vtUi[1].set(34, (void*)&S34);
    g_vtUi[1].set(31, (void*)&S31);
    lab::g_retPtrs = {g_child};
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_objA, sizeof g_objA);
    sc.add(g_objB, sizeof g_objB);
    sc.add(g_ui[0], sizeof g_ui[0]);
    sc.add(g_ui[1], sizeof g_ui[1]);
    sc.add(g_child, sizeof g_child);
    sys.declare(sc);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_objA, sizeof g_objA);
        lab::fill(c.rng, g_objB, sizeof g_objB);
        lab::fill(c.rng, g_ui[0], sizeof g_ui[0]);
        lab::fill(c.rng, g_ui[1], sizeof g_ui[1]);
        lab::fill(c.rng, g_child, sizeof g_child);
        sys.fill(c.rng);
        static const uint32_t ints[] = {0u, 1u, 0xFFFFFFFFu, 0x01000001u, 0x01000003u, 0x7FFFFFFFu, 0x80000000u, 0x80000001u, 0x00FFFFFFu, 0x02000005u};
        lab::put32(g_objA, 0x48, (c.rng.below(3) == 0) ? ints[c.rng.below(10)] : c.rng.u32());
        lab::put32(g_objB, 0x48, (c.rng.below(3) == 0) ? ints[c.rng.below(10)] : c.rng.u32());
        lab::putp(g_self, 0, g_vtSelf.slot);
        lab::putp(g_child, 0, g_vtChild.slot);
        lab::putp(g_ui[0], 0, g_vtUi[0].slot);
        lab::putp(g_ui[1], 0, g_vtUi[1].slot);
        lab::putp(sys.blk, 0x170C, g_ui[0]);
        lab::putp(g_self, 0xA8, (c.rng.below(6) == 0) ? nullptr : (void*)g_objA);
        ((uint8_t*)g_self)[0xBC] = (c.rng.below(4) == 0) ? (uint8_t)(1 + c.rng.below(255)) : 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self); }, [&] { return h2::impl::ZScrollArea_vf207(g_self, nullptr); });
    }
}
