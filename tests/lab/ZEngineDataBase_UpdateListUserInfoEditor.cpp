// Differential test: ZEngineDataBase_UpdateListUserInfoEditor (0x0041F0E0) against the original code. The list pointer at this+0x5D1F (unaligned dword) is null or random; the
// allocator 0x004DFA10 (cdecl, one argument) returns null or a random non-zero value (never dereferenced: all users are mocked). Direct calls mocked (callmock.h):
//  * 0x0042A210 (destructor body, thiscall, no args), 0x0042A2A0 (constructor, thiscall, 1 arg, scripted full-EAX result): `this` and the argument logged;
//  * 0x004029D0 (free, cdecl, 1 arg) and 0x004DFA10 (alloc, cdecl, 1 arg): argument logged, scripted result.
// The new pointer stored at this+0x5D1F and the returned EAX are compared (post-state of the 0x5E00-byte object). The MSVC 6 exception frame of the original is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_UpdateListUserInfoEditor.cpp"

namespace {
uint32_t __cdecl M4029D0(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
uint32_t __cdecl M4DFA10(uint32_t size) {
    lab::rec(0x004DFA10, nullptr, size);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (r | 1u);
}
} // namespace

LAB_TEST(0x0041F0E0, 119, ZEngineDataBase_UpdateListUserInfoEditor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0041F0E0;
    lab::CallMocks cm;
    cm.mock(0x0042A210, (void*)&lab::MockU32<0x0042A210>::fn);
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x0042A2A0, (void*)&lab::MockU32<0x0042A2A0, uint32_t>::fn);
    cm.sites({0x0041F106, 0x0041F10C, 0x0041F116, 0x0041F135});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) static uint8_t self[0x5E00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    lab::fill(c.rng, self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self + 0x5D00, 0x40);                                   // the neighbourhood of the unaligned field changes per case
        lab::put32(self, 0x5D1F, c.rng.below(3) ? c.rng.u32() | 1u : 0u);          // old list: null a third of the time
        const uint32_t tab = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, tab); }, [&] { return h2::impl::ZEngineDataBase_UpdateListUserInfoEditor(self, nullptr, (void*)(uintptr_t)tab); });
    }
}
