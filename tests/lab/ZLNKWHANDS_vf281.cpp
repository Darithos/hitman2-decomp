// Differential test: ZLNKWHANDS_vf281 (0x00482E70) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; the engine object at +0x98 is only passed on to the mocked 0x00424310).
// `this` has a mock vtable: slot 239 is a NAKED EAX pass-through (returns its entry EAX unchanged / with AL replaced / a full random EAX: the original calls it with EAX = the vtable pointer and returns the
// result when AL != 0, so the upper 24 bits must match), slot 313 (zero half the time) and slot 271 (2 stack args, full random EAX). 0x00424310 is a mocked direct call (value passed on to vf271).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKWHANDS_vf281.cpp"

namespace {
// slot 239 (0x004709E0-like): __thiscall(ecx, 1 stack arg), RET 4. Returns its ENTRY EAX unchanged, or the entry EAX with only AL replaced (`mov al,1` / `xor al,al`), or a full random EAX, so a
// reimplementation that does not preload EAX like the original returns other upper bits.
uint32_t __cdecl H239(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(239, ecxv, arg);
    const uint32_t r = lab::ret32();
    switch (r & 3u) {
        case 0: return eaxIn;
        case 3: return lab::ret32();
        default: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 1u);
    }
}
__declspec(naked) void M239() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H239
        add  esp, 12
        ret  4
    }
}
template <unsigned SLOT> struct MockSmall { static uint32_t __fastcall fn(void* self, void*) { lab::rec(SLOT, self); return lab::ret32() & 3u; } };
}

LAB_TEST(0x00482E70, 109, ZLNKWHANDS_vf281) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                    // RET 4
    const Fn original = (Fn)0x00482E70;
    alignas(16) uint8_t self[0x40];
    lab::MockVT selfVt;
    selfVt.set(239, (void*)&M239);
    selfVt.set(313, (void*)&lab::MockZ<313>::fn);
    selfVt.set(271, (void*)&lab::MockU32<271, uint32_t, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00482EA3, 0x00482EC8});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZLNKWHANDS_vf281(self, nullptr, a); });
    }
}
