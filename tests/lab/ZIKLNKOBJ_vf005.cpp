// Differential test: ZIKLNKOBJ_vf005 (0x004701D0) against the original code. Some mock methods also swap this+0x1F1 to a second list object (same vtable), so every re-read of the field is observable. Direct callees mocked at their call sites (tests/lab/callmock.h):
//   0x0047C0E0 (header save, site 0x004701DC, RET 4): scripted full EAX whose AL is 0 about a quarter of the time (the early return hands that full EAX back);
//   0x0042BDC0 (stream write of a dword, 8 sites, RET 4): logs the stream and the value, scripted full EAX (the original returns it with AL forced to 1 on two paths). It can also zero this+0x1F1
//   at the 6th call (the count write), so the list pointer re-read after it is null;  0x0042BE00 (byte write, RET 4);  0x0046FA00 (two sites, RET 8: stream, owner).
//   The link list at this+0x1F1 (unaligned) is a mock object: slot 5 = count (zero about half of the time), slot 18 = begin(it) and slot 20 = next(it), which write all 12 bytes of the iterator
//   buffer (it[0] zero a third of the time: that ends the loop) and return one of two element objects (never null: the original dereferences it); next logs the buffer it finds.
//   Elements: slot 1 (id, no args) and slot 5 (save(stream), 1 arg). Paths driven: header fail, no list, count 0, count != 0 with the list gone, empty iteration, full loops.
//   The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf005.cpp"

namespace {
int g_n = 0;
bool g_kill = false;
bool g_swap = false;
void* g_self = nullptr;
uint8_t* g_lists[2] = {nullptr, nullptr};
alignas(16) uint8_t g_el[2][0x40];
// A mock method that may swap this+0x1F1 between the two list objects (same vtable): the original re-reads the field before every use, so a reimplementation that kept a stale pointer logs another `this`.
void maybeSwap() {
    if (!g_swap || (lab::ret32() & 3) != 0) return;
    const uint32_t cur = lab::get32(g_self, 0x1F1);
    if (cur) lab::putp(g_self, 0x1F1, cur == (uint32_t)(uintptr_t)g_lists[0] ? (void*)g_lists[1] : (void*)g_lists[0]);
}
uint32_t __fastcall S5(void* self, void*) {
    lab::rec(5u, self);
    const uint32_t r = lab::ret32();
    maybeSwap();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __fastcall E1(void* self, void*) {
    lab::rec(1u, self);
    const uint32_t r = lab::ret32();
    maybeSwap();
    return r;
}
uint32_t __fastcall E5(void* self, void*, void* s) {
    lab::rec(5u, self, s);
    const uint32_t r = lab::ret32();
    maybeSwap();
    return r;
}
uint32_t __fastcall M47C0E0(void* self, void*, void* s) {
    lab::rec(0x0047C0E0u, self, s);
    const uint32_t r = lab::ret32();
    const uint32_t v = lab::ret32();
    return ((r & 3) == 0) ? (v & 0xFFFFFF00u) : ((v & 0xFFFFFF00u) | (1u + ((v & 0xFF) % 255u)));
}
uint32_t __fastcall M42BDC0(void* self, void*, uint32_t v) {
    lab::rec(0x0042BDC0u, self, v);
    ++g_n;
    if (g_kill && g_n == 6) lab::put32(g_self, 0x1F1, 0);
    else if (g_swap && g_n == 6 && lab::get32(g_self, 0x1F1)) lab::putp(g_self, 0x1F1, lab::get32(g_self, 0x1F1) == (uint32_t)(uintptr_t)g_lists[0] ? (void*)g_lists[1] : (void*)g_lists[0]);
    return lab::ret32();
}
uint32_t __fastcall S18(void* self, void*, void* it) {
    lab::rec(18u, self);
    for (int k = 0; k < 3; ++k) lab::put32(it, 4 * k, lab::ret32());
    maybeSwap();
    return lab::ret32();
}
uint32_t __fastcall S20(void* self, void*, void* it) {
    lab::rec(20u, self, lab::get32(it, 0), lab::get32(it, 4), lab::get32(it, 8));
    const uint32_t r = lab::ret32();
    lab::put32(it, 0, (r % 3 == 0) ? 0u : (lab::ret32() | 1u));
    lab::put32(it, 4, lab::ret32());
    lab::put32(it, 8, lab::ret32());
    maybeSwap();
    return (uint32_t)(uintptr_t)g_el[lab::ret32() & 1];
}
} // namespace

LAB_TEST(0x004701D0, 310, ZIKLNKOBJ_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004701D0;
    lab::MockVT lvt, evt;
    lvt.set(5, (void*)&S5);
    lvt.set(18, (void*)&S18);
    lvt.set(20, (void*)&S20);
    evt.set(1, (void*)&E1);
    evt.set(5, (void*)&E5);
    lab::CallMocks cm;
    cm.mock(0x0047C0E0, (void*)&M47C0E0);
    cm.mock(0x0042BDC0, (void*)&M42BDC0);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0046FA00, (void*)&lab::MockU32<0x0046FA00, void*, void*>::fn);
    cm.sites({0x004701DC, 0x004701F7, 0x00470207, 0x00470215, 0x00470223, 0x00470231, 0x0047023F, 0x0047024C, 0x00470259, 0x00470283, 0x004702C0, 0x004702F6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x240];
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t list[0x40];
    alignas(16) uint8_t list2[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(list, sizeof list);
    sc.add(list2, sizeof list2);
    sc.add(g_el[0], 0x40);
    sc.add(g_el[1], 0x40);
    g_self = self;
    g_lists[0] = list;
    g_lists[1] = list2;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, list2, sizeof list2);
        lab::fill(c.rng, g_el[0], 0x40);
        lab::fill(c.rng, g_el[1], 0x40);
        lab::putp(list, 0, lvt.slot);
        lab::putp(list2, 0, lvt.slot);
        lab::putp(g_el[0], 0, evt.slot);
        lab::putp(g_el[1], 0, evt.slot);
        lab::putp(self, 0x1F1, (c.rng.below(6) == 0) ? nullptr : (void*)list);
        g_kill = c.rng.below(4) == 0;
        g_swap = c.rng.below(3) == 0;
        lab::Both(c, sc, c.rng.u32(), [&] { g_n = 0; return original(self, stream); }, [&] { g_n = 0; return h2::impl::ZIKLNKOBJ_vf005(self, nullptr, stream); });
    }
}
