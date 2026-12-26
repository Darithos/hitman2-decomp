// Differential test: FUN_005ed700 (0x005ED700, scalar deleting destructor) against the original code. The only callee, 0x005F4400 (operator_delete: __cdecl, one argument, plain RET;
// `push esi ; call ; add esp,4`), is mocked and logs its argument. EAX = this is compared in full; the flag bit 0 is driven both ways (the other bits are random: only bit 0 counts)
// and the vtable dword written at +0 is compared in the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ed700.cpp"

namespace {
void __cdecl MDelete(void* p) { lab::rec(0x005F4400, nullptr, p); }
} // namespace

LAB_TEST(0x005ED700, 31, FUN_005ed700) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005ED700;
    lab::CallMocks cm;
    cm.mock(0x005F4400, (void*)&MDelete);                                // __cdecl
    cm.sites({0x005ED711});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_005ed700(self, nullptr, flags); });
    }
}
