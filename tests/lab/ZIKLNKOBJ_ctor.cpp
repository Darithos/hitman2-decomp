// Differential test: ZIKLNKOBJ_ctor (0x00470000) against the original code. Direct calls mocked (callmock.h):
//  * 0x0047BAD0 (base constructor, thiscall, 3 stack args): scribbles the WHOLE object (0x200 bytes) with scripted dwords, so every store the original makes after it shows up as a post-state
//    difference when it is moved before the call;
//  * 0x0046F990 (sub-object init, thiscall, 1 arg, twice: ECX = this+0x153 / this+0x1A0): logs the dword 0x10 bytes BEHIND its ECX (= this+0x143 on the first call: the store the original makes
//    before the call is visible only to the callee) and scribbles over its own 0x20 bytes;
//  * 0x004DFA10 (allocator, __cdecl, arg 8): NULL a quarter of the time (the helper construction is then skipped), else a pointer to a test block;
//  * 0x00472250 (helper ctor, thiscall, 1 arg): writes {0, arg} like the real one and returns ECX half the time, else a random value (the result is stored at this+0x1F5);
//  * 0x004206E0 (engine setting getter, thiscall, 4 stack args): full random EAX (only AX is stored, as a word); it sometimes switches [g_pSysInterface+0x98] to a second engine object and
//    sometimes the global g_pSysInterface itself to a second system interface (the constructor re-reads both for each of the three calls: the logged ECX shows it).
// Global fixture: 0x006A8C64 -> sysif block (tests/lab/sysif.h) with a second one for the switch. EH frame (fs:[0]) of the original is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZIKLNKOBJ_ctor.cpp"

namespace {
alignas(16) uint8_t g_helper[0x20];
lab::SysIf* g_sys2 = nullptr;
uint8_t* g_blk1 = nullptr;
uint32_t __fastcall M47BAD0(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x0047BAD0, self, a, b, d);
    for (size_t k = 0; k + 4 <= 0x200; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M46F990(void* self, void*, void* arg) {
    lab::rec(0x0046F990, self, arg, lab::get32(static_cast<uint8_t*>(self) - 0x10, 0));
    for (size_t k = 0; k < 0x20; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (uint32_t)(uintptr_t)g_helper;
}
uint32_t __fastcall M472250(void* self, void*, void* arg) {
    lab::rec(0x00472250, self, arg);
    lab::put32(self, 0, 0u);
    lab::putp(self, 4, arg);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (uint32_t)(uintptr_t)self : lab::ret32();
}
uint32_t __fastcall M4206E0(void* self, void*, uint32_t a, uint32_t b, uint32_t d, uint32_t e) {
    lab::rec(0x004206E0, self, a, b, d, e);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::putp(g_blk1, 0x98, g_sys2->engine);                          // [sys+0x98] switched
    if ((r & 7) == 1) *(uint32_t*)(uintptr_t)0x006A8C64 = (uint32_t)(uintptr_t)g_sys2->blk;   // the global itself switched
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00470000, 423, ZIKLNKOBJ_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);                  // RET 12
    const Fn original = (Fn)0x00470000;
    lab::CallMocks cm;
    cm.mock(0x0047BAD0, (void*)&M47BAD0);
    cm.mock(0x0046F990, (void*)&M46F990);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x00472250, (void*)&M472250);
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.sites({0x00470030, 0x0047004A, 0x00470056, 0x00470089, 0x004700A1, 0x004700D6, 0x004700FE, 0x00470125});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) static uint8_t obj[2][0x240];
    lab::SysIf sys, sys2;
    g_sys2 = &sys2;
    g_blk1 = sys.blk;
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.add(g_helper, sizeof g_helper);
    sys2.declare(sc);
    sys.declare(sc);                                                                          // declared last: g_pSysInterface = sys.blk at the start of every run
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::fill(c.rng, g_helper, sizeof g_helper);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);
        void* const self = obj[c.rng.u32() & 1] + (c.rng.below(3) == 0 ? 1 : 0);          // sometimes unaligned
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZIKLNKOBJ_ctor(self, nullptr, a1, a2, a3); });
    }
}
