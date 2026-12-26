// Differential test: ZGROUP_vf169 (0x00440FC0) against the original code. Lab v2: 0x005A0ED0 (strchr, __cdecl: mocked with the real strchr result so it points into the path),
// 0x00429240 (node check, __thiscall, scripted zero / non-zero), 0x00619100 (compare, __cdecl, scripted) are mocked; vtable slot 144 (RET 8) of the child objects is a naked
// mock that sometimes returns its ENTRY EAX unchanged (the original calls with EAX = 0, so the reimplementation must preload EAX = 0). The list is a chain of 40 nodes.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_vf169.cpp"

namespace {
uint32_t __cdecl M5A0ED0(const char* s, uint32_t ch) {
    lab::rec(0x5A0ED0, s, ch);
    return (uint32_t)(uintptr_t)strchr(s, (int)ch);
}
uint32_t __cdecl M619100(const char* a, const char* b, uint32_t n) {
    lab::rec(0x619100, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b, n);
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0u : (r | 2);
}
uint32_t __cdecl H144(void* ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(144, ecxv, a1, a2);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void MV144() {                                   // __thiscall(ecx, a1, a2), RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H144
        add  esp, 16
        ret  8
    }
}
uint32_t __cdecl H429240(void* ecxv) {
    lab::rec(0x429240, ecxv);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
__declspec(naked) void M429240() {                                 // __thiscall, no args; the real callee preserves ECX (the original keeps using it)
    __asm {
        push ecx
        push ecx
        call H429240
        add  esp, 4
        pop  ecx
        ret
    }
}
constexpr int NN = 40;
alignas(16) uint8_t g_node[NN][0x70];
alignas(16) uint8_t g_child[NN][0x40];
alignas(16) char g_name[NN][48];
} // namespace

LAB_TEST(0x00440FC0, 214, ZGROUP_vf169) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*, uint32_t);
    const Fn original = (Fn)0x00440FC0;
    lab::CallMocks cm;
    cm.mock(0x005A0ED0, (void*)&M5A0ED0);
    cm.mock(0x00429240, (void*)&M429240);
    cm.mock(0x00619100, (void*)&M619100);
    cm.sites({0x00440FCE, 0x00440FF9, 0x00441048, 0x0044105F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) char path[64];
    lab::MockVT vt;
    vt.set(144, (void*)&MV144);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(path, sizeof path);
    for (int k = 0; k < NN; ++k) { sc.add(g_node[k], sizeof g_node[k]); sc.add(g_child[k], sizeof g_child[k]); sc.add(g_name[k], sizeof g_name[k]); }
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        // path: a component of `len` chars (no NUL, no '\\'), then NUL (kind 0), '\\' + 1..5 chars + NUL (kind 1) or '\\' + NUL (kind 2)
        lab::fill(c.rng, path, sizeof path);
        for (char& ch : path) if (ch == 0 || ch == '\\') ch = 'q';
        const uint32_t len = c.rng.below(4) == 0 ? 8u : c.rng.below(20);
        const uint32_t kind = c.rng.below(3);
        if (kind == 0) path[len] = 0;
        else if (kind == 1) { path[len] = '\\'; path[len + 1 + 1 + c.rng.below(5)] = 0; }
        else { path[len] = '\\'; path[len + 1] = 0; }
        for (int k = 0; k < NN; ++k) {
            lab::fill(c.rng, g_node[k], sizeof g_node[k]);
            lab::fill(c.rng, g_child[k], sizeof g_child[k]);
            lab::fill(c.rng, g_name[k], sizeof g_name[k]);
            lab::putp(g_node[k], 0x54, g_child[k]);
            lab::putp(g_node[k], 0x60, g_node[k + 1 < NN ? k + 1 : k]);
            lab::putp(g_child[k], 0, vt.slot);
            // name: same length as the component (about half the time), a different length, or null
            const uint32_t sel = c.rng.below(6);
            uint32_t nl = (sel < 3) ? len : c.rng.below(30);
            for (uint32_t q = 0; q < nl; ++q) if (g_name[k][q] == 0) g_name[k][q] = 'n';
            g_name[k][nl] = 0;
            lab::put32(g_child[k], 4, sel == 5 ? 0u : (uint32_t)(uintptr_t)g_name[k]);
        }
        lab::putp(self, 0x50, g_node[0]);
        const uint32_t mask = c.rng.below(4) == 0 ? 0u : c.rng.u32() | 1u;
        for (int k = 0; k < NN; ++k) {
            const uint32_t fl = lab::get32(g_child[k], 0x30);
            lab::put32(g_child[k], 0x30, c.rng.below(3) == 0 ? (fl | mask) : (fl & ~mask));
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, path, mask); }, [&] { return h2::impl::ZGROUP_vf169(self, nullptr, path, mask); });
    }
}
