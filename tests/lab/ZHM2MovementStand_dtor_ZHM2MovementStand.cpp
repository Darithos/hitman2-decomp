// Differential test: ZHM2MovementStand_dtor_ZHM2MovementStand (0x0052A3D0, scalar deleting destructor) against the original code. Both callees are mocked: 0x0052A3F0 (__thiscall, no stack argument, plain RET; the call log records ECX)
// and 0x004029D0 (operator_delete, __cdecl, one argument; the mock logs it). EAX = this is compared in full; the flag is driven with bit 0 set/clear and the other bits random (the test is
// `test byte ptr [esp+8],1`).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2MovementStand_dtor_ZHM2MovementStand.cpp"

namespace {
void __cdecl MDelete(void* p) { lab::rec(0x004029D0, nullptr, p); }
} // namespace

LAB_TEST(0x0052A3D0, 30, ZHM2MovementStand_dtor_ZHM2MovementStand) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0052A3D0;
    lab::CallMocks cm;
    cm.mock(0x0052A3F0, (void*)&lab::MockU32<0x0052A3F0>::fn);          // __thiscall, plain RET
    cm.mock(0x004029D0, (void*)&MDelete);                               // __cdecl
    cm.sites({0x0052A3D3, 0x0052A3E0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZHM2MovementStand_dtor_ZHM2MovementStand(self, nullptr, flags); });
    }
}
