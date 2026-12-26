// Differential test: ZPlayer_vf055 (0x0045BEF0) against the original code. Lab v2: the direct call 0x0047CB20 (__thiscall, 4 stack dwords) is mocked; it logs this + the four arguments, returns a
// random full EAX and REWRITES the byte at this+0xB11 (the original reads it after the call). The virtual slots (348 on this, 38 / 36 on the second object, 107 / 109 on the first) are mocks that
// log the CONTENTS of the original's 72-byte stack frame by value (matrix, vector, both copies) and sometimes scribble on the frame / on the floats at this+0x589 / 0x59D, so that
// the order of the copies, of the x87 subtractions and of the re-reads is observable. Slot 348 fills the vector (special floats: NaN, signalling NaN, inf, denormal, +-0) and ALL nine
// matrix dwords. The frame layout is the original's (A, C1, C2, M contiguous), and C1 / C2 / M must be where the original has them: the mocks address them relative to A.
// The full EAX is compared (early path: callee EAX with AL cleared; full path: the slot-109 result). Run at x87 precision control 24, 53 and 64 (FNLAB_PC).
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZPlayer_vf055.cpp"

namespace {
uint8_t* g_self = nullptr;                                                   // the block both sides work on

void ScribbleFrame(uint32_t* a, uint32_t k) {                                // a = &A, C1 = a+3, C2 = a+6, M = a+9 (the original's contiguous frame)
    if (k & 1) a[1 + 3 * (lab::ret32() % 3u) + 0] = lab::specialF32(lab::g_env.ret);   // one of A.y / C1.y / C2.y: a special float
    if (k & 2) a[3 * (lab::ret32() % 3u)] = lab::ret32();                    // one of A.x / C1.x / C2.x
    if (k & 4) lab::put32(g_self, 0x589, lab::specialF32(lab::g_env.ret));
    if (k & 8) lab::put32(g_self, 0x59D, lab::specialF32(lab::g_env.ret));
}
void LogFrame(const uint32_t* a, const uint32_t* m) {
    for (int k = 0; k < 9; ++k) lab::g_env.log.push_back(a[3 + k]);          // C1 and C2 (6 dwords) + the first three dwords of M
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(a[k]);
    for (int k = 0; k < 9; ++k) lab::g_env.log.push_back(m[k]);
}

uint32_t __fastcall M47CB20(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    lab::rec(0x0047CB20, self, a1, a2, a3, a4);
    const uint32_t r = lab::ret32();
    const uint32_t k = lab::ret32();
    if (k & 3) g_self[0xB11] = (k & 4) ? 0 : static_cast<uint8_t>((k >> 8) | 1u); // the byte tested after the call: zero about a third of the time
    return r;
}
void __fastcall Slot348(void* self, void*, uint32_t* m, uint32_t* a) {       // fills the vector and ALL nine matrix dwords
    lab::rec(348, self);
    for (int k = 0; k < 3; ++k) a[k] = lab::specialF32(lab::g_env.ret);
    for (int k = 0; k < 9; ++k) m[k] = lab::ret32();
}
void __fastcall Slot38(void* obj, void*, uint32_t* m, uint32_t* a) {
    lab::rec(38, obj);
    LogFrame(a, m);
    ScribbleFrame(a, lab::ret32());
}
void __fastcall Slot107(void* obj, void*, uint32_t* m, uint32_t* a, void* p) {
    lab::rec(107, obj, p);
    LogFrame(a, m);
    ScribbleFrame(a, lab::ret32());
}
void __fastcall Slot36(void* obj, void*, uint32_t* v) {
    lab::rec(36, obj);
    lab::g_env.log.push_back(v[0]);
    lab::g_env.log.push_back(v[1]);
    lab::g_env.log.push_back(v[2]);
    if (lab::ret32() & 1) v[lab::ret32() % 3u] = lab::ret32();               // the callee may write the vector it gets
}
uint32_t __fastcall Slot109(void* obj, void*, uint32_t* c2, uint32_t* c1, uint32_t n) {
    lab::rec(109, obj, n);
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(c2[k]);
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(c1[k]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0045BEF0, 241, ZPlayer_vf055) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*, void*, void*);
    const Fn original = (Fn)0x0045BEF0;
    lab::MockVT vtSelf, vt1, vt2;
    vtSelf.set(348, (void*)&Slot348);
    vt2.set(38, (void*)&Slot38);
    vt2.set(36, (void*)&Slot36);
    vt1.set(107, (void*)&Slot107);
    vt1.set(109, (void*)&Slot109);
    lab::CallMocks cm;
    cm.mock(0x0047CB20, (void*)&M47CB20);
    cm.sites({0x0045BF0E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC00];
    alignas(16) uint8_t o1[0x20], o2[0x20];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o1, sizeof o1);
        lab::fill(c.rng, o2, sizeof o2);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(o1, 0, vt1.slot);
        lab::putp(o2, 0, vt2.slot);
        self[0xB11] = (c.rng.below(4) == 0) ? 0 : static_cast<uint8_t>(c.rng.u32() | 1u);   // the byte tested after the base handler
        lab::put32(self, 0x589, lab::specialF32(c.rng));                     // the two floats subtracted from the vector's y
        lab::put32(self, 0x59D, lab::specialF32(c.rng));
        void* const a3 = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));   // forwarded to the base handler only
        void* const a4 = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, o1, o2, a3, a4); }, [&] { return h2::impl::ZPlayer_vf055(self, nullptr, o1, o2, a3, a4); });
    }
}
