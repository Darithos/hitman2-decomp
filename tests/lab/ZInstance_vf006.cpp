// Differential test: ZInstance_vf006 (0x004423C0, load) against the original code. Two direct calls are mocked: 0x0043F130(this, stream) (__thiscall, RET 4) and 0x0042BDE0(stream, int* dst)
// (ZLoadGame::operator>>(int*), __thiscall on the stream, RET 4; the mock stores a scripted dword through the pointer, so the post-state proves that this+0x5C was passed). The original
// ends with `mov al, 1`, so EAX is (scripted result of the second call & 0xFFFFFF00) | 1; the lab compares all 32 bits.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZInstance_vf006.cpp"

namespace {
uint32_t __fastcall Mock_42BDE0(void* self, void*, uint32_t dst) {
    lab::rec(0x0042BDE0, self, dst);
    lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(dst)), 0, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004423C0, 32, ZInstance_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004423C0;
    lab::CallMocks cm;
    cm.mock(0x0043F130, (void*)&lab::MockU32<0x0043F130, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&Mock_42BDE0);
    cm.sites({0x004423C9, 0x004423D4});                                              // the two calls inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZInstance_vf006(self, nullptr, stream); });
    }
}
