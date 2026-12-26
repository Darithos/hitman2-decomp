// Differential test: FUN_005b6f20 (0x005B6F20, `push [[esp+4]] ; call 0x005A681F ; add esp,4 ; ret 4`) against the original code. The CRT callee 0x005A681F (__cdecl, one
// argument, plain RET) is mocked at the site 0x005B6F27 and in our resolver: it logs its argument and returns a scripted full EAX. The handle block is random; EAX is compared
// in full; the post-state shows that nothing is written.
// Size 18 checked against the exe bytes with capstone: the last instruction is `ret 4` at 0x005B6F2F (3 bytes); 0x005B6F32.. is padding up to 0x005B6F40.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b6f20.cpp"

namespace {
uint32_t __cdecl F5b6f20_M5A681F(uint32_t stream) {
    lab::rec(0x005A681Fu, nullptr, stream);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B6F20, 18, FUN_005b6f20) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005B6F20;
    lab::CallMocks cm;
    cm.mock(0x005A681F, (void*)&F5b6f20_M5A681F);
    cm.sites({0x005B6F27});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t handle[0x10];
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(handle, sizeof handle);
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, handle, sizeof handle);
        lab::fill(c.rng, dummy, sizeof dummy);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dummy, handle); }, [&] { return h2::impl::FUN_005b6f20(dummy, nullptr, handle); });
    }
}
