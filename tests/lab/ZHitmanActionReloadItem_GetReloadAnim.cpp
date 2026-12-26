// Differential test: ZHitmanActionReloadItem_GetReloadAnim (0x005258C0, __thiscall, one stack argument, RET 4, rep stosd / stosb / movsd) against the original code.
// bsearch 0x005A277A (__cdecl, five arguments: &key, the table pointer read from 0x006AFD7C, 0x18, 0x30, the comparator 0x00525670) is mocked: it logs the VALUE behind the key pointer (the original's
// key lives in its own argument slot, so the address differs between runs) and the other four arguments, and returns a pointer to a scripted entry of a 24 * 0x30 byte table (the global 0x006AFD7C holds
// that table's address: a pointer fixture). The original's EAX is the dword at this+0x5D read before the copy: compared in full, together with the cleared / copied bytes of this+0x2C..0x5C.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHitmanActionReloadItem_GetReloadAnim.cpp"

namespace {
alignas(16) uint8_t g_tbl[0x18 * 0x30 + 0x10];
uint32_t __cdecl M5A277A(void* key, uint32_t base, uint32_t n, uint32_t sz, uint32_t cmp) {
    lab::rec(0x005A277A, nullptr, *static_cast<uint32_t*>(key), base, n, sz, cmp);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_tbl)) + (lab::ret32() % 0x18) * 0x30u;
}
} // namespace

LAB_TEST(0x005258C0, 94, ZHitmanActionReloadItem_GetReloadAnim) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005258C0;
    lab::CallMocks cm;
    cm.mock(0x005A277A, (void*)&M5A277A);
    cm.sites({0x00525901});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t tmpl[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tmpl, sizeof tmpl);
    sc.add(g_tbl, sizeof g_tbl);
    sc.globalPtr(0x006AFD7C, g_tbl, 0);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tmpl, sizeof tmpl);
        lab::fill(c.rng, g_tbl, sizeof g_tbl);
        if (c.rng.below(4) == 0) lab::put32(tmpl, 4, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, tmpl); }, [&] { return h2::impl::ZHitmanActionReloadItem_GetReloadAnim(self, nullptr, tmpl); });
    }
}
