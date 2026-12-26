// Differential test: FUN_004b6bc0 (0x004B6BC0, scalar deleting destructor) against the original code. Both callees are mocked: 0x005CB080 (__thiscall, no stack argument; the call log
// records ECX) and 0x004029D0 (operator_delete, __cdecl, one argument; the mock logs it). EAX = this is compared in full; the flag is driven with random dwords (bit 0 set and
// clear, and upper bits / bit 1..7 set with bit 0 clear, to show that only bit 0 counts).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004b6bc0.cpp"

namespace {
void __cdecl MDelete(void* p) { lab::rec(0x004029D0, nullptr, p); }
} // namespace

LAB_TEST(0x004B6BC0, 30, FUN_004b6bc0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004B6BC0;
    lab::CallMocks cm;
    cm.mock(0x005CB080, (void*)&lab::MockU32<0x005CB080>::fn);          // __thiscall, plain RET
    cm.mock(0x004029D0, (void*)&MDelete);                               // __cdecl
    cm.sites({0x004B6BC3, 0x004B6BD0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t flags = c.rng.u32();
        if (i % 4 == 0) flags &= ~1u;
        if (i % 4 == 1) flags |= 1u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_004b6bc0(self, nullptr, flags); });
    }
}
