// Differential test: ZHM2SniperCamera_vf006 (0x004F3E20) against the original code. Lab v2: all direct calls are mocked (tests/lab/callmock.h), all __thiscall RET 4:
//   0x00435940  (this, stream): random full EAX whose AL is 0 about a quarter of the time (early exit returns that EAX unchanged, all 32 bits)
//   0x0042BEA0 / 0x0042BDE0 / 0x0042BE20 / 0x0042BEE0 (stream, dest): the stream READERS (12 / 4 / 1 / 36 bytes): they write N scripted bytes into dest (so the post-state shows the
//               destination offset and width of every call, and the original's re-reads of this+0x1E4 / this+0x1C3 data), log `this` and the destination when it is inside the
//               object (the original's own argument slot on the stack is logged as a marker: stack addresses differ between the two runs), and return a random full EAX
//               (chained calls take the previous result as `this`; the final EAX is (result of the last reader & 0xFFFFFF00) | 1, compared in full)
//   0x00424330  (helper, ref): 1st call: random value (stored at this+0x1C3); 2nd call: 0 or a mock object whose vtable slot 20 (0x50) is mocked (key 0x4B455953 is logged)
//   0x005CABF0 / 0x005CAA20: logged, results ignored
// Global fixture: 0x006A8C64 (g_pSysInterface) -> mock block (lab::SysIf) whose +0x98 holds the helper object pointer (only passed on).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2SniperCamera_vf006.cpp"

namespace {
uint8_t* g_lo = nullptr;
uint8_t* g_hi = nullptr;
int g_n424330 = 0;
uint8_t* g_obj = nullptr;

uint32_t __fastcall M435940(void* self, void*, uint32_t stream) {
    lab::rec(0x00435940, self, stream);
    uint32_t r = lab::ret32();
    if ((lab::ret32() & 3) == 0) r &= 0xFFFFFF00u;                                    // AL == 0: the base class "failed"
    return r;
}
template <uint32_t ADDR, unsigned N> struct Rd {
    static uint32_t __fastcall fn(void* self, void*, uint8_t* dest) {
        lab::rec(ADDR, self, (dest >= g_lo && dest < g_hi) ? (uint32_t)(uintptr_t)dest : 0xDE57DE57u);   // a stack destination (the original's argument slot) is not comparable by address
        uint32_t w = 0;
        for (unsigned i = 0; i < N; ++i) {
            if ((i & 3) == 0) w = lab::ret32();
            dest[i] = (uint8_t)(w >> ((i & 3) * 8));
        }
        return lab::ret32();
    }
};
uint32_t __fastcall M424330(void* self, void*, uint32_t arg) {
    lab::rec(0x00424330, self, arg);
    const uint32_t r = lab::ret32();
    if (g_n424330++ == 0) return r;
    return (r & 1) ? (uint32_t)(uintptr_t)g_obj : 0u;
}
} // namespace

LAB_TEST(0x004F3E20, 394, ZHM2SniperCamera_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004F3E20;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x00435940, (void*)&M435940);
    cm.mock(0x0042BEA0, (void*)&Rd<0x0042BEA0, 12>::fn);
    cm.mock(0x0042BDE0, (void*)&Rd<0x0042BDE0, 4>::fn);
    cm.mock(0x0042BE20, (void*)&Rd<0x0042BE20, 1>::fn);
    cm.mock(0x0042BEE0, (void*)&Rd<0x0042BEE0, 36>::fn);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005CABF0, (void*)&lab::MockU32<0x005CABF0, U>::fn);
    cm.mock(0x005CAA20, (void*)&lab::MockU32<0x005CAA20, U>::fn);
    cm.sites({0x004F3E29, 0x004F3E48, 0x004F3E4F, 0x004F3E64, 0x004F3E6B, 0x004F3E80, 0x004F3E87, 0x004F3E95, 0x004F3EA3, 0x004F3EB1, 0x004F3EBD, 0x004F3ED3,
              0x004F3EE7, 0x004F3EF5, 0x004F3F09, 0x004F3F33, 0x004F3F3B, 0x004F3F49, 0x004F3F57, 0x004F3F65, 0x004F3F73, 0x004F3F81, 0x004F3F8F, 0x004F3F9D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x260];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT ovt;
    ovt.set(20, (void*)&lab::MockU32<20, U>::fn);                  // slot 0x50: lookup by key, full EAX result
    g_lo = self;
    g_hi = self + sizeof self;
    g_obj = obj;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, ovt.slot);
        sys.fill(c.rng);
        void* const st = (c.rng.u32() & 3) ? (void*)(uintptr_t)(0x30000000u + (c.rng.u32() & 0xFFFFFFu)) : (void*)(uintptr_t)c.rng.u32();   // only passed on, never dereferenced
        lab::Both(c, sc, c.rng.u32(), [&] { g_n424330 = 0; return original(self, st); }, [&] { g_n424330 = 0; return h2::impl::ZHM2SniperCamera_vf006(self, nullptr, st); });
    }
}
