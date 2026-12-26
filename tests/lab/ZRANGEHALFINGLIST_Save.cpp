// Differential test: ZRANGEHALFINGLIST_Save (0x004A0C80, __thiscall, stream argument, RET 4) against the original code. No globals.
// Mocked: 0x0042BDC0 ZSaveGame::operator<<(int) (__thiscall, ONE stack arg = the value, RET 4; sites 004A0C8D .. 004A0CEB) logs the stream and the value and returns a random FULL
// EAX (the real one returns the stream pointer in all 32 bits); in half of the cases it also scribbles over a not yet read header dword or node data dword (each value is read right
// before its own call). The list has 0..4 nodes (next pointer at +0x10, data at +0/+4/+8). The original ends `mov al,1`: EAX = (last call result & 0xFFFFFF00) | 1, compared in full.
// The 6-byte filler `lea ebx,[ebx]` at 004A0CBA runs on the fall-through (not reproduced).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZRANGEHALFINGLIST_Save.cpp"

namespace {
alignas(16) uint8_t t_self[0x40];
alignas(16) uint8_t t_nodes[4][0x20];
alignas(16) uint8_t t_strm[0x20];
bool t_scribble = false;
uint32_t __fastcall T_MI(void* self, void*, uint32_t v) {
    lab::rec(0x0042BDC0, self, v);
    if (t_scribble) {
        const uint32_t r = lab::ret32();
        if ((r & 3) == 0) lab::put32(t_self, 4 * ((r >> 4) % 4), lab::ret32());
        else if ((r & 3) == 1) lab::put32(t_nodes[(r >> 4) % 4], 4 * ((r >> 8) % 3), lab::ret32());
    }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004A0C80, 119, ZRANGEHALFINGLIST_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A0C80;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&T_MI);
    cm.sites({0x004A0C8D, 0x004A0C98, 0x004A0CA3, 0x004A0CAE, 0x004A0CC5, 0x004A0CD0, 0x004A0CDB, 0x004A0CEB});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(t_self, sizeof t_self);
    for (int k = 0; k < 4; ++k) sc.add(t_nodes[k], sizeof t_nodes[k]);
    sc.add(t_strm, sizeof t_strm);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, t_self, sizeof t_self);
        for (int k = 0; k < 4; ++k) lab::fill(c.rng, t_nodes[k], sizeof t_nodes[k]);
        lab::fill(c.rng, t_strm, sizeof t_strm);
        const uint32_t n = c.rng.below(5);                 // 0..4 nodes
        lab::putp(t_self, 0x14, n == 0 ? nullptr : static_cast<void*>(t_nodes[0]));
        for (uint32_t k = 0; k < 4; ++k) lab::putp(t_nodes[k], 0x10, (k + 1 < n) ? static_cast<void*>(t_nodes[k + 1]) : nullptr);
        t_scribble = (i & 1) != 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(t_self, t_strm); }, [&] { return h2::impl::ZRANGEHALFINGLIST_Save(t_self, nullptr, t_strm); });
    }
}
