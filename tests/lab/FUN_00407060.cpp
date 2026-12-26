// Differential test: FUN_00407060 (0x00407060, deleting destructor, scalar and vector form, __thiscall(flags), RET 4) against the original code. Callees mocked: 0x0042B7D0 (the destructor
// body, __thiscall, no stack argument, plain RET), 0x004029D0 (operator delete, __cdecl, one argument, the mock logs it) and 0x005A1483 (vector-destructor iterator, __stdcall, four arguments,
// RET 0x10). The flag argument is random in all 32 bits (the original reads only the low byte); the object sits 8 bytes into a block so that this-4 is inside it. EAX (this or this-4) is
// compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00407060.cpp"

namespace {
void __cdecl t7060Delete(void* p) { lab::rec(0x004029D0, nullptr, p); }
uint32_t __stdcall t7060Vec(uint32_t a, uint32_t sz, uint32_t n, uint32_t fn) {
    lab::rec(0x005A1483, nullptr, a, sz, n, fn);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00407060, 84, FUN_00407060) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00407060;
    lab::CallMocks cm;
    cm.mock(0x0042B7D0, (void*)&lab::MockU32<0x0042B7D0>::fn);               // __thiscall, plain RET
    cm.mock(0x004029D0, (void*)&t7060Delete);                              // __cdecl
    cm.mock(0x005A1483, (void*)&t7060Vec);                                 // __stdcall, 4 arguments
    cm.sites({0x0040707D, 0x00407088, 0x0040709A, 0x004070A5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t blk[0x40];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        void* self = blk + 8;
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_00407060(self, nullptr, flags); });
    }
}
