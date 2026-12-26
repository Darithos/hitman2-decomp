// Differential test: ZActionArbiter_vf110 (0x00462450) against the original code. Lab v2: all nine direct call sites are call mocks (tests/lab/callmock.h):
//   0x00445090 (thiscall, RET 4), 0x005BF8E0 (thiscall, RET 0; AL = 2, 0x0B, 0xFF or random with junk in EAX bits 8..31, so only the BYTE may be compared), 0x005C0150 and 0x005C0240 (thiscall, RET 8),
//   0x005BF900 (thiscall, RET 0), 0x004DFA10 (cdecl, one argument popped by the caller: returns a 0xC8-byte table block or 0).
// The virtual calls: the list object at this+0x18 (slots 18 and 20, RET 4: each WRITES THE WHOLE 12-byte local iterator it is given, R2; slot 20 stops the loop by writing 0 into the first dword
// after a random number of steps, and returns random values), the sub-object at this+0x40 (slot 1, RET 4: returns one of two entry blocks or null). this+0x18 is null in a fraction of the
// cases (the skip path) and the list pointer is sometimes swapped to a second list object inside the slot-20 mock (the original re-reads this+0x18 on every iteration).
// The iterator's address is a stack address (different for both runs) and is therefore not logged; the mocks log the receiver, the argument VALUE for the entry pointer, and the written iterator words.
// Compared: the full EAX (the table pointer or 0), the call log, and the post-state of this, both entry blocks, the table block, the list objects.
// NOT driven (untestable): this+0x101 / this+0x10D equal to the address of the argument's stack slot (a heap object cannot be there).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZActionArbiter_vf110.cpp"

namespace {
alignas(16) uint8_t g_self[0x200];
alignas(16) uint8_t g_listA[0x40];
alignas(16) uint8_t g_listB[0x40];
alignas(16) uint8_t g_entA[0x20];
alignas(16) uint8_t g_entB[0x20];
alignas(16) uint8_t g_table[0xC8];
lab::MockVT g_vtList, g_vtSub;
int g_steps = 0;

uint32_t __fastcall S18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();             // the whole 12-byte region
    lab::g_env.log.push_back(it[1]); lab::g_env.log.push_back(it[2]);
    g_steps = (int)(lab::ret32() % 5);
    return lab::ret32();
}
uint32_t __fastcall S20(void* self, void*, uint32_t* it) {
    lab::rec(20, self);
    const uint32_t r = lab::ret32();
    it[0] = (g_steps-- > 0) ? (r | 1u) : 0u;                                       // the loop ends when it[0] becomes 0
    it[1] = lab::ret32(); it[2] = lab::ret32();
    lab::g_env.log.push_back(it[0]); lab::g_env.log.push_back(it[1]); lab::g_env.log.push_back(it[2]);
    if (r & 0x100) lab::putp(g_self, 0x18, lab::get32(g_self, 0x18) == (uint32_t)(uintptr_t)g_listA ? (void*)g_listB : (void*)g_listA);   // re-read check
    return (r & 2) ? lab::ret32() : (uint32_t)(uintptr_t)(void*)g_entA;
}
uint32_t __fastcall M5BF8E0(void* self, void*) {
    lab::rec(0x005BF8E0, self);
    const uint32_t r = lab::ret32();
    static const uint32_t k[] = {2u, 2u, 0x0Bu, 0xFFu, 0u, 1u};
    const uint32_t b = (r & 8) ? k[(r >> 4) % 6] : (r >> 8) & 0xFFu;
    return (lab::ret32() & 0xFFFFFF00u) | b;                                        // junk above AL
}
uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (uint32_t)(uintptr_t)(void*)g_table : 0u;
}
} // namespace

LAB_TEST(0x00462450, 365, ZActionArbiter_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00462450;
    g_vtList.set(18, (void*)&S18);
    g_vtList.set(20, (void*)&S20);
    g_vtSub.set(1, (void*)&lab::MockPtr<1, uint32_t>::fn);
    lab::g_retPtrs = {g_entA, g_entB, nullptr};
    lab::CallMocks cm;
    cm.mock(0x00445090, (void*)&lab::MockU32<0x00445090, uint32_t>::fn);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005C0150, (void*)&lab::MockU32<0x005C0150, uint32_t, uint32_t>::fn);
    cm.mock(0x005C0240, (void*)&lab::MockU32<0x005C0240, uint32_t, uint32_t>::fn);
    cm.mock(0x005BF900, (void*)&lab::MockU32<0x005BF900>::fn);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.sites({0x0046245D, 0x004624DA, 0x004624E8, 0x004624EF, 0x00462503, 0x0046250A, 0x0046251E, 0x00462525, 0x00462581});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_listA, sizeof g_listA);
    sc.add(g_listB, sizeof g_listB);
    sc.add(g_entA, sizeof g_entA);
    sc.add(g_entB, sizeof g_entB);
    sc.add(g_table, sizeof g_table);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_listA, sizeof g_listA);
        lab::fill(c.rng, g_listB, sizeof g_listB);
        lab::fill(c.rng, g_entA, sizeof g_entA);
        lab::fill(c.rng, g_entB, sizeof g_entB);
        lab::fill(c.rng, g_table, sizeof g_table);
        lab::putp(g_listA, 0, g_vtList.slot);
        lab::putp(g_listB, 0, g_vtList.slot);
        lab::putp(g_self, 0x40, g_vtSub.slot);                                     // the vtable of the sub-object at this+0x40
        const uint32_t pick = c.rng.below(8);
        lab::putp(g_self, 0x18, pick == 0 ? nullptr : (pick & 1) ? (void*)g_listA : (void*)g_listB);
        const uint32_t a1 = c.rng.u32();
        g_steps = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, a1); }, [&] { return h2::impl::ZActionArbiter_vf110(g_self, nullptr, a1); });
    }
    lab::g_retPtrs.clear();
}
