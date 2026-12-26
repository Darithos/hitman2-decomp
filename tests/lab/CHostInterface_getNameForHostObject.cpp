// Differential test: CHostInterface_getNameForHostObject (0x005E49D0), __stdcall-like (one stack argument, RET 4, ECX never read). The original reaches g_pSysInterface through the .rdata cell
// [0x006643D8] (= &0x006A8C64) and calls the function pointer [0x006643E4] (pristine 0x00424330, thiscall on the engine object, 1 argument, RET 4): the test patches that dword with a logging
// mock (restored afterwards) returning null / one of two test objects `o`; the strcmp-like 0x00619070 (cdecl, 2 arguments; mocked at 0x005E4A02) returns 0 half of the time; slot 9 of `o`
// returns one of two `q` objects. The names (o+4, q+4) are 0 or random pointers. EAX is a full dword at every exit (addresses of globals 0x0069C7AC / 0x00684A94 or a name pointer).
// LIMIT: the real GeomRefToPtr (0x00424330) and the real comparison never run. The system interface fixture (tests/lab/sysif.h) holds the engine object at sys+0x98.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CHostInterface_getNameForHostObject.cpp"

namespace {
struct DwordPatch {
    uintptr_t slot; uint32_t old;
    DwordPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~DwordPatch() { memcpy((void*)slot, &old, 4); }
};
alignas(16) uint8_t k49d0_o[2][0x40], k49d0_q[2][0x40];
lab::MockVT k49d0_vt;
void* __fastcall k49d0_GeomRef(void* ecxIn, void*, uint32_t ref) {
    lab::rec(0x006643E4, ecxIn, ref);
    switch (lab::ret32() % 3) {
        case 0: return nullptr;
        case 1: return k49d0_o[0];
        default: return k49d0_o[1];
    }
}
uint32_t __cdecl k49d0_Cmp(uint32_t a, uint32_t b) { lab::rec(0x00619070, nullptr, a, b); return (lab::ret32() & 1) ? 0u : (lab::ret32() | 1u); }
} // namespace

LAB_TEST(0x005E49D0, 112, CHostInterface_getNameForHostObject) {
    typedef uint32_t(__stdcall * Fn)(uint32_t);
    const Fn original = (Fn)0x005E49D0;
    DwordPatch patch(0x006643E4, (void*)&k49d0_GeomRef);
    k49d0_vt.set(9, (void*)&lab::MockPtr<9>::fn);
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(k49d0_q[0]);
    lab::g_retPtrs.push_back(k49d0_q[1]);
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&k49d0_Cmp);
    cm.sites({0x005E4A02});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::Scene sc;
    sys.declare(sc);
    sc.add(k49d0_o, sizeof k49d0_o);
    sc.add(k49d0_q, sizeof k49d0_q);

    for (int i = 0; i < 6000; ++i) {
        sys.fill(c.rng);
        lab::fill(c.rng, k49d0_o, sizeof k49d0_o);
        lab::fill(c.rng, k49d0_q, sizeof k49d0_q);
        for (auto& o : k49d0_o) {
            lab::putp(o, 0, k49d0_vt.slot);
            if (c.rng.u32() % 3 == 0) lab::put32(o, 4, 0);
        }
        for (auto& q : k49d0_q) if (c.rng.u32() % 3 == 0) lab::put32(q, 4, 0);
        const uint32_t ref = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(ref); },
                  [&] { return h2::impl::CHostInterface_getNameForHostObject(nullptr, nullptr, ref); });
    }
}
