// Differential test: ZEngineDataBase_ctor (0x0041BD70, RET 4). Lab v2 + global fixture (g_pSysInterface via SysIf: vtable slots 75 / 71 are __thiscall mocks logging their arguments).
//   Every direct call of the original is mocked (all E8 sites) and WRITES OVER the member it constructs (a random fill of a generous extent: 5AEDD0 -> this+0x18 .. +0xC8, 41BAC0 -> +0xC8 .., 5AE590,
//   5B2900 -> the string at +0xBB7, 5B1260 -> the CCom at +0x1C4B, 5B2B60 (assign) -> 0x100 bytes from +0xBB7, i.e. into the first 0x80 bytes of the 0x1008-byte `rep stosd` region): the original stores
//   its default values AFTER the calls and zeroes the two stos regions after them, so a reimplementation that moves a store or a loop across a call leaves random bytes and the byte-for-byte
//   post-state compare of the whole 0x5E00-byte object fails. The local string (the original's 0x80-byte frame room: 5B2980 fills all of it) is compared by the logged hash seen by the assign and the dtor.
//   0x004DFA10 (cdecl) returns a block or NULL (the `p ? 0x0042A7E0(p) : 0` path), 0x0042A7E0 a random full EAX that is stored at +0xAE0, 0x005B3060 a random "data pointer", 0x005B2150
//   (__fastcall ECX/EDX) 0 / non-zero for each of its two possible calls (all three outcomes of the `[+0xBAB] = 1` decision). EAX must be `this` (full 32 bits).
//   The string instructions: `rep stosd` x2 (explicit loops in the reimplementation) over regions that the mocks pre-filled.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_ctor.cpp"

namespace {
uint32_t Hash80(const void* p) {
    uint32_t h = 2166136261u;
    for (int i = 0; i < 0x80; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    return h;
}
void FillRand(void* p, size_t n) {                                                  // a few random dwords and a memset: cheap even for the traced run
    memset(p, (int)(lab::ret32() | 1u) & 0xFF, n);
    for (int i = 0; i < 4; ++i) { const uint32_t v = lab::ret32(); memcpy(static_cast<uint8_t*>(p) + (lab::ret32() % (n - 3)), &v, 4); }
}
alignas(16) uint8_t g_alloc[0x40];
bool g_nullAlloc = false;
uint32_t __fastcall M5AEDD0(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x005AEDD0u, self, a, b); FillRand(self, 0xB0); return lab::ret32(); }
uint32_t __fastcall M41BAC0(void* self, void*) { lab::rec(0x0041BAC0u, self); FillRand(self, 0x40); return lab::ret32(); }
uint32_t __fastcall M5AE590(void* self, void*) { lab::rec(0x005AE590u, self); FillRand(self, 0x20); return lab::ret32(); }
uint32_t __fastcall M5B2900(void* self, void*) { lab::rec(0x005B2900u, self); FillRand(self, 0x80); return lab::ret32(); }
uint32_t __fastcall M5B1260(void* self, void*) { lab::rec(0x005B1260u, self); FillRand(self, 0x100); return lab::ret32(); }
uint32_t __fastcall M5B2980(void* local, void*, const void* name) { lab::rec(0x005B2980u, nullptr, name); FillRand(local, 0x80); return lab::ret32(); }
uint32_t __fastcall M5B2B60(void* self, void*, const void* other) { lab::rec(0x005B2B60u, self, Hash80(other)); FillRand(self, 0x100); return lab::ret32(); }
uint32_t __fastcall M5B28D0(void* local, void*) { lab::rec(0x005B28D0u, nullptr, Hash80(local)); return lab::ret32(); }
uint32_t __cdecl M4DFA10(uint32_t n) { lab::rec(0x004DFA10u, nullptr, n); lab::ret32(); return g_nullAlloc ? 0u : (uint32_t)(uintptr_t)g_alloc; }
uint32_t __fastcall M42A7E0(void* p, void*) { lab::rec(0x0042A7E0u, p); return lab::ret32(); }
uint32_t __fastcall M5B3060(void* s, void*) { lab::rec(0x005B3060u, s); return lab::ret32(); }
uint32_t __fastcall M5B2150(uint32_t ecxv, uint32_t edxv) {
    lab::rec(0x005B2150u, nullptr, ecxv, edxv);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : (lab::ret32() | 1u);
}
} // namespace

LAB_TEST(0x0041BD70, 734, ZEngineDataBase_ctor) {
    typedef void*(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x0041BD70;
    lab::CallMocks cm;
    cm.mock(0x005AEDD0, (void*)&M5AEDD0);
    cm.mock(0x0041BAC0, (void*)&M41BAC0);
    cm.mock(0x005AE590, (void*)&M5AE590);
    cm.mock(0x005B2900, (void*)&M5B2900);
    cm.mock(0x005B1260, (void*)&M5B1260);
    cm.mock(0x005B2980, (void*)&M5B2980);
    cm.mock(0x005B2B60, (void*)&M5B2B60);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x0042A7E0, (void*)&M42A7E0);
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005B2150, (void*)&M5B2150);
    cm.sites({0x0041BDA7, 0x0041BDB9, 0x0041BDC4, 0x0041BDE5, 0x0041BDF8, 0x0041BE96, 0x0041BEAA, 0x0041BEBB, 0x0041BFCB, 0x0041BFE5, 0x0041BFFE, 0x0041C00A, 0x0041C015, 0x0041C021});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x5E00];
    alignas(16) uint8_t nameBuf[0x20];
    lab::SysIf sys;
    sys.vt.set(75, (void*)&lab::MockU32<75, uint32_t, uint32_t>::fn);
    sys.vt.set(71, (void*)&lab::MockU32<71, uint32_t, uint32_t, uint32_t>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(nameBuf, sizeof nameBuf);
    sc.add(g_alloc, sizeof g_alloc);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, nameBuf, sizeof nameBuf);
        lab::fill(c.rng, g_alloc, sizeof g_alloc);
        sys.fill(c.rng);
        g_nullAlloc = (c.rng.below(4) == 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nameBuf); }, [&] { return (void*)h2::impl::ZEngineDataBase_ctor(self, nullptr, reinterpret_cast<const char*>(nameBuf)); });
    }
}
