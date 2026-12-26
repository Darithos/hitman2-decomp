// Differential test: CHM2Slider_vf005 (0x00534550) against the original code. Lab v2: both direct calls are mocked: 0x004C3870 (base write, __thiscall, ECX = this, 1 stack arg, RET 4)
// and 0x00533D30 (member-block write, __thiscall, ECX = this+0xE9, 1 stack arg, RET 4). The base mock's result has AL == 0 about half of the time and RANDOM upper 24 bits in both
// cases: the original tests only AL (JNZ) and on the early path returns the whole EAX, so a version that tests or returns less than 32 bits is caught. EAX is compared in all 32 bits.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CHM2Slider_vf005.cpp"

namespace {
uint32_t __fastcall MockBase(void* self, void*, uint32_t stream) {
    lab::rec(0x004C3870, self, stream);
    uint32_t r = lab::ret32();
    if (r & 1) r &= 0xFFFFFF00u;                 // AL == 0, upper 24 bits random
    else if ((r & 0xFF) == 0) r |= 0x55u;        // AL != 0 (any non-zero byte), upper 24 bits random
    return r;
}
} // namespace

LAB_TEST(0x00534550, 40, CHM2Slider_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00534550;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x004C3870, (void*)&MockBase);
    cm.mock(0x00533D30, (void*)&lab::MockU32<0x00533D30, U>::fn);
    cm.sites({0x00534559, 0x0053456E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const U stream = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CHM2Slider_vf005(self, nullptr, reinterpret_cast<void*>(static_cast<uintptr_t>(stream))); });
    }
}
