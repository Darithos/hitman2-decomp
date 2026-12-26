// Differential test: ZWINOBJSPRITEHOLDER_vf057 (0x005AF1E0) against the original code. Lab v2: the direct call 0x005ADEC0 (vf001, __thiscall, 1 stack arg) is mocked, and the child
// object at this+0x24 (two interchangeable child objects, kid0/kid1) is a vtable mock: slot 18 (0x48) and 20 (0x50) get the address of the original's 12-byte local and fill it
// (slot 20 also sets the "L0[0] != 0 / == 0" decision and logs the 12 bytes it sees, slot 17 (0x44) logs them again: both calls must receive the SAME buffer), slot 5 (0x14) decides
// whether the child is destroyed through slot 0 (flag 1). The mocks toggle / clear this+0x24 behind the function's back (swap mask) so a cached child pointer is detected.
// Aliasing cases put the freshly linked node on top of this+0x18/+0x1C or make this+0x1C point at the node itself: the original re-reads this+0x1C after its node stores.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf057.cpp"

namespace {
struct G {
    uint8_t* self = nullptr;
    uint8_t* kid[2] = {nullptr, nullptr};
    int      l0mode = 0;                 // 0: leave the slot-18 value, 1: L0[0] != 0, 2: L0[0] == 0 (applied by slot 20)
    uint32_t swap = 0;                   // bit0..2: slot 18 / 20 / 17 toggle this+0x24 between kid0 and kid1;  bit3: slot 5 toggles;  bit4: slot 5 clears it
    uint32_t r20 = 0;                    // result of slot 20
    uint32_t x = 0;                      // result of the 0x005ADEC0 mock
} g;

void toggle() {
    const uint32_t cur = lab::get32(g.self, 0x24);
    if (cur == (uint32_t)(uintptr_t)g.kid[0]) lab::putp(g.self, 0x24, g.kid[1]);
    else if (cur == (uint32_t)(uintptr_t)g.kid[1]) lab::putp(g.self, 0x24, g.kid[0]);
}
void logBuf(const uint32_t* b) { lab::g_env.log.push_back(b[0]); lab::g_env.log.push_back(b[1]); lab::g_env.log.push_back(b[2]); }

uint32_t __fastcall Slot18(void* kid, void*, uint32_t* buf) {                         // 0x48: fills the caller's buffer (all 12 bytes)
    lab::rec(18, kid);
    const uint32_t a = lab::ret32();
    buf[0] = (a & 3) == 0 ? 0u : lab::ret32();
    buf[1] = lab::ret32();
    buf[2] = lab::ret32();
    if (g.swap & 1) toggle();
    return lab::ret32();
}
uint32_t __fastcall Slot20(void* kid, void*, uint32_t* buf) {                         // 0x50: result reaches EAX through edi; decides L0[0]
    lab::rec(20, kid);
    logBuf(buf);                                                                       // must be what slot 18 wrote (same buffer)
    if (g.l0mode == 1) buf[0] |= 1u;
    if (g.l0mode == 2) buf[0] = 0;
    buf[1] ^= lab::ret32();
    buf[2] ^= lab::ret32();
    if (g.swap & 2) toggle();
    lab::ret32();
    return g.r20;
}
uint32_t __fastcall Slot17(void* kid, void*, uint32_t* buf) {                         // 0x44: sees what slot 20 left in the buffer
    lab::rec(17, kid);
    logBuf(buf);
    if (g.swap & 4) toggle();
    return lab::ret32();
}
uint32_t __fastcall Slot5(void* kid, void*) {                                         // 0x14: zero -> the child is destroyed
    lab::rec(5, kid);
    if (g.swap & 8) toggle();
    if (g.swap & 16) lab::put32(g.self, 0x24, 0);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __fastcall Slot0(void* kid, void*, uint32_t flag) {                          // 0: scalar deleting destructor
    lab::rec(0, kid, flag);
    return lab::ret32();
}
uint32_t __fastcall MockVf001(void* self, void*, uint32_t v) {                        // 0x005ADEC0
    lab::rec(0x005ADEC0, self, v);
    return g.x;
}
} // namespace

LAB_TEST(0x005AF1E0, 206, ZWINOBJSPRITEHOLDER_vf057) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005AF1E0;
    lab::MockVT vt;
    vt.set(0, (void*)&Slot0);
    vt.set(5, (void*)&Slot5);
    vt.set(17, (void*)&Slot17);
    vt.set(18, (void*)&Slot18);
    vt.set(20, (void*)&Slot20);
    lab::CallMocks cm;
    cm.mock(0x005ADEC0, (void*)&MockVf001);
    cm.sites({0x005AF25C});                                                           // the `call 0x005adec0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], kid0[0x20], kid1[0x20], nodeBlk[0x100], argBlk[0x100], tailBlk[0x40];
    g.self = self;
    g.kid[0] = kid0;
    g.kid[1] = kid1;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(kid0, sizeof kid0);
    sc.add(kid1, sizeof kid1);
    sc.add(nodeBlk, sizeof nodeBlk);
    sc.add(argBlk, sizeof argBlk);
    sc.add(tailBlk, sizeof tailBlk);
    const uint32_t selfA = (uint32_t)(uintptr_t)self;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, kid0, sizeof kid0);
        lab::fill(c.rng, kid1, sizeof kid1);
        lab::fill(c.rng, nodeBlk, sizeof nodeBlk);
        lab::fill(c.rng, argBlk, sizeof argBlk);
        lab::fill(c.rng, tailBlk, sizeof tailBlk);
        lab::putp(kid0, 0, vt.slot);
        lab::putp(kid1, 0, vt.slot);

        const uint32_t sel = c.rng.below(16);                                           // 0..5: aliasing variants, the rest generic
        const bool childNull = (sel == 1 || sel == 4) ? true : (sel <= 5 ? false : c.rng.below(4) == 0);
        const int l0mode = (sel == 0 || sel == 2 || sel == 3) ? 1 : (sel == 5 ? 2 : (int)c.rng.below(3));
        uint32_t idx = (uint32_t)((int)c.rng.below(9) - 3);                              // -3..5
        if (sel == 0 || sel == 1) idx = 0;
        if (sel == 2) idx = 1;
        const int k = (int)c.rng.below(9) - 4;
        uint32_t r20 = (uint32_t)(uintptr_t)nodeBlk + 0x80u + 4u * (uint32_t)k;
        uint32_t x = (uint32_t)(uintptr_t)nodeBlk + 0x80u + 4u * (uint32_t)k;
        if (sel == 0) r20 = selfA + 0x18u;                                               // node lands on this+0x18 (node+4 == this+0x1C)
        if (sel == 1) x = selfA + 0x24u;
        if (sel == 2) r20 = selfA + 0x1Cu;                                               // node lands on this+0x1C
        const bool known = childNull || l0mode != 0;                                     // path (hence the node address) is known
        const bool valueIsPtr = !(childNull || l0mode == 1) || c.rng.below(2) == 0;
        uint32_t value = valueIsPtr ? (uint32_t)(uintptr_t)argBlk + 0x80u + 4u * (uint32_t)((int)c.rng.below(13) - 6) : c.rng.u32();
        uint32_t node = 0;
        if (known) {
            if (childNull) node = x - 4u + idx * 4u - 8u;
            else if (l0mode == 1) node = r20;
            else node = value + idx * 4u - 8u;
        }
        uint32_t tail = 0;
        switch (c.rng.below(3)) {
            case 1: tail = (uint32_t)(uintptr_t)tailBlk + 4u * c.rng.below(12); break;
            case 2: tail = known ? node : (uint32_t)(uintptr_t)tailBlk; break;
            default: break;
        }
        if (sel == 3) tail = r20;                                                         // this+0x1C == node
        if (sel == 4 || sel == 5) tail = node;
        if (tail != 0 && (tail < (uint32_t)(uintptr_t)tailBlk || tail >= (uint32_t)(uintptr_t)tailBlk + 0x40) && !known) tail = (uint32_t)(uintptr_t)tailBlk;

        lab::put32(self, 0x18, idx);
        lab::put32(self, 0x1C, tail);
        lab::putp(self, 0x24, childNull ? nullptr : (c.rng.coin() ? (void*)kid0 : (void*)kid1));
        g.l0mode = l0mode;
        g.swap = (c.rng.below(3) == 0) ? (c.rng.u32() & 0x1F) : 0;
        g.r20 = r20;
        g.x = x;
        uint32_t ro = 0, rm = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return ro = original(self, value); }, [&] { return rm = h2::impl::ZWINOBJSPRITEHOLDER_vf057(self, nullptr, value); });
    }
}
