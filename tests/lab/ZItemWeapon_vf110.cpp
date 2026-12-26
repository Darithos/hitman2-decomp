// Differential test: ZItemWeapon_vf110 (0x00475CF0) against the original code. The three direct callees are mocked (tests/lab/callmock.h). The 0x005C0460 mock
// (the stream read into this+0x96) writes a scripted dword through its pointer argument - -1 about half of the time - so both the "!= -1" exit (EAX = the
// 0x005BF900 result) and the "== -1" paths (vf203 == 0: EAX = 0; else vf208's result, which is also stored at +0x96) are driven; the dword is re-read after the calls.
// 0x005BF900 is a naked mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF) and otherwise returns a full random EAX;
// its entry EAX is the (full random) 0x005C0460 result, so the full-EAX compare on the "!= -1" exit proves the preload.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemWeapon_vf110.cpp"

namespace {

uint32_t __fastcall M5C0460(void* self, void*, uint32_t dst, uint32_t one) {
    lab::rec(0x005C0460, self, dst, one);
    const uint32_t r = lab::ret32();
    if (r & 3) lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(dst)), 0, (r & 4) ? 0xFFFFFFFFu : lab::ret32());      // else leave the stored value as it was
    return lab::ret32();
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                          // first record byte 0xFF: only AL written, bits 8..31 are the entry EAX's
    return lab::ret32();
}
__declspec(naked) void M5BF900() {          // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}

} // namespace

LAB_TEST(0x00475CF0, 75, ZItemWeapon_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00475CF0;
    lab::MockVT vt;
    vt.set(203, (void*)&lab::MockZ<203>::fn);
    vt.set(208, (void*)&lab::MockU32<208>::fn);
    lab::CallMocks cm;
    cm.mock(0x00473580, (void*)&lab::MockU32<0x00473580, uint32_t>::fn);
    cm.mock(0x005C0460, (void*)&M5C0460);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x00475CFA, 0x00475D0A, 0x00475D11});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        if (c.rng.coin()) lab::put32(self, 0x96, 0xFFFFFFFFu);               // already -1 before the stream read
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZItemWeapon_vf110(self, nullptr, stream); });
    }
}
