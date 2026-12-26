// Differential test: FUN_005e12b0 (0x005E12B0, __thiscall, two stack arguments, RET 8). Mocked: the virtual slot 23 of a1 (writes a count 0..4 through its pointer argument, i.e. the address of
// the original's stack slot), 0x005E1310 (thiscall RET 4, writes nothing in the mock) and 0x005EAD10 (thiscall RET 12). The array pointer at [this+0xc] points at test memory.
// LIMIT: the real callees never run; slot 23's pop count (RET 4) and the count write-back are the mock's reading of the original's use of the slot (a1's class is unknown).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e12b0.cpp"

namespace {
uint32_t __fastcall m1310(void* s, void*, uint32_t*) { lab::rec(0x005E1310, s); return lab::ret32(); }   // the slot address is a stack address: not logged
uint32_t __fastcall m23(void* s, void*, uint32_t* p) { lab::rec(23, s); *p = lab::ret32() % 5; return lab::ret32(); }
}

LAB_TEST(0x005E12B0, 88, FUN_005e12b0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005E12B0;
    lab::CallMocks cm;
    cm.mock(0x005E1310, (void*)&m1310);
    cm.mock(0x005EAD10, (void*)&lab::MockU32<0x005EAD10, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005E12CF, 0x005E12F3});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(23, (void*)&m23);
    alignas(16) uint8_t self[0x30], obj[0x20], arr[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0xc, arr);
        lab::put32(self, 0x14, c.rng.below(8));
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj, a2); }, [&] { return h2::impl::FUN_005e12b0(self, nullptr, obj, a2); });
    }
}
