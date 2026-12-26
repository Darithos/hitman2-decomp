// Differential test: CCheckVisible_OnGetAllVisible (0x0048E470, __thiscall, one stack argument = key, RET 4). Direct callees: 0x0048E760 (GetSeer, __thiscall, out pointer + key, RET 8) mocked: it
// writes a scripted index (0..199, sometimes 0 / 199) into the out dword (the function's own stack argument slot, so the mock logs the key, not the pointer) and returns AL = 0/1 with RANDOM upper EAX
// bits (only AL may be tested); 0x0048EC30 (UpdateVisible, 4 stack args, RET 0x10) mocked. The seer's row of 200 status words (stride 0x1B0 bytes per seer) gets random bit 15 / bit 14 patterns.
// EAX compared in full (0 or 1).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CCheckVisible_OnGetAllVisible.cpp"

namespace {
uint32_t __fastcall oga_M760(void* self, void*, uint32_t* out, uint32_t key) {
    lab::rec(0x0048E760, self, key);
    const uint32_t r = lab::ret32();
    const uint32_t v = (r & 3) == 0 ? 0u : (r & 3) == 1 ? 199u : (lab::ret32() % 200u);
    *out = v;
    const uint32_t q = lab::ret32();
    return (q & 0xFFFFFF00u) | ((q >> 3) & 1u);
}
}

LAB_TEST(0x0048E470, 116, CCheckVisible_OnGetAllVisible) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0048E470;
    lab::CallMocks cm;
    cm.mock(0x0048E760, (void*)&oga_M760);
    cm.mock(0x0048EC30, (void*)&lab::MockU32<0x0048EC30, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0048E47F, 0x0048E4C2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x16000];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, 0x6DE + 200 * 0x1B0 + 0x400);
        const uint32_t key = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::CCheckVisible_OnGetAllVisible(self, nullptr, key); });
    }
}
