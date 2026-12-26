// Differential test: ZOffsetAlloc_dtor_ZOffsetAlloc (0x00402160, scalar deleting destructor) against the original. Both callees are mocked: 0x005B05F0 (__thiscall, no stack argument, plain
// RET; the call log records ECX) and 0x004029D0 (operator_delete, __cdecl, one argument; the mock logs it). EAX = this is compared in full; bit 0 of the flag argument is driven both ways.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZOffsetAlloc_dtor_ZOffsetAlloc.cpp"

namespace {
void __cdecl MDelete(void* p) { lab::rec(0x004029D0, nullptr, p); }
} // namespace

LAB_TEST(0x00402160, 30, ZOffsetAlloc_dtor_ZOffsetAlloc) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00402160;
    lab::CallMocks cm;
    cm.mock(0x005B05F0, (void*)&lab::MockU32<0x005B05F0>::fn);          // __thiscall, plain RET
    cm.mock(0x004029D0, (void*)&MDelete);                                // __cdecl
    cm.sites({0x00402163, 0x00402170});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZOffsetAlloc_dtor_ZOffsetAlloc(self, nullptr, flags); });
    }
}
