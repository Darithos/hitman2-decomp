// Differential test: CMapIconDraw_create (0x00542760) against the original code. Direct calls mocked (callmock.h):
//  * 0x0043EE60 (cdecl, 2 args) / 0x0043EE00 (cdecl, 1 arg) allocators: return 0 about half of the time, else the test object block (the function writes [p+0] and [p+0x18] into it);
//  * 0x00455100 (thiscall, 3 stack args, RET 12): logs this + args and scribbles over the first 0x20 bytes of the object (so the two stores that must come AFTER it show in the post-state);
//  * 0x00422270 (GetSceneCom): returns the mock com object (its vtable slot 24, +0x60, takes THREE stack args: (address of global 0x00691C80, ref, 0x10));
//  * 0x00424310 (GeomPtrToRef, thiscall 1 arg): random result which is passed on to the vcall.
// Global fixture: 0x006A8C64 (g_pSysInterface) -> sysif block whose +0x98 holds the engine object (tests/lab/sysif.h); read twice by the function. The ECX the mocks see is that engine object.
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CMapIconDraw_create.cpp"

namespace {
alignas(16) uint8_t g_objm[0x840];
uint32_t __cdecl AllocTag(uint32_t n, uint32_t tag) {
    lab::rec(0x0043EE60, nullptr, n, tag);
    const uint32_t r = lab::ret32();
    return (r & 1) ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_objm)) : 0u;
}
uint32_t __cdecl AllocDef(uint32_t n) {
    lab::rec(0x0043EE00, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 1) ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_objm)) : 0u;
}
uint32_t __fastcall M455100(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x00455100, self, a, b, d);
    for (int k = 0; k < 0x20; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00542760, 253, CMapIconDraw_create) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00542760;
    lab::CallMocks cm;
    cm.mock(0x0043EE60, (void*)&AllocTag);
    cm.mock(0x0043EE00, (void*)&AllocDef);
    cm.mock(0x00455100, (void*)&M455100);
    cm.mock(0x00422270, (void*)&lab::MockPtr<0x00422270>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x0054278B, 0x005427B2, 0x005427C3, 0x005427E6, 0x00542809, 0x00542821});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vtCom;
    vtCom.set(24, (void*)&lab::MockU32<24, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t com[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_objm, sizeof g_objm);
    sc.add(com, sizeof com);
    sys.declare(sc);
    lab::g_retPtrs = {com};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_objm, sizeof g_objm);
        lab::fill(c.rng, com, sizeof com);
        lab::putp(com, 0, vtCom.slot);
        sys.fill(c.rng);
        const uint32_t e = c.rng.u32(), d = c.rng.u32(), a1 = c.rng.u32();
        const uint32_t a2 = (c.rng.u32() & 1) ? 0u : c.rng.u32();      // 0 = default allocator
        lab::Both(c, sc, c.rng.u32(), [&] { return original(e, d, a1, a2); }, [&] { return h2::impl::CMapIconDraw_create(e, d, a1, a2); });
    }
    lab::g_retPtrs.clear();
}
