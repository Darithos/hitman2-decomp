// Differential test: CElevatorIndicator_Load (0x004D3D40) against the original code. __thiscall, RET 4; AL = 1, bits 8..31 = the EAX of the last call.
// Mocked callees (Lab v2): 0x0042BDE0 read-a-dword-into-pointer __thiscall(stream, POINTER) RET 4, called 5 times (sites 004D3D57 / D62 / D6D / D78 / D86);
// 0x0042BEE0 read-0x24-bytes-into-pointer __thiscall(stream, POINTER) RET 4 (site 004D3D94). The mocks log the stream and the pointer and WRITE scripted bytes through it
// (4 resp. 36 bytes), so the post-state of `this` shows whether the right fields were passed; both return a random full EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CElevatorIndicator_Load.cpp"

namespace {
uint32_t __fastcall MockD(void* self, void*, uint32_t p) {
    lab::rec(0x0042BDE0, self, p);
    lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall MockB(void* self, void*, uint32_t p) {
    lab::rec(0x0042BEE0, self, p);
    for (unsigned k = 0; k < 0x24; k += 4) lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), k, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004D3D40, 96, CElevatorIndicator_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D3D40;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&MockD);
    cm.mock(0x0042BEE0, (void*)&MockB);
    cm.sites({0x004D3D57, 0x004D3D62, 0x004D3D6D, 0x004D3D78, 0x004D3D86, 0x004D3D94});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t strm[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        if ((i % 7) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        if ((i % 11) == 0) lab::put32(self, 8, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); },
                  [&] { return h2::impl::CElevatorIndicator_Load(self, nullptr, strm); });
    }
}
