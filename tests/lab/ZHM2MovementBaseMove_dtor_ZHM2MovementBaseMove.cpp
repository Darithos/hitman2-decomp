// Differential test: ZHM2MovementBaseMove_dtor_ZHM2MovementBaseMove (0x00529320, scalar deleting destructor) against the original code. Both callees are mocked: 0x00529340 (__thiscall, no stack argument, plain RET; the call log records ECX)
// and 0x004029D0 (operator_delete, __cdecl, one argument; the mock logs it). EAX = this is compared in full; the flag is driven with bit 0 set/clear and the other bits random (the test is
// `test byte ptr [esp+8],1`).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2MovementBaseMove_dtor_ZHM2MovementBaseMove.cpp"

namespace {
void __cdecl MDelete(void* p) { lab::rec(0x004029D0, nullptr, p); }
} // namespace

LAB_TEST(0x00529320, 30, ZHM2MovementBaseMove_dtor_ZHM2MovementBaseMove) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00529320;
    lab::CallMocks cm;
    cm.mock(0x00529340, (void*)&lab::MockU32<0x00529340>::fn);          // __thiscall, plain RET
    cm.mock(0x004029D0, (void*)&MDelete);                               // __cdecl
    cm.sites({0x00529323, 0x00529330});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZHM2MovementBaseMove_dtor_ZHM2MovementBaseMove(self, nullptr, flags); });
    }
}
