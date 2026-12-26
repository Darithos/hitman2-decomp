// Differential test: ZMoveOnSpline_vf082 (0x00592600) against the original code. Lab v2 + global 0x006A8C64 (g_pSysInterface, lab::SysIf; +0x189C = the "string system" object, null or a mock; +0x98 = engine).
//   this vtable: slot 67 (RET 16, four args), 171 (RET 8), 16 (RET 4; its full EAX is the function's result). Direct calls mocked: 0x00425D50, 0x005BDED0 (name pointer), 0x005B2020 (register call
//   ECX = name, EDX = pattern address, plain RET: 0 = match for 25 %), 0x00424300 (a pool pointer), 0x005BC210 (RET 4). Objects: [g+0x189C] slot 24 (NAKED pass-through, RET 8: its result is STORED into
//   this+0x177 / +0x17F, EAX at the call = [this+0xEA]); the node objects at node+0x54 slot 115 (AL result, junk above); [this+0xE2] and [this+0xE6] slot 1 (NAKED pass-through, RET 4; the E6 result is
//   dereferenced `mov [eax+4],0`, EAX at the call = the 0x00424300 result: pointers into the pool, or the entry EAX unchanged half of the time). The child list at this+0x50 has 0..3 nodes.
//   The vtable pointer of the +0xE2/+0xE6 objects is read BEFORE the 0x00424300 call by the original (the objects' vtables never change in the test, the call order and arguments are compared).
//   Full EAX compared; the pool memory shows the `[eax+4] = 0` store and the +0xDE / +0x177 / +0x17F stores.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZMoveOnSpline_vf082.cpp"

namespace {
alignas(16) uint8_t g_pool[4][0x40];

uint32_t __fastcall M5B2020(uint32_t a, uint32_t b) {                // ECX = candidate name, EDX = pattern
    lab::rec(0x005B2020, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r & 3) ? r : 0u;
}
uint32_t __cdecl H24(void* self, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(24u, self, a, b);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M24() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H24
        add  esp, 16
        ret  8
    }
}
uint32_t __cdecl H1(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(1u, self, a);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : (uint32_t)(uintptr_t)lab::retPtr();
}
__declspec(naked) void M1() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H1
        add  esp, 12
        ret  4
    }
}
}

LAB_TEST(0x00592600, 376, ZMoveOnSpline_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00592600;
    lab::CallMocks cm;
    cm.mock(0x00425D50, (void*)&lab::MockU32<0x00425D50>::fn);
    cm.mock(0x005BDED0, (void*)&lab::MockPtr<0x005BDED0>::fn);
    cm.mock(0x005B2020, (void*)&M5B2020);
    cm.mock(0x00424300, (void*)&lab::MockPtr<0x00424300, uint32_t>::fn);
    cm.mock(0x005BC210, (void*)&lab::MockU32<0x005BC210, uint32_t>::fn);
    cm.sites({0x00592616, 0x00592687, 0x00592693, 0x005926BC, 0x005926C9, 0x005926D5, 0x005926E0, 0x005926E9, 0x00592703, 0x00592714, 0x00592720, 0x0059272B, 0x00592734, 0x0059274D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtG, vtNode, vtE;
    vtSelf.set(67, (void*)&lab::MockU32<67, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vtSelf.set(171, (void*)&lab::MockU32<171, uint32_t, uint32_t>::fn);
    vtSelf.set(16, (void*)&lab::MockU32<16, uint32_t>::fn);
    vtG.set(24, (void*)&M24);
    vtNode.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    vtE.set(1, (void*)&M1);
    alignas(16) uint8_t self[0x200], nodes[3][0x70], nodeObj[3][0x40], objE2[0x40], objE6[0x40], objG[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(nodes, sizeof nodes);
    sc.add(nodeObj, sizeof nodeObj);
    sc.add(objE2, sizeof objE2);
    sc.add(objE6, sizeof objE6);
    sc.add(objG, sizeof objG);
    sc.add(g_pool, sizeof g_pool);
    sys.declare(sc);
    lab::g_retPtrs = {g_pool[0], g_pool[1], g_pool[2], g_pool[3]};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, nodes, sizeof nodes);
        lab::fill(c.rng, nodeObj, sizeof nodeObj);
        lab::fill(c.rng, objE2, sizeof objE2);
        lab::fill(c.rng, objE6, sizeof objE6);
        lab::fill(c.rng, objG, sizeof objG);
        lab::fill(c.rng, g_pool, sizeof g_pool);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(objG, 0, vtG.slot);
        lab::putp(objE2, 0, vtE.slot);
        lab::putp(objE6, 0, vtE.slot);
        lab::putp(self, 0xE2, objE2);
        lab::putp(self, 0xE6, objE6);
        lab::putp(sys.blk, 0x189C, (c.rng.u32() & 3) ? (void*)objG : nullptr);
        const unsigned count = c.rng.below(5);                               // 0 = empty list, 1..3 nodes (4 -> 3)
        const unsigned n = count > 3 ? 3 : count;
        lab::putp(self, 0x50, n ? (void*)nodes[0] : nullptr);
        for (unsigned k = 0; k < 3; ++k) {
            lab::putp(nodes[k], 0x54, nodeObj[k]);
            lab::putp(nodes[k], 0x60, (k + 1 < n) ? (void*)nodes[k + 1] : nullptr);
            lab::putp(nodeObj[k], 0, vtNode.slot);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZMoveOnSpline_vf082(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
