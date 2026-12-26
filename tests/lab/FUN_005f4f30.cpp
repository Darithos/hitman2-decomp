// Differential test: FUN_005f4f30 (0x005F4F30, __thiscall, no stack argument, plain RET). One direct call: 0x005AE590 on this+0x19 (mocked at site 0x005F4F36: __thiscall,
// plain RET, reads ECX only; its result is overwritten by `xor eax,eax`). Eleven dword fields + one byte are cleared and the vtable 0x00661FD0 stored; EAX = this in full.
// The object is random bytes so every cleared field must change; the post-state of the whole block is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f4f30.cpp"

LAB_TEST(0x005F4F30, 89, FUN_005f4f30) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F4F30;
    lab::CallMocks cm;
    cm.mock(0x005AE590, (void*)&lab::MockU32<0x005AE590>::fn);
    cm.sites({0x005F4F36});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f4f30(self, nullptr); });
    }
}
