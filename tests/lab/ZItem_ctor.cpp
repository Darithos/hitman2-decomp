// Differential test: ZItem_ctor (0x004732E0) against the original code. Direct calls mocked (callmock.h):
//  * 0x0043EFB0 (base constructor, thiscall, 3 stack args): scribbles over the WHOLE object (0x90 bytes) with scripted dwords, so any store that the original makes AFTER it (all of them)
//    shows up as a post-state difference when it is moved before the call;
//  * 0x004DFA10 (allocator, cdecl, 1 arg): logs the size and a hash of the object (the order of the field stores relative to every allocation must match); returns 0 about half of the time;
//  * 0x005AF5A0 / 0x005ADE50 (list constructors, thiscall, args (8, 0)): FULL random EAX (the real ones return this); the constructor must store THAT result, not the allocation, and store
//    0 when the allocation failed; the log shows the receiver (the allocation);
//  * 0x004206E0 (engine message-id registration, thiscall, 4 stack args): FULL random EAX, logs a hash of the object: the constructor must store only AX, as a WORD.
// Global fixture: 0x006A8C64 (g_pSysInterface) -> sysif block, +0x98 = engine object (tests/lab/sysif.h), logged as ECX of 0x004206E0 (re-read before each call).
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItem_ctor.cpp"

namespace {
constexpr size_t kObj = 0x90;
void* g_self = nullptr;
void logObj() {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < kObj; i += 4) h = (h ^ lab::get32(g_self, i)) * 16777619u;
    lab::g_env.log.push_back(0x0B1EC700u);
    lab::g_env.log.push_back(h);
}
uint32_t __fastcall M43EFB0(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x0043EFB0, self, a, b, d);
    for (size_t k = 0; k + 4 <= kObj; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl Alloc(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    logObj();
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __fastcall M4206E0(void* engine, void*, uint32_t a, uint32_t b, uint32_t d, uint32_t e) {
    lab::rec(0x004206E0, engine, a, b, d, e);
    logObj();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004732E0, 386, ZItem_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004732E0;
    lab::CallMocks cm;
    cm.mock(0x0043EFB0, (void*)&M43EFB0);
    cm.mock(0x004DFA10, (void*)&Alloc);
    cm.mock(0x005AF5A0, (void*)&lab::MockU32<0x005AF5A0, uint32_t, uint32_t>::fn);
    cm.mock(0x005ADE50, (void*)&lab::MockU32<0x005ADE50, uint32_t, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.sites({0x0047330F, 0x0047332E, 0x00473348, 0x0047335A, 0x00473374, 0x00473386, 0x004733A0, 0x004733B2, 0x004733CC, 0x004733F7, 0x0047341C, 0x00473441});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZItem_ctor(self, nullptr, a1, a2, a3); });
    }
}
