// Differential test: ZLNKWHANDS_vf007 (0x004808E0) against the original code. The base routine 0x0043BC70 (__thiscall, no stack args, plain RET) is mocked; slot 59 (one stack arg) is a vtable
// mock whose result reaches EAX (and is stored at +0x40F). The base-routine mock scribbles over +0x40F and, half of the time, swaps the object's vtable pointer for a second vtable, so the
// order (base call first, vtable re-read afterwards, store last) shows up in the call log and the post-state. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKWHANDS_vf007.cpp"

namespace {
void* g_altVt = nullptr;
uint32_t __fastcall MockBase(void* self, void*) {
    lab::rec(0x0043BC70, self);
    lab::put32(self, 0x40F, lab::ret32());                                            // the field the function stores to afterwards
    if (lab::ret32() & 1) lab::putp(self, 0, g_altVt);                                // the original reads [this] again after the call
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004808E0, 31, ZLNKWHANDS_vf007) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004808E0;
    lab::MockVT vt, vt2;
    vt.set(59, (void*)&lab::MockU32<59, uint32_t>::fn);                               // result reaches EAX
    vt2.set(59, (void*)&lab::MockU32<1059, uint32_t>::fn);                            // another slot id in the log: shows which vtable was used
    g_altVt = vt2.slot;
    lab::CallMocks cm;
    cm.mock(0x0043BC70, (void*)&MockBase);
    cm.sites({0x004808E3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x430];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKWHANDS_vf007(self, nullptr); });
    }
}
