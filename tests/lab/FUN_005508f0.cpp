// Differential test: FUN_005508f0 (0x005508F0, __thiscall, RET 4; EAX = [this+0x6E] or the last list->vf21 result). g_pSysInterface = the SysIf fixture: slot 26 returns
// the options object, [sys+0x189C] is null or a manager mock (slots 134 / 135 / 137), [sys+0x98] the engine block (ECX of 0x00424310). The list [this+0x6E] holds the first node
// at +8; its slot 21 is NAKED: logs whether its entry EAX equals its pointer argument (the preload), writes the next node (one of three node blocks, or 0 a third of the time)
// into *arg and returns a random value. Each node's +0x54 is one of two control mocks: slot 188 returns 0..7 (the switch index incl. the default and the store index),
// slots 209 / 206 (2 args), 176 / 175 / 208 (0 args). this->vf45 (2 args). Direct callees: 0x005BDB40 (RET 4, AL; logs ECX = node), 0x00424310 (RET 4; logs ECX = engine).
#include "lab.h"
#include "sysif.h"
#include "callmock.h"
#include "../../src/engine/FUN_005508f0.cpp"

namespace {
uint8_t* f58_nodes[3] = {nullptr, nullptr, nullptr};
uint8_t* f58_cur = nullptr;
uint8_t* f58_opt = nullptr;

uint32_t __cdecl f58_H21(uint32_t eaxIn, void* self, uint32_t p) {
    lab::rec(21, self, eaxIn == p ? 1u : 0u);
    const uint32_t r = lab::ret32() % 6;
    *(uint32_t*)(uintptr_t)p = r < 2 ? 0u : (uint32_t)(uintptr_t)f58_nodes[r % 3];
    return lab::ret32();
}
__declspec(naked) void f58_M21() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call f58_H21
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall f58_M188(void* self, void*) {
    lab::rec(188, self);
    return lab::ret32() % 8;
}
uint32_t __fastcall f58_M26(void* self, void*) {
    lab::rec(26, self);
    return (uint32_t)(uintptr_t)f58_opt;
}
uint32_t __fastcall f58_M134(void* self, void*) {
    lab::rec(134, self);
    static const uint32_t k[] = {0u, 1u, 2u, 3u, 0xFFFFFFFFu, 0x80000000u};
    const uint32_t r = lab::ret32();
    return (r & 8) ? lab::ret32() : k[r % 6];
}
uint32_t __fastcall f58_M135(void* self, void*, uint32_t a) {
    lab::rec(135, self, a);
    return lab::ret32() % 4 == 0 ? 0u : (uint32_t)(uintptr_t)f58_cur;
}
} // namespace

LAB_TEST(0x005508F0, 672, FUN_005508f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005508F0;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t list[0x20];
    alignas(16) uint8_t nodes[3][0x60];
    alignas(16) uint8_t ctrl[2][0x10];
    alignas(16) uint8_t opt[0x110];
    alignas(16) uint8_t mgr[0x10];
    alignas(16) uint8_t cur[0xD0];
    for (int k = 0; k < 3; ++k) f58_nodes[k] = nodes[k];
    f58_cur = cur; f58_opt = opt;
    lab::MockVT vtSelf, vtList, vtCtrl, vtOpt, vtMgr;
    vtSelf.set(45, (void*)&lab::MockU32<45, uint32_t, uint32_t>::fn);
    vtList.set(21, (void*)&f58_M21);
    vtCtrl.set(188, (void*)&f58_M188);
    vtCtrl.set(209, (void*)&lab::MockU32<209, uint32_t, uint32_t>::fn);
    vtCtrl.set(206, (void*)&lab::MockU32<206, uint32_t, uint32_t>::fn);
    vtCtrl.set(176, (void*)&lab::MockU32<176>::fn);
    vtCtrl.set(175, (void*)&lab::MockU32<175>::fn);
    vtCtrl.set(208, (void*)&lab::MockU32<208>::fn);
    vtOpt.set(19, (void*)&lab::MockU32<19, uint32_t>::fn);
    vtMgr.set(134, (void*)&f58_M134);
    vtMgr.set(135, (void*)&f58_M135);
    vtMgr.set(137, (void*)&lab::MockU32<137, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x005BDB40, (void*)&lab::MockBool<0x005BDB40, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x0055098D, 0x00550B13});
    if (!cm.ok()) { c.bad++; return; }
    lab::SysIf sys;
    sys.vt.set(26, (void*)&f58_M26);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sc.add(nodes, sizeof nodes);
    sc.add(ctrl, sizeof ctrl);
    sc.add(opt, sizeof opt);
    sc.add(mgr, sizeof mgr);
    sc.add(cur, sizeof cur);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, nodes, sizeof nodes);
        lab::fill(c.rng, ctrl, sizeof ctrl);
        lab::fill(c.rng, opt, sizeof opt);
        lab::fill(c.rng, mgr, sizeof mgr);
        lab::fill(c.rng, cur, sizeof cur);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(list, 0, vtList.slot);
        lab::putp(opt, 0, vtOpt.slot);
        lab::putp(mgr, 0, vtMgr.slot);
        for (auto& k : ctrl) lab::putp(k, 0, vtCtrl.slot);
        for (auto& n : nodes) lab::putp(n, 0x54, ctrl[c.rng.below(2)]);
        lab::putp(self, 0x6E, list);
        lab::putp(list, 8, c.rng.below(6) == 0 ? nullptr : (void*)nodes[c.rng.below(3)]);
        self[0xE4] = c.rng.coin() ? 0 : (uint8_t)(1 + c.rng.below(255));
        lab::putp(sys.blk, 0x189C, c.rng.below(5) == 0 ? nullptr : (void*)mgr);
        cur[0xC8] = c.rng.coin() ? 0 : (uint8_t)(1 + c.rng.below(255));
        if (c.rng.coin()) {
            const int32_t b = (int32_t)c.rng.below(5) - 2;
            lab::put32(cur, 0xC4, (uint32_t)b);
            lab::put32(opt, 0xFB, (uint32_t)(b + (int32_t)c.rng.below(3) - 1));
        }
        const uint32_t store = c.rng.coin() ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32() | 1u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, store); }, [&] { return h2::impl::FUN_005508f0(self, nullptr, store); });
    }
}
