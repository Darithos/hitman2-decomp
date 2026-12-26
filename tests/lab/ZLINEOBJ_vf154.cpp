// Differential test: ZLINEOBJ_vf154 (0x004C0B60) against the original code. The "string_ops" blocker is only a MOVSX; EAX is the sign-extended byte at result+0x10.
// Mocks: direct call 0x005B2410 (__thiscall, ECX = the cursor pointer, no stack arg, full EAX), virtual slot 149 of the object at this+0x120 (1 stack arg, returns a pointer to
// one of several result blocks). The decode mock also SWAPS the vtable pointer of that object half of the time: the original loaded it into EDI before the decode call and keeps
// using that one, so a reimplementation that re-reads the vtable afterwards calls the wrong slot and the call log shows it.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLINEOBJ_vf154.cpp"

namespace {
alignas(16) uint8_t g_obj[0x40];
lab::MockVT* g_vt2 = nullptr;
bool g_swap = false;
uint32_t __fastcall Decode(void* self, void*) {                                         // 0x005B2410: thiscall, no stack args
    lab::rec(0x005B2410, self);
    if (g_swap) lab::putp(g_obj, 0, g_vt2->slot);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C0B60, 37, ZLINEOBJ_vf154) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                                    // RET 4
    const Fn original = (Fn)0x004C0B60;
    lab::MockVT vt, vt2;
    vt.set(149, (void*)&lab::MockPtr<149, uint32_t>::fn);
    vt2.set(149, (void*)&lab::MockPtr<1149, uint32_t>::fn);                             // different log id: shows which vtable was used
    g_vt2 = &vt2;
    lab::CallMocks cm;
    cm.mock(0x005B2410, (void*)&Decode);
    cm.sites({0x004C0B6E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t res[4][0x40];
    alignas(16) uint8_t cursor[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_obj, sizeof g_obj);
    for (auto& r : res) sc.add(r, sizeof r);
    sc.add(cursor, sizeof cursor);
    lab::g_retPtrs.clear();
    for (auto& r : res) lab::g_retPtrs.push_back(r);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_obj, sizeof g_obj);
        for (auto& r : res) { lab::fill(c.rng, r, sizeof r); r[0x10] = (c.rng.u32() & 1) ? (uint8_t)(0x80 | (c.rng.u32() & 0x7F)) : (uint8_t)(c.rng.u32() & 0x7F); }   // negative and positive bytes
        lab::fill(c.rng, cursor, sizeof cursor);
        lab::putp(self, 0x120, g_obj);
        lab::putp(g_obj, 0, vt.slot);
        g_swap = (c.rng.u32() & 1) != 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cursor); }, [&] { return h2::impl::ZLINEOBJ_vf154(self, nullptr, cursor); });
    }
}
