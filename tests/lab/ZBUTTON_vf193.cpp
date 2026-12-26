// Differential test: ZBUTTON_vf193 (0x004BECD0). [this+0x70] == 0x20: `mov al,1 ; ret 4` (upper EAX bits = the caller's EAX, supplied through lab::EaxThunk). Otherwise a
// tail jmp (mocked at 0x004BECDB) to 0x00486160 with the caller's EAX; the real callee is `xor al,al ; ret 4`, modelled exactly (EAX = entry EAX & 0xFFFFFF00) and the
// entry EAX is logged.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/ui/ZBUTTON_vf193.cpp"

namespace {
uint32_t __cdecl H486160b(void* ecxv, uint32_t eaxIn, uint32_t a0) {
    lab::rec(0x00486160, ecxv, eaxIn, a0);
    return eaxIn & 0xFFFFFF00u;                                                       // xor al,al
}
__declspec(naked) void M486160b() {         // __thiscall, one stack argument, RET 4
    __asm {
        mov  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H486160b
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004BECD0, 16, ZBUTTON_vf193) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x004BECD0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00486160, (void*)&M486160b);
    cm.sites({0x004BECDB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.coin()) lab::put32(self, 0x70, 0x20u);
        const uint32_t k = c.rng.u32();
        const uint32_t arg = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZBUTTON_vf193(self, k, arg); });
    }
}
