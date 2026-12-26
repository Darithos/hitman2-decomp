// Differential test: FUN_005d57b0 (0x005D57B0, scalar deleting destructor) against the original code. Both callees are mocked: 0x005E4910 (the destructor body: __thiscall, no stack argument,
// plain RET, SEH frame; the call log records ECX) and 0x005F4400 (operator_delete, __cdecl, one argument; the mock logs it). EAX = this is compared in full; the flag bit 0 is driven both
// ways (the upper flag bits are random).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d57b0.cpp"

namespace {
void __cdecl MDelete(void* p) { lab::rec(0x005F4400, nullptr, p); }
} // namespace

LAB_TEST(0x005D57B0, 30, FUN_005d57b0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005D57B0;
    lab::CallMocks cm;
    cm.mock(0x005E4910, (void*)&lab::MockU32<0x005E4910>::fn);          // __thiscall, plain RET (destructor body)
    cm.mock(0x005F4400, (void*)&MDelete);                               // __cdecl
    cm.sites({0x005D57B3, 0x005D57C0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_005d57b0(self, nullptr, flags); });
    }
}
