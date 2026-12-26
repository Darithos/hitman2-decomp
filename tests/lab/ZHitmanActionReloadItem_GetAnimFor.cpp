// Differential test: ZHitmanActionReloadItem_GetAnimFor (0x00525890, __thiscall, no stack argument, plain RET) against the original code. 0x00525690 (__thiscall, plain RET) is mocked (logs ECX);
// 0x005A277A (bsearch, __cdecl, 5 arguments) is a __cdecl mock that logs the VALUE behind the key pointer (a stack address that differs between the runs; it must equal `this`), the table pointer
// read from the global 0x006AFD7C, 0x18, 0x30 and the comparator address, and returns a pointer to one of several test blocks; the original's `mov eax,[eax+0x18]` is compared in full.
// The global is a pointer fixture (Scene::globalPtr) pointing at a test block.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHitmanActionReloadItem_GetAnimFor.cpp"

namespace {
void* __cdecl MBsearch(const uint32_t* key, void* base, uint32_t num, uint32_t width, void* cmp) {
    lab::rec(0x005A277A, nullptr, *key, base, num, width, cmp);
    return lab::retPtr();
}
} // namespace

LAB_TEST(0x00525890, 42, ZHitmanActionReloadItem_GetAnimFor) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00525890;
    lab::CallMocks cm;
    cm.mock(0x00525690, (void*)&lab::MockU32<0x00525690>::fn);
    cm.mock(0x005A277A, (void*)&MBsearch);
    cm.sites({0x00525895, 0x005258AE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t table[0x400];
    alignas(16) uint8_t e0[0x40], e1[0x40], e2[0x40];
    lab::g_retPtrs = {e0, e1, e2};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(e0, sizeof e0);
    sc.add(e1, sizeof e1);
    sc.add(e2, sizeof e2);
    sc.globalPtr(0x006AFD7C, table, sizeof table);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, table, sizeof table);
        lab::fill(c.rng, e0, sizeof e0);
        lab::fill(c.rng, e1, sizeof e1);
        lab::fill(c.rng, e2, sizeof e2);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHitmanActionReloadItem_GetAnimFor(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
