// Differential test: FUN_005984b0 (0x005984B0). __thiscall, one stack argument (the load stream), RET 4. Fourteen direct calls to 0x0042BDE0 (ZLoadGame::operator>>(int*): __thiscall, one pointer
// argument, RET 4) are mocked at their 14 sites; the mock logs ECX and the pointer and WRITES a scripted dword through it (the real callee does), so the post-state shows whether each pointer
// is right. EAX = (last call result & 0xFFFFFF00) | 1 is compared in full. Run at FNLAB_PC 24 / 53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005984b0.cpp"

namespace {
uint32_t __fastcall t84b0_MDE0(void* ecxIn, void*, uint32_t* p) {
    lab::rec(0x0042BDE0, ecxIn, p);
    *p = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005984B0, 166, FUN_005984b0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005984B0;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&t84b0_MDE0);
    cm.sites({0x005984BB, 0x005984C6, 0x005984D1, 0x005984DC, 0x005984E7, 0x005984F2, 0x005984FD, 0x00598508, 0x00598513, 0x0059851E, 0x00598529, 0x00598534, 0x0059853F, 0x0059854A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_005984b0(self, nullptr, stream); });
    }
}
