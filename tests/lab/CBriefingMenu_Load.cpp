// Differential test: CBriefingMenu_Load (0x00530B60, __thiscall, stream argument, RET 4, writes its own argument slot) against the original. Mocked: 0x0054C8E0 (__thiscall
// RET 4; AL zero in about a quarter of the cases: the early exit), 0x0052DFD0 (__thiscall RET 4), this->vf9 (+0x24, no argument: a NAKED pass-through that logs its entry EAX and
// returns it unchanged / AL replaced / random), 0x0042BE20 / 0x0042BDE0 (__thiscall RET 4: write 1 / 4 scripted bytes through the pointer, log it as an offset into `this` or as a
// marker when it is the frame / argument cell, return a scripted value: the ECX of the next chained 0x0042BE20 call), 0x00424330 (RET 4), stream slot 6 (+0x18, two arguments:
// fills the count of bytes: memset of a scripted byte + three scripted dwords at scripted offsets). EAX compared in full; the fields of this through the post-state.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CBriefingMenu_Load.cpp"

namespace {
uint8_t* T530B60_self = nullptr;
uint32_t T530B60_off(const void* p) { const uint8_t* q = (const uint8_t*)p; return (q >= T530B60_self && q < T530B60_self + 0x700) ? (uint32_t)(q - T530B60_self) : 0xCE11CE11u; }
uint32_t T530B60_put(uint32_t id, void* ecx, uint8_t* p, int n) {
    lab::rec(id, ecx, T530B60_off(p));
    for (int k = 0; k < n; ++k) p[k] = (uint8_t)lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall T530B60_MDE0(void* e, void*, uint8_t* p) { return T530B60_put(0x0042BDE0, e, p, 4); }
uint32_t __fastcall T530B60_ME20(void* e, void*, uint8_t* p) { return T530B60_put(0x0042BE20, e, p, 1); }
uint32_t __fastcall T530B60_M8E0(void* ecx, void*, uint32_t s) {
    lab::rec(0x0054C8E0, ecx, s);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? (r & 0xFFFFFF00u) : r;
}
uint32_t __fastcall T530B60_S6(void* e, void*, uint8_t* p, uint32_t n) {
    lab::rec(6, e, T530B60_off(p), n);
    std::memset(p, (int)(lab::ret32() & 0xFF), n);                 // a big block: memset + a few scripted dwords (byte-wise ret32 over 0x300 bytes hangs the traced run)
    for (int k = 0; k < 3 && n >= 4; ++k) { const uint32_t v = lab::ret32(); std::memcpy(p + (lab::ret32() % (n - 3)), &v, 4); }
    return lab::ret32();
}
uint32_t __cdecl T530B60_H9(uint32_t eaxIn, void* self) {
    lab::rec(9, self, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T530B60_M9() {           // __thiscall, no stack argument
    __asm {
        push ecx
        push eax
        call T530B60_H9
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00530B60, 594, CBriefingMenu_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00530B60;
    lab::CallMocks cm;
    cm.mock(0x0054C8E0, (void*)&T530B60_M8E0);
    cm.mock(0x0052DFD0, (void*)&lab::MockU32<0x0052DFD0, uint32_t>::fn);
    cm.mock(0x0042BE20, (void*)&T530B60_ME20);
    cm.mock(0x0042BDE0, (void*)&T530B60_MDE0);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x00530B69, 0x00530B81, 0x00530B9D, 0x00530BA4, 0x00530BAB, 0x00530BB7, 0x00530BCC, 0x00530BDE, 0x00530BF3, 0x00530C07, 0x00530C15, 0x00530C23,
              0x00530C31, 0x00530C3F, 0x00530C4D, 0x00530C5B, 0x00530C69, 0x00530C77, 0x00530C85, 0x00530C93, 0x00530CA1, 0x00530CAF, 0x00530CBD, 0x00530CCB,
              0x00530CE7, 0x00530CFC, 0x00530D7C, 0x00530D8A, 0x00530D98, 0x00530DA6});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtS;
    vtSelf.set(9, (void*)&T530B60_M9);
    vtS.set(6, (void*)&T530B60_S6);
    alignas(16) uint8_t self[0x700];
    alignas(16) uint8_t strm[0x20];
    T530B60_self = self;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(strm, 0, vtS.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); }, [&] { return h2::impl::CBriefingMenu_Load(self, nullptr, strm); });
    }
}
