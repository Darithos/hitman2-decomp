// Differential test: ZIKLNKOBJ_vf245 (0x004709C0) against the original code. `mov ecx,[ecx+0x1f5]; jmp 0x004722c0`: a tail call whose ECX is a loaded field. The jump site is
// rewritten to a mock logging ECX and returning a scripted full EAX (the real callee starts with `mov eax,fs:[0]`, so the entry EAX is no input).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf245.cpp"

LAB_TEST(0x004709C0, 11, ZIKLNKOBJ_vf245) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004709C0;
    lab::CallMocks cm;
    cm.mock(0x004722C0, (void*)&lab::MockU32<0x004722C0>::fn);
    cm.sites({0x004709C6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x240];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZIKLNKOBJ_vf245(self, nullptr); });
    }
}
