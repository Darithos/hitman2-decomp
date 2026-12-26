// Differential test: ZGROUP_vf152 (0x00440610): loop over the child list this+0x50 (next = node+0x60) while 0x00429240(node) is non-zero, calling vf152 (+0x260) on node+0x54, then a
// computed TAIL JUMP to slot 153 (+0x264) of this with EAX = 0.
//   * 0x00429240 (thiscall, mocked at both call sites 0x00440619 / 0x00440632) answers from a flag in the node block (null node: 0); the non-zero answers include values whose low
//     byte is zero (0x100, 0x20000): the original tests the WHOLE EAX, an AL-only test would stop the loop;
//   * the node objects' slot 152 is a mock (logs the receiver); the chains are 0..5 nodes long, the first node may be null;
//   * slot 153 of this is a NAKED pass-through mock with the target's real convention (RET 0) that logs ECX and EDX and returns its ENTRY EAX unchanged half of the time: the original's EAX at
//     the jump is exactly 0, so the reimplementation only matches if it preloads EAX = 0 (EDX = the vtable pointer of this; two different vtables alternate).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_vf152.cpp"

namespace {
uint32_t __fastcall M429240(void* node, void*) {
    lab::rec(0x00429240u, node);
    if (!node) return 0u;
    const uint32_t f = lab::get32(node, 0x40) & 3u;
    if (f == 0) return 0u;
    if (f == 1) return 1u;
    return 0x100u << (lab::ret32() & 15u);
}
uint32_t __cdecl H153(void* self, uint32_t eaxIn, uint32_t edxIn) {
    lab::rec(153u, self, edxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock153() {
    __asm {
        push edx
        push eax
        push ecx
        call H153
        add  esp, 12
        ret
    }
}
lab::MockVT* g_vt[2];
uint32_t __fastcall M152(void* obj, void*) {
    lab::rec(152u, obj);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00440610, 55, ZGROUP_vf152) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00440610;
    lab::CallMocks cm;
    cm.mock(0x00429240, (void*)&M429240);
    cm.sites({0x00440619, 0x00440632});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB, vtObj;
    g_vt[0] = &vtA; g_vt[1] = &vtB;
    vtA.set(153, (void*)&Mock153);
    vtB.set(153, (void*)&Mock153);
    vtObj.set(152, (void*)&M152);
    constexpr int N = 5;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t nodes[N][0x80];
    alignas(16) uint8_t objs[N][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < N; ++k) { sc.add(nodes[k], sizeof nodes[k]); sc.add(objs[k], sizeof objs[k]); }
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (int k = 0; k < N; ++k) {
            lab::fill(c.rng, nodes[k], sizeof nodes[k]);
            lab::fill(c.rng, objs[k], sizeof objs[k]);
            lab::putp(objs[k], 0, vtObj.slot);
            lab::putp(nodes[k], 0x54, objs[k]);
            lab::putp(nodes[k], 0x60, k + 1 < N ? (void*)nodes[k + 1] : nullptr);
        }
        const int len = c.rng.below(N + 1);                         // number of nodes whose flag makes 0x00429240 answer non-zero
        for (int k = 0; k < N; ++k) {
            uint32_t f = k < len ? 1u + (c.rng.below(3) == 0 ? 1u : 0u) : 0u;
            lab::put32(nodes[k], 0x40, (lab::get32(nodes[k], 0x40) & ~3u) | f);
        }
        lab::putp(self, 0x50, c.rng.below(8) == 0 ? nullptr : (void*)nodes[0]);
        lab::putp(self, 0, g_vt[i & 1]->slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZGROUP_vf152(self, nullptr); });
    }
}
