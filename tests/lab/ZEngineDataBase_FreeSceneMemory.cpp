// Differential test: ZEngineDataBase_FreeSceneMemory (0x00422E20) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf: two alternating mock vtables with slot 4 =
// `call [eax+0x10]` and slot 3 = the tail `jmp [eax+0xC]`; the engine object at sys+0x98 is replaced by a 0x6000-byte block so that the unaligned pointer at engine+0x5D1B is readable).
// Mock objects: the sound-style object at [sys+0x18A0] (+0x1C -> objC slot 4, +0x18 -> objD slot 9, each possibly null), the list at [sys+0x170C] (0..3 nodes, slots 28 and 4, next at +8),
// the object at [engine+0x5D1B] (slot 2), this->8 (slot 0 with the argument 1, RET 4) and the object EMBEDDED at this+0x1C4B (vtable pointer stored there, slot 3). All the direct callees are
// mocked at their call sites (0x00422DC0, 0x00420070, 0x0041FD30, 0x0041FD80, 0x00414090, 0x00420B20, 0x0041CDB0, 0x0041F280, 0x0041FD00 as __thiscall RET 0 mocks, 0x004029D0 as a cdecl
// 1-argument mock at its four call sites); this->0xBA1/0xBA5/0x1C47/0x40/8 are zero or non-zero to take every branch. The tail slot 3 mock is a NAKED pass-through that logs ECX and returns, half of
// the time (always in one case of five), its ENTRY EAX unchanged: the vtable pointer, like the real 0x00414010. The full 32-bit EAX is compared. Not driven: null [sys+0x18A0] and null
// [engine+0x5D1B] (the original dereferences them unchecked).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_FreeSceneMemory.cpp"

namespace {
bool g_allPass = false;
uint32_t __cdecl H3(void* ecxv, uint32_t eaxIn) {
    lab::rec(3u, ecxv);
    const uint32_t r = lab::ret32();
    return (g_allPass || (r & 1)) ? eaxIn : lab::ret32();
}
__declspec(naked) void MSlot3() {            // __thiscall, no stack arguments, RET 0
    __asm {
        push eax
        push ecx
        call H3
        add  esp, 8
        ret
    }
}
uint32_t __cdecl MFree(uint32_t p) {         // 0x004029D0: cdecl, 1 argument
    lab::rec(0x004029D0u, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00422E20, 337, ZEngineDataBase_FreeSceneMemory) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00422E20;
    lab::CallMocks cm;
    cm.mock(0x00422DC0, (void*)&lab::MockU32<0x00422DC0>::fn);
    cm.mock(0x00420070, (void*)&lab::MockU32<0x00420070>::fn);
    cm.mock(0x0041FD30, (void*)&lab::MockU32<0x0041FD30>::fn);
    cm.mock(0x0041FD80, (void*)&lab::MockU32<0x0041FD80>::fn);
    cm.mock(0x00414090, (void*)&lab::MockU32<0x00414090>::fn);
    cm.mock(0x00420B20, (void*)&lab::MockU32<0x00420B20>::fn);
    cm.mock(0x0041CDB0, (void*)&lab::MockU32<0x0041CDB0>::fn);
    cm.mock(0x0041F280, (void*)&lab::MockU32<0x0041F280>::fn);
    cm.mock(0x0041FD00, (void*)&lab::MockU32<0x0041FD00>::fn);
    cm.mock(0x004029D0, (void*)&MFree);
    cm.sites({0x00422E31, 0x00422E5B, 0x00422E74, 0x00422E84, 0x00422E8B, 0x00422EA9, 0x00422ECE, 0x00422EDE, 0x00422F1B, 0x00422F22, 0x00422F29, 0x00422F41, 0x00422F5F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSysA, vtSysB, vtC, vtD, vtE, vtF, vtG, vtN;
    for (lab::MockVT* v : {&vtSysA, &vtSysB}) {
        v->set(4, (void*)&lab::MockU32<4>::fn);
        v->set(3, (void*)&MSlot3);
    }
    vtC.set(4, (void*)&lab::MockU32<4>::fn);
    vtD.set(9, (void*)&lab::MockU32<9>::fn);
    vtE.set(2, (void*)&lab::MockU32<2>::fn);
    vtF.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    vtG.set(3, (void*)&lab::MockU32<3>::fn);
    vtN.set(28, (void*)&lab::MockU32<28>::fn);
    vtN.set(4, (void*)&lab::MockU32<4>::fn);
    lab::SysIf sys;
    alignas(16) uint8_t self[0x1D00];
    alignas(16) uint8_t eng[0x6000];
    alignas(16) uint8_t blkA[0x100];
    alignas(16) uint8_t objC[0x40], objD[0x40], objE[0x40], objF[0x40];
    alignas(16) uint8_t nodes[3][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(eng, sizeof eng);
    sc.add(blkA, sizeof blkA);
    sc.add(objC, sizeof objC);
    sc.add(objD, sizeof objD);
    sc.add(objE, sizeof objE);
    sc.add(objF, sizeof objF);
    for (auto& n : nodes) sc.add(n, sizeof n);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, eng, sizeof eng);
        lab::fill(c.rng, blkA, sizeof blkA);
        lab::fill(c.rng, objC, sizeof objC);
        lab::fill(c.rng, objD, sizeof objD);
        lab::fill(c.rng, objE, sizeof objE);
        lab::fill(c.rng, objF, sizeof objF);
        for (auto& n : nodes) lab::fill(c.rng, n, sizeof n);
        sys.fill(c.rng);
        g_allPass = (i % 5) == 0;
        lab::putp(sys.blk, 0, (i & 1) ? vtSysA.slot : vtSysB.slot);
        lab::putp(sys.blk, 0x98, eng);
        lab::putp(sys.blk, 0x18A0, blkA);
        lab::putp(blkA, 0x1C, c.rng.below(3) ? (const void*)objC : nullptr);
        lab::putp(blkA, 0x18, c.rng.below(3) ? (const void*)objD : nullptr);
        lab::putp(objC, 0, vtC.slot);
        lab::putp(objD, 0, vtD.slot);
        lab::putp(objE, 0, vtE.slot);
        lab::putp(objF, 0, vtF.slot);
        lab::put32(eng, 0x5D1B, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(objE)));
        const uint32_t count = c.rng.below(4);                                  // list length 0..3
        for (uint32_t k = 0; k < 3; ++k) {
            lab::putp(nodes[k], 0, vtN.slot);
            lab::putp(nodes[k], 8, (k + 1 < count) ? (const void*)nodes[k + 1] : nullptr);
        }
        lab::putp(sys.blk, 0x170C, count ? (const void*)nodes[0] : nullptr);
        lab::putp(self, 8, c.rng.below(3) ? (const void*)objF : nullptr);
        for (uint32_t off : {0xBA1u, 0xBA5u, 0x1C47u, 0x40u})
            if (c.rng.below(3) == 0) lab::put32(self, off, 0);
        lab::putp(self, 0x1C4B, vtG.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_FreeSceneMemory(self, nullptr); });
    }
}
