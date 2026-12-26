// Differential test: ZTTFONT_vf149 (0x004C3C10) against the original code. Mocks:
//   0x005A277A  bsearch (cdecl, 5 stack args popped by the caller): the key is the address of the caller's own argument slot / local, so the mock logs the key's VALUE (not the pointer),
//               then base, count, record size 0x14 and the compare function; result 0 or a random non-zero value
//   vtable slot 113 (ZTTFONT slot at +0x1C4, __thiscall, 2 stack args, RET 8): fills the whole 0x80-byte ZString frame the original reserved with scripted dwords (the logged value is the
//               ARGUMENT (1), the buffer's address lives on the stack) and returns the buffer pointer like the real one (ends MOV EAX,ESI)
//   0x005B3060  ZString::c_str, __thiscall, no args: logs a hash of the 0x80 bytes of the object it is called on, returns a random value (unused by the original)
//   0x005B28D0  ~ZString, __thiscall, no args: logs a hash of the 0x80 bytes of the object
// Both lookups are driven to hit and miss (all four combinations); the result in EAX (the record pointer or this[0xA0]) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTTFONT_vf149.cpp"

namespace {
alignas(16) uint8_t g_self[0x100];
alignas(16) uint8_t g_list[0x40];
lab::MockVT g_vt;

uint32_t hash80(const void* p) {
    uint32_t h = 2166136261u;
    for (int i = 0; i < 0x80; ++i) { h ^= static_cast<const uint8_t*>(p)[i]; h *= 16777619u; }
    return h;
}
uint32_t __cdecl M5A277A(const void* key, uint32_t base, uint32_t count, uint32_t sz, uint32_t cmp) {
    lab::rec(0x005A277A, nullptr, base, count, sz, cmp);
    lab::g_env.log.push_back(lab::get32(key, 0));
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (r | 0x00010000u);
}
uint32_t __fastcall S113(void* self, void*, void* dst, uint32_t one) {
    lab::rec(113, self, one);
    for (uint32_t off = 0; off < 0x80; off += 4) lab::put32(dst, off, lab::ret32());
    return (uint32_t)(uintptr_t)dst;
}
uint32_t __fastcall M5B3060(void* self, void*) {
    lab::rec(0x005B3060, nullptr);
    lab::g_env.log.push_back(hash80(self));
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* self, void*) {
    lab::rec(0x005B28D0, nullptr);
    lab::g_env.log.push_back(hash80(self));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C3C10, 214, ZTTFONT_vf149) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004C3C10;
    g_vt.set(113, (void*)&S113);
    lab::CallMocks cm;
    cm.mock(0x005A277A, (void*)&M5A277A);
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x004C3C4E, 0x004C3C78, 0x004C3C8C, 0x004C3CBC});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_list, sizeof g_list);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_list, sizeof g_list);
        lab::putp(g_self, 0, g_vt.slot);
        lab::putp(g_self, 0x9C, g_list);
        const uint32_t a1 = c.rng.below(4) == 0 ? c.rng.below(0x100) : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, a1); }, [&] { return h2::impl::ZTTFONT_vf149(g_self, nullptr, a1); });
    }
}
