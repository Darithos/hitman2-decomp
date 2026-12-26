// Differential test: ZActor_vf350 (0x00469EE0) against the original code. Lab v2: the CRT _strcmpi callee 0x00619070 (__cdecl, 2 args) is mocked; the table walk reads the
// real static table (17 entries of {name pointer, value} at 0x00647568) from the mapped image. The mock reports "equal" (0) at a scripted call number (0..16) or never (17),
// so every table index is the match in turn and the "not found" path is driven too. The call log checks the argument order (name, table name) of each call.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZActor_vf350.cpp"

namespace {
int g_target = 0;
int __cdecl M619070(const char* a, const char* b) {
    const int idx = (int)(lab::g_env.log.size() / 4);                           // each call logs 4 entries (slot, this, a, b): the number of earlier calls
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (idx == g_target) ? 0 : (int)(r | 1u);
}
} // namespace

LAB_TEST(0x00469EE0, 54, ZActor_vf350) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x00469EE0;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&M619070);
    cm.sites({0x00469EF1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) char names[8][32] = {};
    lab::Scene sc;                                                               // no memory blocks: only the return value and the call log are observable
    for (int i = 0; i < 4000; ++i) {
        g_target = (int)c.rng.below(18);                                         // 17 = never equal
        const char* name = names[c.rng.below(8)];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(nullptr, name); }, [&] { return h2::impl::ZActor_vf350(nullptr, nullptr, name); });
    }
}
