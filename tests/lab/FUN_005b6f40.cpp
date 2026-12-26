// Differential test: FUN_005b6f40 (0x005B6F40) against the original code. __stdcall, three stack arguments, RET 0xC; EAX = the result of 0x005A1BBC (fseek), compared in full.
// The direct callee 0x005A1BBC (cdecl, plain RET, site 0x005B6F51) is a __cdecl mock that logs its three arguments (the stream dword read from *handle, offset, origin) and
// returns a random EAX; it does not log ECX: the CRT fseek is C code that takes no register input (see the limits in the report).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b6f40.cpp"

namespace {
uint32_t __cdecl M6F40_Seek(uint32_t stream, uint32_t offset, uint32_t origin) {
    lab::rec(0x005A1BBC, nullptr, stream, offset, origin);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B6F40, 28, FUN_005b6f40) {
    typedef uint32_t(__stdcall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B6F40;
    lab::CallMocks cm;
    cm.mock(0x005A1BBC, (void*)&M6F40_Seek);
    cm.sites({0x005B6F51});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t handle[0x10];
    lab::Scene sc;
    sc.add(handle, sizeof handle);
    for (int k = 0; k < 4000; ++k) {
        lab::fill(c.rng, handle, sizeof handle);
        const uint32_t off = c.rng.u32(), org = c.rng.below(4);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(handle, off, org); }, [&] { return h2::impl::FUN_005b6f40(nullptr, nullptr, handle, off, org); });
    }
}
