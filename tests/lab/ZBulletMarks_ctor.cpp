// Differential test: ZBulletMarks_ctor (0x0044D490) against the original code. The base constructor 0x0044BFB0 (__thiscall, 3 stack args, call site 0x0044D4A6) is mocked by a
// function that logs this + the three arguments and scribbles random dwords over every field and table the constructor later overwrites (vtable, +0x18..+0x20, +0x40..+0x54, both
// tables), so the order "callee first, then the stores" is proven and the zero fills must really clear. The object arena is 0xA00 bytes (the ctor touches up to +0x958) filled with
// random bytes; the zero fills' end boundaries are checked by sentinel bytes just outside both tables (the post-state compares the whole arena). The result must be `this` (full EAX).
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZBulletMarks_ctor.cpp"

namespace {
uint32_t __fastcall BaseCtorMock(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x0044BFB0u, self, a, b, c);
    uint8_t* p = (uint8_t*)self;
    for (int off : {0x00, 0x18, 0x1C, 0x20, 0x40, 0x44, 0x48, 0x4C, 0x50, 0x54}) lab::put32(p, off, lab::ret32());
    for (int off = 0x58; off < 0x258; off += 4) lab::put32(p, off, lab::ret32() | 1u);       // never zero: a missing clear shows
    for (int off = 0x8D8; off < 0x958; off += 4) lab::put32(p, off, lab::ret32() | 1u);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0044D490, 133, ZBulletMarks_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);              // RET 12
    const Fn original = (Fn)0x0044D490;
    lab::CallMocks cm;
    cm.mock(0x0044BFB0, (void*)&BaseCtorMock);
    cm.sites({0x0044D4A6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t arena[0xA10];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        uint8_t* const self = arena + (i % 5 == 0 ? 3 : 0) + (i % 3 == 0 ? 0x10 : 0);     // aligned and unaligned `this`
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), cc = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, cc); }, [&] { return h2::impl::ZBulletMarks_ctor(self, nullptr, a, b, cc); });
    }
}
