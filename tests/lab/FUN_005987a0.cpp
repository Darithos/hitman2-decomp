// Differential test: FUN_005987a0 (0x005987A0, thiscall, RET 4) against the original code. The nine direct calls to 0x0042BDC0 (__thiscall, ECX = the stream, one stack argument = the value,
// RET 4 -- read from its asm) are mocked by a naked pass-through that sometimes returns its ENTRY EAX unchanged, so the EAX preload of calls 7..9 matters (full EAX compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005987a0.cpp"

namespace {
uint32_t __cdecl H_5987A0(void* ecxv, uint32_t a, uint32_t eaxIn) {
    lab::rec(0x0042BDC0, ecxv, a);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M_5987A0() {   // __thiscall, one stack argument, RET 4
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call H_5987A0
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005987A0, 113, FUN_005987a0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005987A0;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&M_5987A0);
    cm.sites({0x005987AD, 0x005987B8, 0x005987C3, 0x005987CE, 0x005987D9, 0x005987E4, 0x005987EF, 0x005987FA, 0x00598805});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_005987a0(self, nullptr, stream); });
    }
}
