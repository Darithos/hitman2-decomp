// Differential test: FUN_005e1b20 (0x005E1B20) against the original code. __thiscall, one stack argument (the stream object), RET 4, EAX = the count read last. `this` and the entry values are
// mock objects whose slot 14 (no argument) returns a random value AND randomly swaps the stream's vtable pointer between two tables (vtA / vtB, each with its own slot-0 mock): the original
// reads the stream's vtable once BEFORE the vf14 call and calls slot 0 through that cached pointer, so a version that re-reads it afterwards logs a different slot-0 mock. Value slot 15
// takes the stream. 0x005DEC70 (thiscall on the stream, 1 argument, RET 4) is mocked at 0x005E1B6F.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e1b20.cpp"

namespace {
alignas(16) uint8_t k1b20_self[0x40], k1b20_arr[0x80], k1b20_objs[4][0x40], k1b20_stream[0x20];
lab::MockVT k1b20_thisVt, k1b20_valVt, k1b20_vtA, k1b20_vtB;
uint32_t __fastcall k1b20_Vf14(void* self, void*) {
    lab::rec(14, self);
    if (lab::ret32() % 2) lab::putp(k1b20_stream, 0, k1b20_vtA.slot); else lab::putp(k1b20_stream, 0, k1b20_vtB.slot);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005E1B20, 99, FUN_005e1b20) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x005E1B20;
    k1b20_thisVt.set(14, (void*)&k1b20_Vf14);
    k1b20_valVt.set(14, (void*)&k1b20_Vf14);
    k1b20_valVt.set(15, (void*)&lab::MockU32<15, void*>::fn);
    k1b20_vtA.set(0, (void*)&lab::MockU32<100, uint32_t>::fn);
    k1b20_vtB.set(0, (void*)&lab::MockU32<200, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x005DEC70, (void*)&lab::MockU32<0x005DEC70, uint32_t>::fn);
    cm.sites({0x005E1B6F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(k1b20_self, sizeof k1b20_self);
    sc.add(k1b20_arr, sizeof k1b20_arr);
    sc.add(k1b20_objs, sizeof k1b20_objs);
    sc.add(k1b20_stream, sizeof k1b20_stream);

    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, k1b20_self, sizeof k1b20_self);
        lab::fill(c.rng, k1b20_arr, sizeof k1b20_arr);
        lab::fill(c.rng, k1b20_objs, sizeof k1b20_objs);
        lab::fill(c.rng, k1b20_stream, sizeof k1b20_stream);
        lab::putp(k1b20_self, 0, k1b20_thisVt.slot);
        for (auto& o : k1b20_objs) lab::putp(o, 0, k1b20_valVt.slot);
        lab::putp(k1b20_stream, 0, (c.rng.u32() % 2) ? k1b20_vtA.slot : k1b20_vtB.slot);
        const uint32_t count = c.rng.u32() % 7;
        for (uint32_t k = 0; k < count; ++k) {
            const bool t4 = c.rng.u32() % 3 != 0;
            lab::put32(k1b20_arr, 8 * k + 4, t4 ? 4u : [&] { const uint32_t x = c.rng.u32() & 0xFFu; return x == 4u ? 5u : x; }());
            if (t4) lab::putp(k1b20_arr, 8 * k, k1b20_objs[c.rng.u32() % 4]);
        }
        lab::putp(k1b20_self, 0xC, k1b20_arr);
        lab::put32(k1b20_self, 0x14, count);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(k1b20_self, nullptr, k1b20_stream); },
                  [&] { return h2::impl::FUN_005e1b20(k1b20_self, nullptr, k1b20_stream); });
    }
}
