// Differential test: FUN_00406f70 (0x00406F70, deleting destructor, scalar and vector form, __thiscall(flags), RET 4) against the original code. Callees mocked: 0x0042ACD0 (the destructor
// body, __thiscall, no stack argument, plain RET), 0x004029D0 (operator delete, __cdecl, one argument, the mock logs it) and 0x005A1483 (vector-destructor iterator, __stdcall, four arguments,
// RET 0x10). The flag argument is random in all 32 bits (the original reads only the low byte); the object sits 8 bytes into a block so that this-4 is inside it. EAX (this or this-4) is
// compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00406f70.cpp"

namespace {
void __cdecl t6f70Delete(void* p) { lab::rec(0x004029D0, nullptr, p); }
uint32_t __stdcall t6f70Vec(uint32_t a, uint32_t sz, uint32_t n, uint32_t fn) {
    lab::rec(0x005A1483, nullptr, a, sz, n, fn);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00406F70, 84, FUN_00406f70) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00406F70;
    lab::CallMocks cm;
    cm.mock(0x0042ACD0, (void*)&lab::MockU32<0x0042ACD0>::fn);               // __thiscall, plain RET
    cm.mock(0x004029D0, (void*)&t6f70Delete);                              // __cdecl
    cm.mock(0x005A1483, (void*)&t6f70Vec);                                 // __stdcall, 4 arguments
    cm.sites({0x00406F8D, 0x00406F98, 0x00406FAA, 0x00406FB5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t blk[0x40];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        void* self = blk + 8;
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_00406f70(self, nullptr, flags); });
    }
}
