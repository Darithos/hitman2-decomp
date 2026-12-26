// Differential test: ZHITMAN2_vf082 (0x00513280) against the original code. Global fixture 0x006A8C64 (lab::SysIf; the engine object at sys+0x98 is `ECX` of the stub call).
//   Direct calls mocked at their sites: 0x0045C410 (site 0x00513283, __thiscall, no args), 0x00418C50 (0x005132AC, the empty `ret 0xC` assertion stub: 3 stack args, the mock logs ECX and the three
//   arguments), and the TAIL JUMP 0x00528250 (E9 at 0x005132CB, __thiscall, RET 0, scripted full EAX). The virtual call slot 143 (+0x23C, 1 arg) is mocked in the object's vtable; it sometimes
//   rewrites this+0x108C, which the original re-reads for the tail call's ECX after the virtual call. 0x0045C410's mock sometimes rewrites this+0xB7D..+0xB80 (the field the original then
//   clears), and the compare covers the stores at +0xB7D (dword) and +0x11D3 (byte) in the object block.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZHITMAN2_vf082.cpp"

namespace {
uint32_t __fastcall M45C410(void* self, void*) {
    lab::rec(0x0045C410u, self, lab::get32(self, 0xB7D), (uint32_t)lab::get32(self, 0x11D3) & 0xFFu);
    lab::put32(self, 0xB7D, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall V143(void* self, void*, uint32_t a1) {
    lab::rec(143u, self, a1, lab::get32(self, 0xB7D), lab::get32(self, 0x11D3) & 0xFFu);
    const uint32_t r = lab::ret32();
    if (r & 1) lab::put32(self, 0x108C, lab::ret32());                         // the tail call's ECX must be re-read after this call
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00513280, 80, ZHITMAN2_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00513280;
    lab::CallMocks cm;
    cm.mock(0x0045C410, (void*)&M45C410);
    cm.mock(0x00418C50, (void*)&lab::MockU32<0x00418C50, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00528250, (void*)&lab::MockU32<0x00528250>::fn);
    cm.sites({0x00513283, 0x005132AC, 0x005132CB});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::MockVT vt;
    vt.set(143, (void*)&V143);
    alignas(16) uint8_t self[0x1200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHITMAN2_vf082(self, nullptr); });
    }
}
