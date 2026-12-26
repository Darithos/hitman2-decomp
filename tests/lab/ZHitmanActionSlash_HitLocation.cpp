// Differential test: ZHitmanActionSlash_HitLocation (0x00524010, RET 4; the stack argument is never read) against the original code. Both direct callees are mocked at their call sites
// (0x00524022, 0x00524041) with mocks that compare BY VALUE what lives in the 0x18-byte stack frame (the buffer addresses differ between the two runs): 0x00524050 (__thiscall, RET 8)
// logs buf1-buf2 and WRITES the whole 0x18 bytes at buf2 with scripted data (R2: a smaller local would be overrun); 0x00527F00 (__thiscall, RET 0x14, 5 stack arguments) is a NAKED mock that
// logs the argument values, the 0x18 bytes at its second argument, and its entry EAX relative to that pointer (the original enters it with EAX = &buf), and returns
// ((entryEAX - buf) + const) with only AL random, like the real callee that writes only AL. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHitmanActionSlash_HitLocation.cpp"

namespace {
void __fastcall M524050(void* self, void*, uint8_t* a1, uint8_t* a2) {
    lab::rec(0x00524050, self, (uint32_t)(a1 - a2));
    for (int i = 0; i < 6; ++i) lab::put32(a2, 4 * i, lab::ret32());      // the whole 0x18-byte area
}
uint32_t __cdecl H527F00(uint32_t eaxIn, void* self, uint8_t* a1, uint8_t* a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    lab::rec(0x00527F00, self, (uint32_t)(a1 - a2), a3, a4, a5, eaxIn - (uint32_t)(uintptr_t)a2);
    for (int i = 0; i < 6; ++i) lab::g_env.log.push_back(lab::get32(a2, 4 * i));
    const uint32_t d = (eaxIn - (uint32_t)(uintptr_t)a2) + 0x12345600u;
    return (d & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
}
__declspec(naked) void M527F00() {              // __thiscall, five stack arguments (RET 0x14)
    __asm {
        push dword ptr [esp + 14h]
        push dword ptr [esp + 14h]
        push dword ptr [esp + 14h]
        push dword ptr [esp + 14h]
        push dword ptr [esp + 14h]
        push ecx
        push eax
        call H527F00
        add  esp, 28
        ret  14h
    }
}
} // namespace

LAB_TEST(0x00524010, 61, ZHitmanActionSlash_HitLocation) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00524010;
    lab::CallMocks cm;
    cm.mock(0x00524050, (void*)&M524050);
    cm.mock(0x00527F00, (void*)&M527F00);
    cm.sites({0x00524022, 0x00524041});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, unused); }, [&] { return h2::impl::ZHitmanActionSlash_HitLocation(self, nullptr, unused); });
    }
}
