// Differential test: ZEngineDataBase_MainLoop (0x00424130) against the original code. Global fixtures: 0x006A8C64 (g_pSysInterface, lab::SysIf; the engine object at +0x98 is replaced by a 0x6000-byte
// block so that the unaligned pointer at engine+0x5D1B is readable; +0x195B is the speed counter (unaligned dword), +0x189C the sound object (slots 42, 69, 43), +0x170C a list of 0..3 nodes (slot 40, next
// at +8)), 0x006A8C58 (g_pSysMem: slot 17, 1 argument, RET 4), 0x006A8C5C (g_pSysCom: slot 15), 0x006A8C7C (g_pScriptDll: slot 39; null about a third of the time); this->0 (the pending object, slot 0
// WITHOUT arguments) and this->0xB9C (byte). Direct callees mocked at their call sites: 0x00404C80 (bare ret, called twice with ECX = 0x006A8330 = the ADDRESS of a global: the log shows it), 0x004724A0
// (RET 4), 0x00423DF0, 0x004240F0 (RET 0), 0x00424100 (no ECX input: a cdecl mock) and the tail-position 0x00423560 (a NAKED pass-through, RET 0). The vf3 call on g_pSysInterface (slot 3) is a NAKED
// pass-through too: both log ECX and return, half of the time (always in one case of five), their ENTRY EAX unchanged, so the whole chain (vtable pointer -> vf3 result -> 0x00423560 result) must be
// preloaded like the original; the full 32-bit EAX is compared. The stack argument has random upper bytes (only its low byte is a bool). The traced original runs only the first cases (the list loop makes
// each one long).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_MainLoop.cpp"

namespace {
bool g_allPass = false;
uint32_t __cdecl H0(uint32_t id, void* ecxv, uint32_t eaxIn) {
    lab::rec(id, ecxv);
    const uint32_t r = lab::ret32();
    return (g_allPass || (r & 1)) ? eaxIn : lab::ret32();
}
#define PT0(NAME, ID) __declspec(naked) void NAME() { __asm push eax __asm push ecx __asm push ID __asm call H0 __asm add esp, 12 __asm ret }
PT0(MSlot3, 3)
PT0(M423560, 0x00423560)
uint32_t __cdecl M424100() {              // 0x00424100: no ECX input, no arguments
    lab::rec(0x00424100u, nullptr);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00424130, 398, ZEngineDataBase_MainLoop) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00424130;
    lab::CallMocks cm;
    cm.mock(0x00404C80, (void*)&lab::MockU32<0x00404C80>::fn);
    cm.mock(0x004724A0, (void*)&lab::MockU32<0x004724A0, uint32_t>::fn);
    cm.mock(0x00423DF0, (void*)&lab::MockU32<0x00423DF0>::fn);
    cm.mock(0x004240F0, (void*)&lab::MockU32<0x004240F0>::fn);
    cm.mock(0x00424100, (void*)&M424100);
    cm.mock(0x00423560, (void*)&M423560);
    cm.sites({0x00424180, 0x00424189, 0x004241A2, 0x004241BC, 0x004241D2, 0x00424223, 0x004242B4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSysA, vtSysB, vtSnd, vtNode, vtSelfObj, vtE, vtSd, vtMem, vtCom;
    for (lab::MockVT* v : {&vtSysA, &vtSysB}) {
        v->set(3, (void*)&MSlot3);
        v->set(4, (void*)&lab::MockU32<4>::fn);
        v->set(59, (void*)&lab::MockU32<59>::fn);
    }
    vtSnd.set(42, (void*)&lab::MockU32<42>::fn);
    vtSnd.set(69, (void*)&lab::MockU32<69, uint32_t>::fn);
    vtSnd.set(43, (void*)&lab::MockU32<43>::fn);
    vtNode.set(40, (void*)&lab::MockU32<40>::fn);
    vtSelfObj.set(0, (void*)&lab::MockU32<0>::fn);
    vtE.set(1, (void*)&lab::MockU32<1>::fn);
    vtSd.set(39, (void*)&lab::MockU32<39>::fn);
    vtMem.set(17, (void*)&lab::MockU32<17, uint32_t>::fn);
    vtCom.set(15, (void*)&lab::MockU32<15>::fn);
    lab::SysIf sys;
    alignas(16) uint8_t self[0xC10];
    alignas(16) uint8_t eng[0x6000];
    alignas(16) uint8_t snd[0x40], selfObj[0x40], objE[0x40], sd[0x40], mem[0x40], com[0x40];
    alignas(16) uint8_t nodes[3][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(eng, sizeof eng);
    sc.add(snd, sizeof snd);
    sc.add(selfObj, sizeof selfObj);
    sc.add(objE, sizeof objE);
    sc.add(sd, sizeof sd);
    sc.add(mem, sizeof mem);
    sc.add(com, sizeof com);
    for (auto& n : nodes) sc.add(n, sizeof n);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        if (i == 400) c.traced = 3000;                                            // stop tracing: the first cases already cover every instruction
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, eng, sizeof eng);
        lab::fill(c.rng, snd, sizeof snd);
        lab::fill(c.rng, selfObj, sizeof selfObj);
        lab::fill(c.rng, objE, sizeof objE);
        lab::fill(c.rng, sd, sizeof sd);
        lab::fill(c.rng, mem, sizeof mem);
        lab::fill(c.rng, com, sizeof com);
        for (auto& n : nodes) lab::fill(c.rng, n, sizeof n);
        sys.fill(c.rng);
        g_allPass = (i % 5) == 0;
        lab::putp(sys.blk, 0, (i & 1) ? vtSysA.slot : vtSysB.slot);
        lab::putp(sys.blk, 0x98, eng);
        lab::put32(eng, 0x5D1B, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(objE)));
        lab::putp(objE, 0, vtE.slot);
        lab::putp(snd, 0, vtSnd.slot);
        lab::putp(selfObj, 0, vtSelfObj.slot);
        lab::putp(sd, 0, vtSd.slot);
        lab::putp(mem, 0, vtMem.slot);
        lab::putp(com, 0, vtCom.slot);
        lab::putp(sys.blk, 0x189C, c.rng.below(3) ? (const void*)snd : nullptr);
        const uint32_t count = c.rng.below(4);                                    // list length 0..3
        for (uint32_t k = 0; k < 3; ++k) {
            lab::putp(nodes[k], 0, vtNode.slot);
            lab::putp(nodes[k], 8, (k + 1 < count) ? (const void*)nodes[k + 1] : nullptr);
        }
        lab::putp(sys.blk, 0x170C, count ? (const void*)nodes[0] : nullptr);
        if (c.rng.below(4) == 0) lab::put32(sys.blk, 0x195B, 0xFFFFFFFFu);        // n + 1 wraps
        lab::putp(self, 0, c.rng.below(3) ? (const void*)selfObj : nullptr);
        if (c.rng.below(2)) self[0xB9C] = 0;
        sc.globalPtr(0x006A8C58, mem, 0);
        sc.globalPtr(0x006A8C5C, com, 0);
        sc.globalPtr(0x006A8C7C, c.rng.below(3) ? (void*)sd : nullptr, 0);
        const uint32_t flag = c.rng.below(3) == 0 ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32();   // low byte zero sometimes: the bool is false
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::ZEngineDataBase_MainLoop(self, nullptr, flag); });
    }
}
