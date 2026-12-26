// Differential test: ZHM2NightvisionCamera_ctor (0x004EECB0) against the original code. Direct calls mocked (callmock.h):
//  * 0x0042FED0 (ZCAMERA base constructor, thiscall, 3 stack args): scribbles over the WHOLE object (0x1b1 bytes) with scripted dwords, so any store that the original makes AFTER it
//    (all of them) shows up as a post-state difference when it is moved before the call;
//  * 0x00430BA0 (ZCAMERA vf136, thiscall, 1 stack arg = pointer to the 16-byte local vec4): logs a HASH of the 16 bytes behind the pointer (the original passes a stack address, so the address is
//    not logged) and a hash of the object (the stores the original makes BEFORE this call must precede it), then scribbles over the 16-byte local (R2: the callee may write the whole
//    region the original reserved) and writes a random dword into this+0x44: the constructor must read the flags AFTER the call;
//  * 0x004206E0 (engine message-id registration, thiscall, 4 stack args): logs a hash of the object (all stores except the id word are done) and returns a FULL random EAX: the constructor must
//    store only AX, as a WORD. Global fixture: 0x006A8C64 (g_pSysInterface) -> sysif block, +0x98 = engine object (tests/lab/sysif.h); the mock logs it as ECX.
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2NightvisionCamera_ctor.cpp"

namespace {
constexpr size_t kObj = 0x1b1;          // size of the object (the factory allocates this much)
void* g_self = nullptr;
void logObj() {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < kObj; ++i) h = (h ^ static_cast<const uint8_t*>(g_self)[i]) * 16777619u;
    lab::g_env.log.push_back(0x0B1EC700u);
    lab::g_env.log.push_back(h);
}
uint32_t __fastcall M42FED0(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x0042FED0, self, a, b, d);
    for (size_t k = 0; k + 4 <= kObj; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M430BA0(void* self, void*, void* vec) {
    lab::rec(0x00430BA0, self);
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < 16; ++i) h = (h ^ static_cast<const uint8_t*>(vec)[i]) * 16777619u;
    lab::g_env.log.push_back(h);
    logObj();
    for (size_t k = 0; k < 16; k += 4) lab::put32(vec, k, lab::ret32());
    lab::put32(self, 0x44, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M4206E0(void* engine, void*, uint32_t a, uint32_t b, uint32_t d, uint32_t e) {
    lab::rec(0x004206E0, engine, a, b, d, e);
    logObj();                                                  // every other store of the constructor has happened by now
    return lab::ret32();                                       // FULL random EAX: the constructor must store only AX, as a WORD
}
} // namespace

LAB_TEST(0x004EECB0, 215, ZHM2NightvisionCamera_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004EECB0;
    lab::CallMocks cm;
    cm.mock(0x0042FED0, (void*)&M42FED0);
    cm.mock(0x00430BA0, (void*)&M430BA0);
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.sites({0x004EECE1, 0x004EED11, 0x004EED66});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][kObj + 0x40];                    // a tail guard and a second object (EAX must follow ECX)
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        sys.fill(c.rng);
        void* const self = obj[c.rng.u32() & 1];
        g_self = self;
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZHM2NightvisionCamera_ctor(self, nullptr, a1, a2, a3); });
    }
}
