// Differential test: ZActor_vf087 (0x00464A10) against the original code. Lab v2: the direct call 0x004825B0 is mocked (tests/lab/callmock.h).
// The message code is compared on its low 16 bits (the high bits are random junk), the six word fields of `this` are set to the code (also several at once,
// to test the order of the comparisons), and the 0x51D branch walks three mock objects: msg->[0] = A; A.vf203() = B; B.vf200(0) = C or null; C.vf196() = a small number.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZActor_vf087.cpp"

namespace {
alignas(16) uint8_t g_objs[3][0x40];
void* __fastcall Slot203(void* self, void*) { lab::rec(203, self); return g_objs[lab::ret32() % 3]; }                      // never null (the original dereferences it)
void* __fastcall Slot200(void* self, void*, uint32_t z) { lab::rec(200, self, z); const uint32_t r = lab::ret32(); return (r % 4 == 0) ? nullptr : (void*)g_objs[(r >> 8) % 3]; }
uint32_t __fastcall Slot196(void* self, void*) {
    lab::rec(196, self);
    const uint32_t r = lab::ret32();
    static const uint32_t edge[] = {0, 3, 4, 5, 6, 7, 8, 9, 0xFFFFFFFFu, 0x80000004u};
    return (r & 1) ? edge[(r >> 4) % (sizeof edge / sizeof edge[0])] : ((r >> 8) % 12);
}
} // namespace

LAB_TEST(0x00464A10, 268, ZActor_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x00464A10;
    lab::MockVT vt;
    vt.set(338, (void*)&lab::MockVoid<338>::fn);                                 // 0x548
    vt.set(339, (void*)&lab::MockVoid<339>::fn);                                 // 0x54c
    vt.set(340, (void*)&lab::MockVoid<340>::fn);                                 // 0x550
    vt.set(356, (void*)&lab::MockVoid<356, uint32_t>::fn);                       // 0x590 (msg)
    vt.set(376, (void*)&lab::MockVoid<376, uint32_t>::fn);                       // 0x5e0 (msg)
    vt.set(377, (void*)&lab::MockVoid<377, uint32_t>::fn);                       // 0x5e4 (msg)
    vt.set(182, (void*)&lab::MockBool<182>::fn);                                 // 0x2d8: only AL is tested, upper EAX bits are junk
    vt.set(203, (void*)&Slot203);                                                // 0x32c
    vt.set(200, (void*)&Slot200);                                                // 0x320 (0)
    vt.set(196, (void*)&Slot196);                                                // 0x310
    lab::CallMocks cm;
    cm.mock(0x004825B0, (void*)&lab::MockU32<0x004825B0, uint32_t, uint32_t>::fn);   // thiscall, RET 8, result ignored by the caller
    cm.sites({0x00464B0F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x600];
    alignas(16) uint8_t msgBlk[0x20];
    for (auto& o : g_objs) lab::putp(o, 0, vt.slot);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(msgBlk, sizeof msgBlk);
    for (auto& o : g_objs) sc.add(o, sizeof o);
    static const uint16_t fieldOff[6] = {0x537, 0x539, 0x517, 0x519, 0x51B, 0x51D};
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, msgBlk, sizeof msgBlk);
        for (auto& o : g_objs) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, vt.slot); }
        lab::putp(self, 0, vt.slot);
        lab::putp(msgBlk, 0, g_objs[c.rng.below(3)]);                            // msg->[0] = object A (its vf203 is slot 203)
        // choose the target: 0 = 0x401, 1..6 = field k-1, 7 = none
        const uint32_t pick = c.rng.below(8);
        uint16_t code16 = (pick == 0) ? 0x401 : (uint16_t)c.rng.u32();
        if (pick >= 1 && pick <= 6) {
            // make the selected field the code; the other fields keep random values or, sometimes, the same code (an earlier field must then win)
            for (unsigned k = 0; k < 6; ++k) {
                uint16_t v;
                if (k == pick - 1) v = code16;
                else if (c.rng.below(3) == 0) v = code16;
                else v = (uint16_t)c.rng.u32();
                if (k < pick - 1 || c.rng.below(2) == 0) memcpy(self + fieldOff[k], &v, 2);   // fields after the selected one may or may not equal the code
            }
        } else {
            for (unsigned k = 0; k < 6; ++k) if (c.rng.below(5) == 0) memcpy(self + fieldOff[k], &code16, 2);
        }
        if (c.rng.below(4) == 0 && pick == 0) { const uint16_t v = 0x401; memcpy(self + fieldOff[c.rng.below(6)], &v, 2); }
        // (a 0x401 code with a field also equal to 0x401: the first test wins; a field equal to a code that is not 0x401 may be equal to 0x401 by chance only)
        const uint32_t code = (c.rng.below(3) == 0) ? (uint32_t)code16 : (((uint32_t)c.rng.u32() & 0xFFFF0000u) | code16);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, code, msgBlk); }, [&] { return h2::impl::ZActor_vf087(self, nullptr, code, msgBlk); });
    }
}
