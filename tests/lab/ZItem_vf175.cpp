// Differential test: ZItem_vf175 (0x00474370) against the original code. vcall slot 174 (0x2B8) returns an owner pointer (null half of the time, else a pointer to a mock
// block). Null: direct call 0x005C2BE0 (mock: writes the whole 36-byte matrix region scripted, logs ECX), then the three dwords of *v are zeroed and EAX = v (the second
// argument). Non-null: tail jump `mov ecx,[eax+8]; jmp 0x005BCCA0` (mock: logs ECX and both stack arguments, scripted full EAX). Compared: full EAX, call log, post-state of
// all blocks (this, owners, matrix, vector).
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItem_vf175.cpp"

namespace {
uint32_t __fastcall M5C2BE0(void* m, void*) {                      // matrix identity initialiser: the real one writes +0x00..+0x20
    lab::rec(0x005C2BE0, m);
    for (int off = 0; off < 36; off += 4) lab::put32(m, off, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00474370, 56, ZItem_vf175) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x00474370;
    lab::MockVT vt;
    vt.set(174, (void*)&lab::MockPtr<174>::fn);
    lab::CallMocks cm;
    cm.mock(0x005C2BE0, (void*)&M5C2BE0);
    cm.mock(0x005BCCA0, (void*)&lab::MockU32<0x005BCCA0, void*, void*>::fn);
    cm.sites({0x00474380, 0x004743A3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t own1[0x20];
    alignas(16) uint8_t own2[0x20];
    alignas(16) uint8_t m[0x40];
    alignas(16) uint8_t v[0x20];
    lab::g_retPtrs = {nullptr, own1, nullptr, own2};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(own1, sizeof own1);
    sc.add(own2, sizeof own2);
    sc.add(m, sizeof m);
    sc.add(v, sizeof v);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, own1, sizeof own1);
        lab::fill(c.rng, own2, sizeof own2);
        lab::fill(c.rng, m, sizeof m);
        lab::fill(c.rng, v, sizeof v);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, m, v); }, [&] { return h2::impl::ZItem_vf175(self, nullptr, m, v); });
    }
    lab::g_retPtrs.clear();
}
