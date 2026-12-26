// Differential test: FUN_005014c0 (0x005014C0, thiscall, no stack argument, plain RET). Direct mocks: 0x00506310 (site 0x005014C3) and 0x00501520 (site 0x005014EB), both plain RET with ECX = this;
// 0x00422260 (site 0x005014D3, reads no ECX, logs ECX = [sys]+0x98, returns the mock object `o`). `o` slot 8 (two stack arguments, RET 8) is a mock logging both arguments. Global fixture
// 0x006A8C64 = lab::SysIf. The six cleared fields of this are compared through the Scene post-state, EAX (always 0) in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005014c0.cpp"

namespace {
uint8_t* g_o = nullptr;
void* __fastcall M422260(void* ecx, void*) { lab::rec(0x00422260u, ecx); return g_o; }
} // namespace

LAB_TEST(0x005014C0, 88, FUN_005014c0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005014C0;
    lab::CallMocks cm;
    cm.mock(0x00506310, (void*)&lab::MockU32<0x00506310>::fn);
    cm.mock(0x00422260, (void*)&M422260);
    cm.mock(0x00501520, (void*)&lab::MockU32<0x00501520>::fn);
    cm.sites({0x005014C3, 0x005014D3, 0x005014EB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t o[0x40];
    g_o = o;
    lab::MockVT vtO;
    vtO.set(8, (void*)&lab::MockU32<8, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o, sizeof o);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o, sizeof o);
        sys.fill(c.rng);
        lab::putp(o, 0, vtO.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005014c0(self, nullptr); });
    }
}
