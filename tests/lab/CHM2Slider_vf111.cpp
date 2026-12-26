// Differential test: CHM2Slider_vf111 (0x005344F0) against the original code. Lab v2: the two direct calls are mocked: 0x004C30E0 (base copy, __thiscall, ECX = this, 1 stack arg) and
// 0x00533D10 (member-block copy, __thiscall, ECX = this+0xE9, arg = src+0xE9). The virtual call src.vf115(0x10042C) (slot 115) is a vtable mock whose result has AL == 0 about half of
// the time and RANDOM upper 24 bits in both cases: the original tests only AL (JZ) and on the early path returns the whole EAX, so a version that tests or returns less than 32 bits
// is caught. The remaining slots of the mock vtable trap. EAX is compared in all 32 bits.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CHM2Slider_vf111.cpp"

namespace {
uint32_t __fastcall MockIsKind(void* self, void*, uint32_t id) {
    lab::rec(115, self, id);
    uint32_t r = lab::ret32();
    if (r & 1) r &= 0xFFFFFF00u;                 // AL == 0, upper 24 bits random
    else if ((r & 0xFF) == 0) r |= 0x55u;        // AL != 0 (any non-zero byte), upper 24 bits random
    return r;
}
} // namespace

LAB_TEST(0x005344F0, 56, CHM2Slider_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005344F0;
    typedef uint32_t U;
    lab::MockVT vt;
    vt.set(115, (void*)&MockIsKind);
    lab::CallMocks cm;
    cm.mock(0x004C30E0, (void*)&lab::MockU32<0x004C30E0, U>::fn);
    cm.mock(0x00533D10, (void*)&lab::MockU32<0x00533D10, U>::fn);
    cm.sites({0x005344F9, 0x0053451E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    alignas(16) uint8_t src[0x120];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::putp(src, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::CHM2Slider_vf111(self, nullptr, src); });
    }
}
