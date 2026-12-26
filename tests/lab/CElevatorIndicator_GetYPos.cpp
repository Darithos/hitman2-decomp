// Differential test: CElevatorIndicator_GetYPos (0x004D3C80) against the original code. __stdcall(id), RET 4, ECX unused, result float in ST0. Signalling NaNs are excluded.
// Mocked: 0x00424330 __thiscall(engine = [sys+0x98], id) RET 4 (site 004D3C94): returns the fake object `obj` (3 of 4) or null (the constant 0x0063B7F4 path); vtable slot 34 of
// `obj` (call at 004D3CBE): logs the receiver and the 12 buffer bytes it is given (the pointer itself is a stack address), then WRITES three scripted floats into the 12-byte buffer (what the callee may do with its whole frame).
// Global g_pSysInterface (0x006A8C64) is the lab::SysIf fixture.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CElevatorIndicator_GetYPos.cpp"

namespace {
alignas(16) uint8_t g_obj[0x40];
bool g_null = false;
uint32_t quietBits() {
    uint32_t v = lab::ret32();
    if ((v & 0x7F800000u) == 0x7F800000u) v |= 0x00400000u;
    return v;
}
void* __fastcall MockLookup(void* self, void*, uint32_t id) {
    lab::rec(0x00424330, self, id);
    (void)lab::ret32();
    return g_null ? nullptr : static_cast<void*>(g_obj);
}
uint32_t __fastcall MockV34(void* self, void*, uint32_t p) {
    uint32_t* b = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(p));
    lab::rec(34, self, b[0], b[1], b[2]);                  // the buffer address itself is a stack address (differs between the runs): log what is IN it (must be 0,0,0)
    b[0] = quietBits();
    b[1] = quietBits();
    b[2] = quietBits();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004D3C80, 90, CElevatorIndicator_GetYPos) {
    typedef float(__stdcall * Fn)(uint32_t);
    const Fn original = (Fn)0x004D3C80;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&MockLookup);
    cm.sites({0x004D3C94});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(34, (void*)&MockV34);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_obj, sizeof g_obj);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, g_obj, sizeof g_obj);
        lab::putp(g_obj, 0, vt.slot);
        sys.fill(c.rng);
        g_null = (i & 3) == 0;
        const uint32_t id = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(id); },
                  [&] { return h2::impl::CElevatorIndicator_GetYPos(nullptr, nullptr, id); });
    }
}
