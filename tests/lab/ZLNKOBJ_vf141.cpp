// Differential test: ZLNKOBJ_vf141 (0x0047E0F0) against the original code. Vtable slot 155 (RET 4) and the direct callee 0x006133E0 (thiscall, 5 stack args) are mocked; the log
// shows the order of every argument, including the two scaled floats (raw bits). The integer ranges (+0x60 / +0x64 of both objects, wrap-around cases included) and the float
// scales (special values, NaNs included) make the x87 FILD / FMUL / FSTP result visible in the log. The full EAX (last 0x006133E0 result) is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf141.cpp"

namespace {

// vtable slot 155 (RET 4): the record object -> a result; sometimes it also changes this+0x6C (the original re-reads it after every vf155 call)
uint32_t __fastcall Slot155(void* self, void*, void* obj) {
    lab::rec(155, self, obj);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::put32(self, 0x6C, lab::ret32());
    return r;
}

uint32_t rangeValue(lab::Rng& r) {
    static const uint32_t k[] = {0u, 1u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x00FFFFFFu, 0x01000001u, 0x40000000u};
    const uint32_t x = r.u32();
    return (x & 3) == 0 ? k[(x >> 2) % (sizeof k / sizeof k[0])] : r.u32();
}

} // namespace

LAB_TEST(0x0047E0F0, 131, ZLNKOBJ_vf141) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0047E0F0;
    lab::MockVT vt;
    vt.set(155, (void*)&Slot155);                                                       // RET 4: one stack arg (the record object)
    lab::CallMocks cm;
    cm.mock(0x006133E0, (void*)&lab::MockU32<0x006133E0, uint32_t, void*, uint32_t, uint32_t, uint32_t>::fn);   // RET 0x14: (r, obj, scaledBits, p, 4/0)
    cm.sites({0x0047E148, 0x0047E169});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t objA[0x80];
    alignas(16) uint8_t objB[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::putp(self, 0, vt.slot);
        lab::put32(objA, 0x60, rangeValue(c.rng));
        lab::put32(objA, 0x64, rangeValue(c.rng));
        lab::put32(objB, 0x60, rangeValue(c.rng));
        lab::put32(objB, 0x64, rangeValue(c.rng));
        if (c.rng.below(8) == 0) { lab::put32(objB, 0x60, lab::get32(objA, 0x60)); lab::put32(objB, 0x64, lab::get32(objA, 0x64)); }
        void* const b = (c.rng.below(8) == 0) ? (void*)objA : (void*)objB;               // the same object twice
        const uint32_t x = lab::specialF32(c.rng), y = lab::specialF32(c.rng);
        const uint32_t p5 = c.rng.u32(), p6 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, objA, x, b, y, p5, p6); },
                  [&] { return h2::impl::ZLNKOBJ_vf141(self, nullptr, objA, x, b, y, p5, p6); });
    }
}
