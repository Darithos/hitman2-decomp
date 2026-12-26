// Differential test: FUN_00410b50 (0x00410B50) against the original code.
//  * 0x00410780 (__thiscall, RET 8, ECX = this passed through) is mocked: it returns a mock object (g_retPtrs) or null, the call log records ECX and both arguments;
//  * vf7 of the returned object is a NAKED mock (thiscall, RET 8) that logs the entry EAX, ECX, the message and the VALUE behind the pointer argument (a stack address differs between
//    the two runs) and, like real callees, sometimes returns WITHOUT writing EAX / writes only AL / all of EAX. The full EAX (r & 0xFFFFFF00 | 1, or 0) is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00410b50.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H7(uint32_t eaxIn, void* self, uint32_t msg, const uint32_t* p) {
    lab::rec(7, self, msg, eaxIn, *p);
    return PartialEax(eaxIn);
}
__declspec(naked) void M7() { __asm { push dword ptr [esp + 8]
                                      push dword ptr [esp + 8]
                                      push ecx
                                      push eax
                                      call H7
                                      add  esp, 16
                                      ret  8 } }
} // namespace

LAB_TEST(0x00410B50, 43, FUN_00410b50) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00410B50;
    lab::CallMocks cm;
    cm.mock(0x00410780, (void*)&lab::MockPtr<0x00410780, uint32_t, uint32_t>::fn);
    cm.sites({0x00410B57});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(7, (void*)&M7);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    lab::g_retPtrs = {obj, nullptr, obj};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::FUN_00410b50(self, nullptr, a, b); });
    }
    lab::g_retPtrs.clear();
}
