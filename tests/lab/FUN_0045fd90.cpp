// Differential test: FUN_0045fd90 (0x0045FD90, scalar deleting destructor, __thiscall, RET 4) against the original code. Both callees are mocked: 0x004216C0 (the `jmp 0x005B3490` thunk to the
// destructor body: __thiscall, no stack argument, plain RET; the call log records ECX) and 0x004029D0 (operator_delete, __cdecl, one argument; the mock logs it). EAX = this is compared in
// full (the mocks return random EAX values); bit 0 of the flag argument is driven both ways (the other flag bits are random).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0045fd90.cpp"

namespace {
void __cdecl MDelete(void* p) { lab::rec(0x004029D0, nullptr, p); }
} // namespace

LAB_TEST(0x0045FD90, 30, FUN_0045fd90) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0045FD90;
    lab::CallMocks cm;
    cm.mock(0x004216C0, (void*)&lab::MockU32<0x004216C0>::fn);          // __thiscall, plain RET
    cm.mock(0x004029D0, (void*)&MDelete);                               // __cdecl
    cm.sites({0x0045FD93, 0x0045FDA0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_0045fd90(self, nullptr, flags); });
    }
}
