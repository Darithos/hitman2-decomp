// Differential test: FUN_005b6f60 (0x005B6F60) against the original code (__stdcall-shaped: RET 0xC, ECX unread). The direct call 0x005A1AD4 (CRT fread, __cdecl, 4 arguments, the
// caller pops them) is mocked by a __cdecl mock that logs the four arguments (buf, 1, n, *pfile), writes scripted bytes into buf (like fread; the post-state shows the pointer) and
// returns a random full EAX. ECX is not logged: the real fread never reads it (its `push ecx` only reserves a local that it writes before reading). Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b6f60.cpp"

namespace {
uint32_t __cdecl FUN_005b6f60_MRead(void* buf, uint32_t size, uint32_t count, uint32_t file) {
    lab::rec(0x005A1AD4, nullptr, buf, size, count, file);
    for (uint32_t k = 0; k < 16u; ++k) static_cast<uint8_t*>(buf)[k] = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B6F60, 30, FUN_005b6f60) {
    typedef uint32_t(__stdcall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x005B6F60;
    lab::CallMocks cm;
    cm.mock(0x005A1AD4, (void*)&FUN_005b6f60_MRead);
    cm.sites({0x005B6F73});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(buf, n, pfile); }, [&] { return h2::impl::FUN_005b6f60(nullptr, nullptr, buf, n, pfile); });
    }
}
