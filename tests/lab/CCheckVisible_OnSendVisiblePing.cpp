// Differential test: CCheckVisible_OnSendVisiblePing (0x0048E580, __thiscall, one stack argument = key, RET 4). Direct callees: 0x0048E880 (GetObject, __thiscall, out pointer + key, RET 8) mocked: it
// writes a scripted index (0..199, sometimes 0 / 199) into the out dword (which is the function's own stack argument slot, so the mock logs the key, not the pointer) and returns AL = 0/1 with
// RANDOM upper EAX bits (only AL may be tested); 0x0048EC30 (UpdateVisible, 4 stack args, RET 0x10) mocked. The 200 status words of the row (stride 0xD8 words) get random bit 15 / bit 14 patterns
// with all four combinations. EAX compared in full (0 or 1).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CCheckVisible_OnSendVisiblePing.cpp"

namespace {
uint32_t __fastcall osp_M880(void* self, void*, uint32_t* out, uint32_t key) {
    lab::rec(0x0048E880, self, key);
    const uint32_t r = lab::ret32();
    const uint32_t v = (r & 3) == 0 ? 0u : (r & 3) == 1 ? 199u : (lab::ret32() % 200u);
    *out = v;
    const uint32_t q = lab::ret32();
    return (q & 0xFFFFFF00u) | ((q >> 3) & 1u);
}
}

LAB_TEST(0x0048E580, 113, CCheckVisible_OnSendVisiblePing) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0048E580;
    lab::CallMocks cm;
    cm.mock(0x0048E880, (void*)&osp_M880);
    cm.mock(0x0048EC30, (void*)&lab::MockU32<0x0048EC30, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0048E58F, 0x0048E5C8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x16000];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, 0x6DE + 2 * (200 * 0xD8 + 200) + 16);
        const uint32_t key = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::CCheckVisible_OnSendVisiblePing(self, nullptr, key); });
    }
}
