// Differential test: FUN_0048bdd0 (0x0048BDD0, __thiscall, two stack arguments (first unused) = the reader, RET 8). Direct callees (all __thiscall, no stack arg): 0x005C1240 (float in ST0), 0x005C1430 (full
// EAX), 0x005C1530 twice (AX stored). Virtual calls: slot 21 of this's own vtable (1 arg, pops 4, constant 0.5f) and slot 33 of the owner object at this+0x6E (2 pointer args, pops 8; the mock writes
// random bytes through BOTH pointers, so the three dword copies and the order matter). EAX compared in full (= the dword at this+0x7E after the slot call).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0048bdd0.cpp"

namespace {
uint32_t __fastcall bdd_V33(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(33, self, a, b);
    for (uint32_t k = 0; k < 12; k += 4) { lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(a)), k, lab::ret32()); lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(b)), k, lab::ret32()); }
    return lab::ret32();
}
}

LAB_TEST(0x0048BDD0, 122, FUN_0048bdd0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x0048BDD0;
    lab::CallMocks cm;
    cm.mock(0x005C1240, (void*)&lab::MockF32<0x005C1240>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x005C1530, (void*)&lab::MockU32<0x005C1530>::fn);
    cm.sites({0x0048BDE4, 0x0048BDEE, 0x0048BDFB, 0x0048BE09});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t owner[0x40];
    alignas(16) uint8_t reader[0x40];
    lab::MockVT vtSelf, vtOwner;
    vtSelf.set(21, (void*)&lab::MockU32<21, uint32_t>::fn);
    vtOwner.set(33, (void*)&bdd_V33);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(reader, sizeof reader);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, reader, sizeof reader);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(owner, 0, vtOwner.slot);
        lab::putp(self, 0x6E, owner);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, reader); }, [&] { return h2::impl::FUN_0048bdd0(self, nullptr, a1, reader); });
    }
}
