// Differential test: ZBoid_vf204 (0x004F68E0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h; +0x98 = the engine object that is ECX of RegisterZMsg).
//   Mocked: this slots 36 (0x90, 1 arg, dead result), 165 (0x294, 1 arg, scripted TYPE: 0..11 incl. every jump-table entry, 0xFFFFFFFF, random), 70 (0x118, 3 args, RET 0xC, logs the 12-dword
//   block behind its pointer argument and then OVERWRITES it: the whole 0x30-byte room), and the direct call 0x004206E0 (RegisterZMsg, thiscall RET 0x10, full random EAX that is pushed as
//   the first argument of slot 70: a 16-bit truncation shows up). Chaos in every mock (bits of ret32 & ret32): msg->[0] is switched between two hit records (re-read after slot 36 / 165),
//   msg+0xC is changed (the block must carry the value read BEFORE the calls), the vtable pointer of `this` is switched between two vtables whose mocks log different tags (re-read for slot
//   165, the vtable read BEFORE RegisterZMsg must be used for slot 70), g_pSysInterface is switched to a second block (read after the calls).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBoid_vf204.cpp"

namespace {
struct Chaos {
    lab::Scene* sc = nullptr;
    uint8_t* msg = nullptr;
    uint8_t* pA = nullptr; uint8_t* pB = nullptr;
    uint8_t* self = nullptr;
    lab::MockVT* vtA = nullptr; lab::MockVT* vtB = nullptr;
    uint8_t* sysA = nullptr; uint8_t* sysB = nullptr;
    void apply() {
        const uint32_t r = lab::ret32() & lab::ret32();
        if (r & 1) lab::putp(msg, 0, (r & 2) ? pB : pA);
        if (r & 4) lab::putp(self, 0, (r & 8) ? vtB->slot : vtA->slot);
        if (r & 0x10) lab::put32(msg, 0xC, lab::ret32());
        if (r & 0x20) sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)((r & 0x40) ? sysB : sysA));
    }
} g_ch;

template <uint32_t TAG> uint32_t __fastcall M36(void* s, void*, uint32_t a) { lab::rec(TAG + 36, s, a); g_ch.apply(); return lab::ret32(); }
template <uint32_t TAG> uint32_t __fastcall M165(void* s, void*, uint32_t a) {
    lab::rec(TAG + 165, s, a);
    g_ch.apply();
    const uint32_t r = lab::ret32();
    switch (r & 7) { case 0: return 0xFFFFFFFFu; case 1: return lab::ret32(); case 2: return 10 + (r >> 8) % 3; default: return (r >> 8) % 10; }
}
uint32_t __fastcall M4206E0(void* s, void*, uint32_t a, uint32_t b, uint32_t cc, uint32_t d) {
    lab::rec(0x004206E0u, s, a, b, cc, d);
    g_ch.apply();
    return lab::ret32();
}
template <uint32_t TAG> uint32_t __fastcall M70(void* s, void*, uint32_t id, const uint32_t* blk, uint32_t last) {
    lab::rec(TAG + 70, s, id, last);
    for (int i = 0; i < 12; ++i) lab::g_env.log.push_back(blk[i]);
    for (int i = 0; i < 12; ++i) const_cast<uint32_t*>(blk)[i] = lab::ret32();      // the whole 0x30-byte room behind the pointer
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004F68E0, 281, ZBoid_vf204) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004F68E0;
    lab::MockVT vtA, vtB;
    vtA.set(36, (void*)&M36<0>);          vtB.set(36, (void*)&M36<0x1000>);
    vtA.set(165, (void*)&M165<0>);        vtB.set(165, (void*)&M165<0x1000>);
    vtA.set(70, (void*)&M70<0>);          vtB.set(70, (void*)&M70<0x1000>);
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.sites({0x004F69E2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t msg[0x40];
    alignas(16) uint8_t pA[0x60], pB[0x60];
    alignas(16) uint8_t sysB[0x2000], engineB[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(msg, sizeof msg);
    sc.add(pA, sizeof pA); sc.add(pB, sizeof pB);
    sc.add(sysB, sizeof sysB); sc.add(engineB, sizeof engineB);
    sys.declare(sc);
    g_ch.sc = &sc; g_ch.msg = msg; g_ch.pA = pA; g_ch.pB = pB; g_ch.self = self; g_ch.vtA = &vtA; g_ch.vtB = &vtB; g_ch.sysA = sys.blk; g_ch.sysB = sysB;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, msg, sizeof msg);
        lab::fill(c.rng, pA, sizeof pA); lab::fill(c.rng, pB, sizeof pB);
        lab::fill(c.rng, sysB, sizeof sysB); lab::fill(c.rng, engineB, sizeof engineB);
        lab::putp(sysB, 0x98, engineB);
        sys.fill(c.rng);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);          // a mock may have switched the global in the previous case
        lab::putp(self, 0, vtA.slot);
        lab::putp(msg, 0, pA);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, msg); }, [&] { return h2::impl::ZBoid_vf204(self, nullptr, msg); });
    }
}
