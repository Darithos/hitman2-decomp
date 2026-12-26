// Differential test: ZCameraOverlay_vf082 (0x004481E0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h): sys+0x18A0 -> object A, A+0x18 -> a
// receiver with a mock vtable whose slot 52 (vtable +0xD0, one stack arg) is a NAKED mock that sometimes returns its ENTRY EAX unchanged (= the argument, a valid rect pointer or NULL),
// else NULL or a rect block (word fields +0xC/+0xE random incl. 0xFFFF). The allocator 0x004DFA10 (__cdecl) is mocked: size 8 -> block A (header), any other size -> block B (the cells).
// this+0x88 / this+0x8C are small (cell counts 0..9, 0 included: the empty-array path), the cells (0x44 bytes each, written field by field) and the header are compared in the post-state.
// The return value (arr + 0x44*n) is compared as a full EAX. x87: only exact FILD/FSTP of 16-bit values.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZCameraOverlay_vf082.cpp"

namespace {
alignas(16) uint8_t g_hdr[0x20];
alignas(16) uint8_t g_cells[0x400];
uint32_t g_rectA, g_rectB;
uint32_t __cdecl MAlloc(uint32_t size) {
    lab::rec(0x004DFA10u, nullptr, size);
    (void)lab::ret32();
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(size == 8 ? static_cast<void*>(g_hdr) : static_cast<void*>(g_cells)));
}
uint32_t __cdecl HSlot52(void* ecxv, uint32_t eaxIn, uint32_t a0) {
    lab::rec(52, ecxv, a0);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0:
    case 1: return eaxIn;                                                  // returns without writing EAX (the argument: a valid pointer or NULL)
    case 2: return 0u;
    default: return (r & 4) ? g_rectA : g_rectB;
    }
}
__declspec(naked) void MSlot52() {                                         // __thiscall(ecx, a0), RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HSlot52
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004481E0, 221, ZCameraOverlay_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004481E0;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.sites({0x00448237, 0x00448253});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t objD[0x80];                                        // [this+8]: +0x68 holds the lookup argument
    alignas(16) uint8_t objA[0x40];                                        // [sys+0x18A0]: +0x18 holds the receiver
    alignas(16) uint8_t recv[0x40];
    alignas(16) uint8_t rectA[0x20];
    alignas(16) uint8_t rectB[0x20];
    lab::SysIf sys;
    lab::MockVT vtRecv;
    vtRecv.set(52, (void*)&MSlot52);
    g_rectA = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rectA));
    g_rectB = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rectB));
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objD, sizeof objD);
    sc.add(objA, sizeof objA);
    sc.add(recv, sizeof recv);
    sc.add(rectA, sizeof rectA);
    sc.add(rectB, sizeof rectB);
    sc.add(g_hdr, sizeof g_hdr);
    sc.add(g_cells, sizeof g_cells);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objD, sizeof objD);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, recv, sizeof recv);
        lab::fill(c.rng, rectA, sizeof rectA);
        lab::fill(c.rng, rectB, sizeof rectB);
        lab::fill(c.rng, g_hdr, sizeof g_hdr);
        lab::fill(c.rng, g_cells, sizeof g_cells);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x18A0, objA);
        lab::putp(objA, 0x18, recv);
        lab::putp(recv, 0, vtRecv.slot);
        lab::putp(self, 0x8, objD);
        const uint32_t pick = c.rng.below(3);
        lab::put32(objD, 0x68, pick == 0 ? 0u : pick == 1 ? g_rectA : g_rectB);   // the argument = a valid rect pointer or NULL (returned as is by the pass-through mock)
        lab::put32(self, 0x88, c.rng.below(4));
        lab::put32(self, 0x8C, c.rng.below(4) == 0 ? 0u : 1 + c.rng.below(3));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCameraOverlay_vf082(self, nullptr); });
    }
}
