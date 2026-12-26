// Differential test: FUN_00425c40 (0x00425C40, vtable 0x0063F598 slot 19) against the original `mov ecx,[ecx+0x14] ; jmp 0x00472240` (8 bytes; NOP filler follows).
// The tail-jump target 0x00472240 (`mov eax,[ecx+4] ; ret`: __thiscall, no stack arguments, plain RET, writes all of EAX) is mocked at the E9 site 0x00425C43 with
// lab::MockU32<0x00472240> (__thiscall, no stack args): it logs ECX (= the dword at this+0x14) and returns a scripted EAX, which is the function's EAX.
// The original is entered with a random EAX (lab::EaxThunk) to show no entry EAX leaks out. The field +0x14 is 0 or random.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00425c40.cpp"

LAB_TEST(0x00425C40, 8, FUN_00425c40) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00425C40);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00472240, (void*)&lab::MockU32<0x00472240>::fn);
    cm.sites({0x00425C43});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.u32() % 4 == 0) lab::put32(self, 0x14, 0u);
        th.set(c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00425c40(self, nullptr); });
    }
}
