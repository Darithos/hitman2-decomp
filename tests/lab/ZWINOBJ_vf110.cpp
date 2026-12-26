// Differential test: ZWINOBJ_vf110 (0x004B9410) against the original code. Mocked direct callees: 0x0047E340 (__thiscall, 1 stack arg, a bare `ret 4`: logs this and the stream), 0x005C0240 (__thiscall on the
// stream, (dest, count) RET 8: called four times; call 1 and 4 write the stack locals l8 (shift count: 0..31, 32, 33, 0xFF, random) and idx (0..15 mostly, 16, 17, 0xFFFFFFFF, random) ALWAYS (the
// original would use stack garbage otherwise), call 2 writes this+0x1C or nothing, call 3 targets the original's own argument slot: it logs the dword AT the call (the stream pointer in the original: ours
// must start the buffer with the same value) and writes {0, 1, 0x7F, 0xFF, 0x100, 0x101, 0x80000000, random} or NOTHING (the slot keeps the stream pointer, so the clamp sets this+0x94 = 0xFF);
// the call-4 mock also scribbles over this+0x94 / +0x20 / +0x24 (the byte store must precede that call, the dword stores follow it), and 0x005BF900 (naked pass-through: sometimes returns WITHOUT writing
// EAX = (entry EAX & ~0xFF) | 0xFF, so the entry EAX must be idx) scribbles over this+0x20 as well. All 17 paths (16 table cases + idx > 15) are driven. The `this` block is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINOBJ_vf110.cpp"

namespace {
alignas(16) uint8_t g_self[0xA0];
int g_n = 0;

uint32_t __stdcall M47E340(void* self, void* stream) {            // only used through the thiscall wrapper below
    lab::rec(0x0047E340, self, stream);
    return lab::ret32();
}
uint32_t __fastcall M47E340c(void* self, void*, void* stream) {
    lab::rec(0x0047E340, self, stream);
    return lab::ret32();
}
uint32_t __fastcall M5C0240(void* stream, void*, uint32_t* dest, uint32_t count) {
    const int n = ++g_n;
    lab::rec(0x005C0240, stream, count);
    const uint32_t r = lab::ret32();
    static const uint32_t kv[] = {0u, 1u, 0x7Fu, 0xFFu, 0x100u, 0x101u, 0x80000000u};
    switch (n) {
        case 1: {                                                     // l8
            static const uint32_t k8[] = {0u, 1u, 5u, 31u, 32u, 33u, 0xFFu, 0x80000000u, 0xFFFFFFE0u};
            *dest = (r & 3) == 0 ? lab::ret32() : k8[(r >> 4) % 9];
            break;
        }
        case 2:                                                       // this+0x1C
            if ((r & 3) != 0) *dest = lab::ret32();
            break;
        case 3:                                                       // the argument slot
            lab::g_env.log.push_back(*dest);
            if ((r & 3) == 0) { /* nothing written */ }
            else if ((r & 3) == 1) *dest = kv[(r >> 4) % 7];
            else *dest = lab::ret32();
            break;
        default: {                                                    // idx
            const uint32_t m = (r >> 4) % 20;
            *dest = m < 16 ? m : (m == 16 ? 16u : (m == 17 ? 17u : (m == 18 ? 0xFFFFFFFFu : lab::ret32())));
            lab::put32(g_self, 0x94, lab::ret32());
            lab::put32(g_self, 0x20, lab::ret32());
            lab::put32(g_self, 0x24, lab::ret32());
            break;
        }
    }
    return lab::ret32();
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::put32(g_self, 0x20, lab::ret32());
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;
    return lab::ret32();
}
__declspec(naked) void M5BF900() {
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004B9410, 484, ZWINOBJ_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B9410;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&M47E340c);
    cm.mock(0x005C0240, (void*)&M5C0240);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x004B941C, 0x004B942A, 0x004B9437, 0x004B9445, 0x004B946D,
              0x004B949D, 0x004B94B3, 0x004B94C9, 0x004B94DF, 0x004B94F5, 0x004B950B, 0x004B9521, 0x004B9537, 0x004B954D, 0x004B9563, 0x004B9579, 0x004B958F, 0x004B95A5, 0x004B95BB, 0x004B95D1, 0x004B95E7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t stream[2][0x20];
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, stream[0], sizeof stream[0]);
        lab::fill(c.rng, stream[1], sizeof stream[1]);
        void* const st = stream[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { g_n = 0; return original(g_self, st); }, [&] { g_n = 0; return h2::impl::ZWINOBJ_vf110(g_self, nullptr, st); });
    }
}
