// Differential test: ZLNKWHANDS_vf303 (0x00483DB0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; the engine object at +0x98 is only passed on to the mocked 0x00424310).
// `this` has a mock vtable: slot 330 (1 stack arg, zero half the time), 309 / 308 (values 0..3; a is 0..3 so that a == r309 and a == r308 both happen), slot 239 a NAKED EAX pass-through (entry EAX
// unchanged / AL replaced / full random EAX: the original returns the vf239 result when AL != 0, with EAX = the vtable pointer at the call) and slot 271 (2 stack args, full random EAX).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKWHANDS_vf303.cpp"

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

LAB_TEST(0x00483DB0, 154, ZLNKWHANDS_vf303) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                    // RET 4
    const Fn original = (Fn)0x00483DB0;
    alignas(16) uint8_t self[0x40];
    lab::MockVT selfVt;
    selfVt.set(239, (void*)&M239);
    selfVt.set(330, (void*)&lab::MockZ<330, uint32_t>::fn);
    selfVt.set(308, (void*)&MockSmall<308>::fn);
    selfVt.set(309, (void*)&MockSmall<309>::fn);
    selfVt.set(271, (void*)&lab::MockU32<271, uint32_t, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00483DF3, 0x00483E34});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        const uint32_t a = c.rng.below(6) == 0 ? c.rng.u32() : c.rng.below(4);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZLNKWHANDS_vf303(self, nullptr, a); });
    }
}
