// Differential test: CCutSequenceSound_Command (0x004945F0, __thiscall, RET 8) against the original code. Global fixture g_pSysInterface (+0x98 = the engine object, ECX of the mocked
// 0x004242C0: __thiscall, 1 stack arg, RET 4, result = pointer or 0). 0x00454440 mocked __thiscall (no stack arg, plain RET), 0x00454420 mocked __cdecl (1 stack arg). The word at
// this+0x106 equals the low word of `a` about half of the time; the lookup result is 0 about a third of the time. EAX = 0 compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CCutSequenceSound_Command.cpp"

namespace {
uint32_t __fastcall css_M454440(void* self, void*) { lab::rec(0x00454440, self); return lab::ret32(); }
void __cdecl css_M454420(void* s) { lab::rec(0x00454420, nullptr, s); }
} // namespace

LAB_TEST(0x004945F0, 67, CCutSequenceSound_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004945F0;
    lab::CallMocks cm;
    cm.mock(0x004242C0, (void*)&lab::MockPtr<0x004242C0, uint32_t>::fn);
    cm.mock(0x00454440, (void*)&css_M454440);
    cm.mock(0x00454420, (void*)&css_M454420);
    cm.sites({0x00494612, 0x0049461F, 0x00494625});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    alignas(16) uint8_t obj[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(obj);
    lab::g_retPtrs.push_back(nullptr);
    lab::g_retPtrs.push_back(obj + 8);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        if (c.rng.below(2) == 0) { const uint16_t w = static_cast<uint16_t>(a); std::memcpy(self + 0x106, &w, 2); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::CCutSequenceSound_Command(self, nullptr, a, b); });
    }
}
