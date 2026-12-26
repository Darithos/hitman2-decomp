// Differential test: FUN_005b6f80 (0x005B6F80) against the original code (__stdcall-shaped: RET 0xC, ECX unread). The direct call 0x00618EC0 (CRT fwrite, __cdecl, 4 arguments, the
// caller pops them) is mocked by a __cdecl mock that logs the four arguments (buf, 1, n, *pfile) and the first 8 bytes behind buf (fwrite reads them), and returns a random full EAX.
// ECX is not logged: the real fwrite never reads it (its `push ecx` only reserves a local that it writes before reading). Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b6f80.cpp"

namespace {
uint32_t __cdecl FUN_005b6f80_MWrite(const void* buf, uint32_t size, uint32_t count, uint32_t file) {
    lab::rec(0x00618EC0, nullptr, buf, size, count, file, lab::get32(buf, 0), lab::get32(buf, 4));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B6F80, 30, FUN_005b6f80) {
    typedef uint32_t(__stdcall * Fn)(const void*, uint32_t, void*);
    const Fn original = (Fn)0x005B6F80;
    lab::CallMocks cm;
    cm.mock(0x00618EC0, (void*)&FUN_005b6f80_MWrite);
    cm.sites({0x005B6F93});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t buf[0x20];
    alignas(16) uint8_t pfile[0x10];
    lab::Scene sc;
    sc.add(buf, sizeof buf);
    sc.add(pfile, sizeof pfile);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, buf, sizeof buf);
        lab::fill(c.rng, pfile, sizeof pfile);
        const uint32_t n = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(buf, n, pfile); }, [&] { return h2::impl::FUN_005b6f80(nullptr, nullptr, buf, n, pfile); });
    }
}
