// Differential test: ZEngineDataBase_MakeAutoAssignGeomsAutoAssign (0x0041FC80) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h). Direct calls: 0x0041CBC0
// (a partial-EAX writer: the naked mock writes ONLY AL and keeps the upper bits of its entry EAX, so the early-exit EAX (sys & ~0xFF | AL) shows whether the reimplementation preloaded
// EAX = sys), 0x00424320 and 0x005BEEF0 (the latter only when the flag word at +4 of the record has bit 0x4000). The list is a mock block {count, {ref, flags} * n}.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_MakeAutoAssignGeomsAutoAssign.cpp"

namespace {
uint32_t __cdecl H41(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x0041CBC0, ecxv);
    const uint32_t r = lab::ret32();
    const uint32_t al = (r & 1) ? (((r >> 8) & 0xFF) | 1u) : 0u;      // non-zero about half of the time
    return (eaxIn & 0xFFFFFF00u) | al;
}
__declspec(naked) void M41() {                                      // __thiscall, no args: `mov al,[ecx+..]; ret` (EAX upper bits untouched)
    __asm {
        push eax
        push ecx
        call H41
        add  esp, 8
        ret
    }
}
}

LAB_TEST(0x0041FC80, 91, ZEngineDataBase_MakeAutoAssignGeomsAutoAssign) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0041FC80;
    lab::CallMocks cm;
    cm.mock(0x0041CBC0, (void*)&M41);
    cm.mock(0x00424320, (void*)&lab::MockU32<0x00424320, uint32_t>::fn);
    cm.mock(0x005BEEF0, (void*)&lab::MockU32<0x005BEEF0, uint32_t>::fn);
    cm.sites({0x0041FC8D, 0x0041FCB5, 0x0041FCC6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t list[4 + 8 * 8];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::put32(list, 0, c.rng.below(5) == 0 ? 0u : 1 + c.rng.below(7));
        for (int k = 0; k < 8; ++k) {                                // flags word at +8+8k: bit 0x4000 set / clear (and the neighbouring bits, to catch a wrong mask)
            const uint32_t f = c.rng.u32();
            lab::put32(list, 8 + 8 * k, c.rng.below(3) == 0 ? (f | 0x4000u) : c.rng.below(2) ? (f & ~0x4000u) : (f & 0x4000u));
        }
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, list); }, [&] { return h2::impl::ZEngineDataBase_MakeAutoAssignGeomsAutoAssign(self, nullptr, list); });
    }
}
