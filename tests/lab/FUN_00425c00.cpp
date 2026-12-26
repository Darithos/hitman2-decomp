// Differential test: FUN_00425c00 (0x00425C00, __thiscall, no stack arguments, plain RET; entry stub + body at 0x00425C50, queue size 308) against the original code.
// Direct calls mocked at their sites: 0x00425D40 (__thiscall, ECX = the block, no stack args), 0x004029D0 (__cdecl, one argument), the tail jump 0x00428BC0 (E9 site, __thiscall, no stack args;
// its result is the function's EAX). The owned object at this+8 has a mock vtable (slot 0 = scalar deleting destructor, one argument, RET 4). Every pointer field is zero or non-zero at random.
// Not driven (cov_waiver, see the report): 0x00425C08..0x00425C4F = INT3 filler + four separate stubs (0x00425C10, 0x00425C20, 0x00425C30, 0x00425C40) the function never reaches.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00425c00.cpp"

namespace {
static uint32_t __cdecl M_4029D0(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
}

LAB_TEST(0x00425C00, 308, FUN_00425c00) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00425C00;
    lab::CallMocks cm;
    cm.mock(0x00425D40, (void*)&lab::MockU32<0x00425D40>::fn);
    cm.mock(0x004029D0, (void*)&M_4029D0);
    cm.mock(0x00428BC0, (void*)&lab::MockU32<0x00428BC0>::fn);
    cm.sites({0x00425C60, 0x00425C66, 0x00425C7A, 0x00425C80, 0x00425CA3, 0x00425CB7, 0x00425CBD, 0x00425CD0, 0x00425CE3, 0x00425CF6, 0x00425D09, 0x00425D1C, 0x00425D2F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t obj[0x10];
    lab::MockVT vt;
    vt.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    lab::putp(obj, 0, vt.slot);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    static const uint32_t kOff[] = {0x14, 0x1C, 0x08, 0x0C, 0x18, 0x40, 0x44, 0x51, 0x55, 0x5D};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const unsigned mode = c.rng.below(8);                                    // 0: all zero, 1: all set, else per field
        for (uint32_t off : kOff) {
            const bool set = mode == 1 || (mode != 0 && c.rng.coin());
            lab::put32(self, off, set ? (c.rng.u32() | 1u) : 0u);
        }
        if (lab::get32(self, 8) != 0) lab::putp(self, 8, obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00425c00(self, nullptr); });
    }
}
