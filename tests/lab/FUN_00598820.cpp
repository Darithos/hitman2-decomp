// Differential test: FUN_00598820 (0x00598820, thiscall, RET 4) against the original code. The nine direct calls to 0x0042BDE0 (__thiscall, ECX = the stream, one stack argument, RET 4 -- read
// from its asm) are mocked by a naked pass-through that sometimes returns its ENTRY EAX unchanged (like a callee that leaves EAX alone), so the EAX preload of the 8th and 9th calls matters.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00598820.cpp"

namespace {
uint32_t __cdecl H_598820(void* ecxv, uint32_t a, uint32_t eaxIn) {
    lab::rec(0x0042BDE0, ecxv, a);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M_598820() {   // __thiscall, one stack argument, RET 4
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call H_598820
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00598820, 111, FUN_00598820) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00598820;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&M_598820);
    cm.sites({0x0059882B, 0x00598836, 0x00598841, 0x0059884C, 0x00598857, 0x00598862, 0x0059886D, 0x00598878, 0x00598883});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00598820(self, nullptr, stream); });
    }
}
