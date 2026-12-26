// Differential test: CDoorBase_OpenGates (0x004CE5A0, __thiscall, no stack argument, plain RET; the original returns the caller's EAX only on the dead `this+4 == 0` path: it is called through
// lab::EaxThunk and the same K is passed as entryEax). The embedded list at this+4 has a mock vtable; slots 18 (begin) and 20 (next) write the whole 12-byte iterator (it[0] = 0 one time in three)
// and are NAKED pass-throughs (the original enters slot 18 / the loop's slot 20 with EAX = the vtable pointer): slot 20 sometimes returns its entry EAX unchanged / only AL replaced / all of EAX (the
// first slot-20 call is entered with &it, a stack address that differs between the two runs: its EAX is normalised in the log and the mock writes EAX fully there). 0x00424330 (site 4CE5DD):
// __thiscall on the engine object, one stack argument (the entry), RET 4; returns a mock object (slot 133, no argument) or 0 (a third of the time).
// Global fixture: g_pSysInterface 0x006A8C64 (sysif.h). The `this+4 == 0` path is dead and not driven.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/CDoorBase_OpenGates.cpp"

namespace {
alignas(16) uint8_t g_objs[3][0x40];
uint32_t __cdecl stf_og_H18(void* ecxv, uint32_t eaxIn, uint32_t* it) {
    lab::rec(18, ecxv, eaxIn, it != nullptr);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl stf_og_H20(void* ecxv, uint32_t eaxIn, uint32_t* it) {
    const bool stackEax = (eaxIn == reinterpret_cast<uint32_t>(it));
    lab::rec(20, ecxv, stackEax ? 0xFFFFFFFFu : eaxIn, it != nullptr);
    const uint32_t r = lab::ret32();
    it[0] = (r % 3) == 0 ? 0u : (lab::ret32() | 1u); it[1] = lab::ret32(); it[2] = lab::ret32();
    if (stackEax) return lab::ret32();
    switch ((r >> 8) % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void stf_og_M18() { __asm { push dword ptr [esp + 4]
                                              push eax
                                              push ecx
                                              call stf_og_H18
                                              add  esp, 12
                                              ret  4 } }
__declspec(naked) void stf_og_M20() { __asm { push dword ptr [esp + 4]
                                              push eax
                                              push ecx
                                              call stf_og_H20
                                              add  esp, 12
                                              ret  4 } }
uint32_t __fastcall stf_og_M424330(void* ecxv, void*, uint32_t a) {
    lab::rec(0x00424330, ecxv, a);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : reinterpret_cast<uint32_t>(g_objs[(r >> 4) % 3]);
}
} // namespace

LAB_TEST(0x004CE5A0, 105, CDoorBase_OpenGates) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004CE5A0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&stf_og_M424330);
    cm.sites({0x004CE5DD});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT listVt, objVt;
    listVt.set(18, (void*)&stf_og_M18);
    listVt.set(20, (void*)&stf_og_M20);
    objVt.set(133, (void*)&lab::MockU32<133>::fn);
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& o : g_objs) sc.add(o, sizeof o);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& o : g_objs) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, objVt.slot); }
        sys.fill(c.rng);
        lab::putp(self, 4, listVt.slot);                        // the embedded list object at this+4: its vtable
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CDoorBase_OpenGates(self, k); });
    }
}
