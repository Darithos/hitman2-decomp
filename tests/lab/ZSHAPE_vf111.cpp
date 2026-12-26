// Differential test: ZSHAPE_vf111 (0x0044F6B0) against the original code. Mocks: the base copy 0x0043C870 (thiscall, one stack arg, site 0x0044F6B9), a1's slot 115 (+0x1CC, RET 4: a NAKED
// pass-through that returns its ENTRY EAX unchanged, or a random value with AL = 0 / 1 / other), and the manager's slot 45 (+0xB4, RET 4, the TAIL target: naked pass-through returning 0, a
// random value or its entry EAX = the vtable pointer). The vtable of a1 is 256-byte aligned for half of the iterations, so the pass-through result has AL = 0 and exit 1 returns the vtable
// pointer itself (a reimplementation that did not preload EAX would differ). Globals: g_pSysInterface (SysIf fixture; the engine's dword +0x1C47 = P, the heap block start with its header
// dword at P-8) and 0x006A8C58 (the manager object). The link q = a1+0x1C is driven around P and P + size (below, at, inside, last byte, end, above), P = 0, q = 0.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSHAPE_vf111.cpp"

namespace {
uint32_t __cdecl HV(void* self, uint32_t eaxIn, uint32_t id, uint32_t a1) {
    lab::rec(id, self, a1);
    const uint32_t r = lab::ret32();
    switch (r & 7) {
        case 0: case 1: return eaxIn;
        case 2: return lab::ret32() & 0xFFFFFF00u;                    // AL = 0
        case 3: return (lab::ret32() & 0xFFFFFF00u) | 1u;             // AL = 1
        case 4: return 0u;
        default: return lab::ret32();
    }
}
__declspec(naked) void M115() {
    __asm {
        push dword ptr [esp + 4]
        push 115
        push eax
        push ecx
        call HV
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void M45() {
    __asm {
        push dword ptr [esp + 4]
        push 45
        push eax
        push ecx
        call HV
        add  esp, 16
        ret  4
    }
}
alignas(256) lab::MockVT g_vtA;                                      // slot[0] is 256-byte aligned: its low byte is 0
lab::MockVT g_vtB;
lab::MockVT g_vtMgr;
} // namespace

LAB_TEST(0x0044F6B0, 115, ZSHAPE_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0044F6B0;
    lab::CallMocks cm;
    cm.mock(0x0043C870, (void*)&lab::MockU32<0x0043C870, void*>::fn);
    cm.sites({0x0044F6B9});
    if (!cm.ok()) c.fail("call mock setup failed");
    g_vtA.set(115, (void*)&M115);
    g_vtB.set(115, (void*)&M115);
    g_vtMgr.set(45, (void*)&M45);
    alignas(16) uint8_t self[0x40], a1[0x40], heap[0x100], mgr[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1, sizeof a1);
    sc.add(heap, sizeof heap);
    sys.declare(sc);
    sc.globalPtr(0x006A8C58, mgr, sizeof mgr);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1, sizeof a1);
        lab::fill(c.rng, heap, sizeof heap);
        lab::fill(c.rng, mgr, sizeof mgr);
        sys.fill(c.rng);
        lab::putp(a1, 0, (i & 1) ? g_vtA.slot : g_vtB.slot);
        lab::putp(mgr, 0, g_vtMgr.slot);
        // heap block: P = heap + 8 + k, header dword at P-8 (low 29 bits = size, the top bits are flags)
        const uint32_t P0 = (uint32_t)(uintptr_t)heap + 8u + c.rng.below(0x20);
        static const uint32_t sizes[] = {0u, 1u, 0x10u, 0x40u, 0x1FFFFFFFu};
        const uint32_t size = sizes[c.rng.below(5)];
        lab::put32(heap, P0 - (uint32_t)(uintptr_t)heap - 8u, size | (c.rng.u32() & 0xE0000000u));
        uint32_t P = P0;
        if (c.rng.below(8) == 0) P = 0;
        lab::put32(sys.engine, 0x1C47, P);
        uint32_t q;
        switch (c.rng.below(9)) {
            case 0: q = P - 1u; break;
            case 1: q = P; break;
            case 2: q = P + (size ? c.rng.below(size < 0x40u ? size : 0x40u) : 0u); break;
            case 3: q = P + size - 1u; break;
            case 4: q = P + size; break;
            case 5: q = P + size + 1u; break;
            case 6: q = P + size + c.rng.below(0x1000); break;
            case 7: q = c.rng.u32(); break;
            default: q = c.rng.below(0x100); break;
        }
        if (c.rng.below(12) == 0) q = 0;
        lab::put32(a1, 0x1C, q);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZSHAPE_vf111(self, nullptr, a1); });
    }
}
