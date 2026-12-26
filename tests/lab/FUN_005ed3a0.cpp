// Differential test: FUN_005ed3a0 (0x005ED3A0, `xor eax,eax ; [ecx+4]=al ; [ecx+0x11]=eax ; [ecx+0x15]=eax ; add ecx,0x2045 ; jmp 0x00628BC0`) against the original code. The jump target
// 0x00628BC0 (thiscall, no stack argument, plain RET) is mocked at the jmp site (0x005ED3B1) with MockU32<0x00628BC0>: the log shows ECX (= this+0x2045) and the full EAX is its scripted
// result. The object is random bytes; the post-state shows the three cleared fields (and nothing else written).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ed3a0.cpp"

LAB_TEST(0x005ED3A0, 22, FUN_005ed3a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005ED3A0;
    lab::CallMocks cm;
    cm.mock(0x00628BC0, (void*)&lab::MockU32<0x00628BC0>::fn);
    cm.sites({0x005ED3B1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x2080];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ed3a0(self, nullptr); });
    }
}
