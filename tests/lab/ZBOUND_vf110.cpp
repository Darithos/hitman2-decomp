// Differential test: ZBOUND_vf110 (0x0042F4F0) against the original code. Lab v2: the three direct callees are mocked (tests/lab/callmock.h):
//   0x0047E340  __stdcall(stream), a bare `ret 4` in the exe; the mock logs its argument
//   0x005BF900  __thiscall on the stream, no stack args; the mock logs `this` and, some of the time, rewrites the dword at this+8 of the OBJECT under test, so the test shows that the
//               ECX of the last call (`mov ecx,[esi+8]`) is re-read AFTER it (not cached from before the call)
//   0x005BBFA0  __thiscall, RET 8, args (0, 3), `this` = the dword at object+8; its result (a random full EAX) is the result of the function: the full EAX is compared
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBOUND_vf110.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __stdcall M47E340(uint32_t a) {
    lab::rec(0x0047E340, nullptr, a);
    return lab::ret32();
}
uint32_t __fastcall M5BF900(void* st, void*) {
    lab::rec(0x005BF900, st);
    if (g_self && (lab::ret32() & 1)) lab::put32(g_self, 8, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0042F4F0, 38, ZBOUND_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0042F4F0;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&M47E340);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x0042F4F9, 0x0042F500, 0x0042F50C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t stream[0x20];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        void* const st = (c.rng.u32() & 3) ? (void*)stream : (void*)(uintptr_t)c.rng.u32();      // the stream is only passed on, never dereferenced by the mocks
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, st); }, [&] { return h2::impl::ZBOUND_vf110(self, nullptr, st); });
    }
    g_self = nullptr;
}
