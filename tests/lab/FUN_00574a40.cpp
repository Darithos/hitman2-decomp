// Differential test: FUN_00574a40 (0x00574A40, __thiscall, one ignored stack argument, RET 4): wrapper of a track object (this+0x1C). Global g_pSysInterface (0x006A8C64) through the sysif fixture
// (E = [sys+0x98]). Mocks: slot 9 (+0x24, no arguments) of the track object returns the test object O (MockPtr); O slot 115 (+0x1CC, one stack argument 0x100001); the direct callee 0x00424330
// (thiscall RET 4 on E, site 0x00574A89, result ignored). The pointer array [t+0x76E .. t+0x772) holds n = 0..6 pointers to records whose dword +8 is 0 or non-zero (the original skips the call
// for 0). EAX = the end pointer as last loaded (compared in full). The loop re-reads the end pointer after every round: a scripted mock of 0x00424330 rewrites it (grows the array) in some iterations.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00574a40.cpp"

namespace {
uint8_t* g_sre574a40track = nullptr;
uint32_t g_sre574a40limit = 0;
uint32_t __fastcall sre574a40_424330(void* self, void*, uint32_t a) {
    lab::rec(0x00424330, self, a);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) {                                          // the callee changes the array end (the original re-reads it every round)
        uint32_t endp;
        std::memcpy(&endp, g_sre574a40track + 0x772, 4);
        if (endp < g_sre574a40limit) endp += 4;                   // grows by one entry, never past ptrs[9]
        std::memcpy(g_sre574a40track + 0x772, &endp, 4);
    }
    return r;
}
} // namespace

LAB_TEST(0x00574A40, 93, FUN_00574a40) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00574A40;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&sre574a40_424330);
    cm.sites({0x00574A89});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t track[0x800];
    alignas(16) uint8_t O[0x40];
    alignas(16) uint32_t ptrs[10];
    alignas(16) uint8_t recs[8][0x20];
    g_sre574a40track = track;
    g_sre574a40limit = (uint32_t)(uintptr_t)&ptrs[9];
    lab::MockVT tvt, ovt;
    tvt.set(9, (void*)&lab::MockPtr<9>::fn);
    ovt.set(115, (void*)&lab::MockU32<115, uint32_t>::fn);
    lab::g_retPtrs = {O};
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(track, sizeof track);
    sc.add(O, sizeof O);
    sc.add(ptrs, sizeof ptrs);
    sc.add(recs, sizeof recs);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, track, sizeof track);
        lab::fill(c.rng, O, sizeof O);
        lab::fill(c.rng, ptrs, sizeof ptrs);
        lab::fill(c.rng, recs, sizeof recs);
        sys.fill(c.rng);
        const uint32_t n = c.rng.u32() % 7;
        for (int k = 0; k < 8; ++k) {
            const uint32_t v = (c.rng.u32() % 3 == 0) ? 0u : c.rng.u32() | 1u;
            std::memcpy(&recs[k][8], &v, 4);
        }
        for (uint32_t k = 0; k < 10; ++k) ptrs[k] = (uint32_t)(uintptr_t)&recs[k % 8][0];
        lab::putp(self, 0x1C, track);
        lab::putp(track, 0, tvt.slot);
        lab::putp(O, 0, ovt.slot);
        const uint32_t beg = (uint32_t)(uintptr_t)&ptrs[0], end = (uint32_t)(uintptr_t)&ptrs[n];
        std::memcpy(track + 0x76E, &beg, 4);
        std::memcpy(track + 0x772, &end, 4);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00574a40(self, nullptr, a); });
    }
    lab::g_retPtrs.clear();
}
