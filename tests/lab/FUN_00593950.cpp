// Differential test: FUN_00593950 (0x00593950, __thiscall, one stack argument (ZSaveGame*), RET 4) against the original code. All of EAX compared.
// Every direct callee is a __thiscall with one stack argument (RET 4). The read operators on `save` (0x0042BEA0 vector: 12 bytes, 0x0042BEE0 matrix: 36 bytes,
// 0x0042BDE0 dword / 0x0042C0E0 ZGEOM*: 4 bytes) are mocks that log ECX and the destination pointer and write scripted bytes there (so the post-state shows a wrong
// destination); the sub-object Load methods 0x00597D70 / 0x00596C50 / 0x00596970 are MockU32 (log ECX and the argument, random EAX). The this block is random.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00593950.cpp"

namespace {
template <uint32_t ADDR, unsigned N> struct f3950_Rd {
    static uint32_t __fastcall fn(void* self, void*, uint8_t* p) {
        lab::rec(ADDR, self, p);
        for (unsigned i = 0; i < N; ++i) p[i] = (uint8_t)lab::ret32();
        return lab::ret32();
    }
};
} // namespace

LAB_TEST(0x00593950, 487, FUN_00593950) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00593950;
    lab::CallMocks cm;
    cm.mock(0x0042BEA0, (void*)&f3950_Rd<0x0042BEA0, 12>::fn);
    cm.mock(0x0042BEE0, (void*)&f3950_Rd<0x0042BEE0, 36>::fn);
    cm.mock(0x0042BDE0, (void*)&f3950_Rd<0x0042BDE0, 4>::fn);
    cm.mock(0x0042C0E0, (void*)&f3950_Rd<0x0042C0E0, 4>::fn);
    cm.mock(0x00597D70, (void*)&lab::MockU32<0x00597D70, uint32_t>::fn);
    cm.mock(0x00596C50, (void*)&lab::MockU32<0x00596C50, uint32_t>::fn);
    cm.mock(0x00596970, (void*)&lab::MockU32<0x00596970, uint32_t>::fn);
    cm.sites({0x0059395D, 0x00593968, 0x00593973, 0x0059397E, 0x00593989, 0x00593994, 0x0059399F, 0x005939AA, 0x005939B5, 0x005939C0, 0x005939CB,
              0x005939D6, 0x005939E1, 0x005939EC, 0x005939F7, 0x00593A02, 0x00593A0D, 0x00593A18, 0x00593A26, 0x00593A34, 0x00593A42, 0x00593A50,
              0x00593A5E, 0x00593A6C, 0x00593A7A, 0x00593A88, 0x00593A96, 0x00593AA4, 0x00593AB2, 0x00593AC5, 0x00593AE3, 0x00593B03, 0x00593B23});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0xD00];
    alignas(16) uint8_t save[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(save, sizeof save);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, save, sizeof save);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, save); }, [&] { return h2::impl::FUN_00593950(self, nullptr, save); });
    }
}
