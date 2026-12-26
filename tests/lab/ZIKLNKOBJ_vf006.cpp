// Differential test: ZIKLNKOBJ_vf006 (0x00470310) against the original code (an SEH-frame function: the frame only matters when an exception is raised, which the lab does not drive).
//   Mock methods (slot 241, element slot 6, list slots 1 and 12) sometimes swap this+0x1F1 between the two list objects (same vtable), so every re-read of the field after a call is observable.
//   Direct callees mocked at their call sites (tests/lab/callmock.h):
//     0x0047C280 (header load, RET 4): scripted full EAX with AL == 0 about a quarter of the time (the early return hands that EAX back);
//     0x0042BDE0 (stream dword reader, 7 sites, RET 4): writes a scripted dword through the pointer argument; a destination on the stack (the counter / the temp) gets a small value 0..4 (loop count),
//       destinations inside the object are logged by address;  0x0042BE20 (byte reader, writes 1 byte);  0x0046FAA0 (RET 8, two sites);
//     0x004DFA10 (__cdecl allocation of 0x28): returns a block or NULL (alloc-null path);  0x005AEDD0 (list constructor, RET 8, this = the block): returns one of two list objects (the stored value is the
//       constructor's result, not the allocation);  0x004724A0 (RET 4): scripted full EAX (returned with AL = 1).
//   Virtual: this slot 205 (no args), slot 241 (1 arg: the value just read; returns one of two element objects and, when this+0x1F1 is NULL because the allocation failed, repairs it, otherwise the original
//   would crash on page 0), element slot 6 (1 arg), list slot 1 (add, 1 arg) and slot 12 (1 arg 0).  The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf006.cpp"

namespace {
alignas(16) uint8_t g_el[2][0x40];
alignas(16) uint8_t g_list[2][0x40];
void* g_self = nullptr;
// A mock method that may swap this+0x1F1 between the two list objects (same vtable): the original re-reads the field before every use, so a stale pointer in the reimplementation logs another `this`.
void maybeSwap() {
    if ((lab::ret32() & 3) != 0) return;
    const uint32_t cur = lab::get32(g_self, 0x1F1);
    if (cur == (uint32_t)(uintptr_t)g_list[0]) lab::putp(g_self, 0x1F1, g_list[1]);
    else if (cur == (uint32_t)(uintptr_t)g_list[1]) lab::putp(g_self, 0x1F1, g_list[0]);
}
uint8_t* g_selfLo = nullptr;
uint8_t* g_selfHi = nullptr;
uint32_t g_allocRet = 0;
uint32_t __fastcall MHdr(void* self, void*, void* s) {
    lab::rec(0x0047C280u, self, s);
    const uint32_t r = lab::ret32();
    const uint32_t v = lab::ret32();
    return ((r & 3) == 0) ? (v & 0xFFFFFF00u) : ((v & 0xFFFFFF00u) | (1u + ((v & 0xFF) % 255u)));
}
bool inSelf(const void* p) { return (const uint8_t*)p >= g_selfLo && (const uint8_t*)p < g_selfHi; }
uint32_t __fastcall MRead(void* self, void*, void* dest) {
    if (inSelf(dest)) {
        lab::rec(0x0042BDE0u, self, (uint32_t)(uintptr_t)dest);
        lab::put32(dest, 0, lab::ret32());
    } else {
        lab::rec(0x0042BDE0u, self, 0xFFFFFFFFu);
        lab::put32(dest, 0, lab::ret32() % 5u);
    }
    return lab::ret32();
}
uint32_t __fastcall MReadByte(void* self, void*, void* dest) {
    lab::rec(0x0042BE20u, self, (uint32_t)(uintptr_t)dest);
    *(uint8_t*)dest = (uint8_t)lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl MAlloc(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    return g_allocRet;
}
uint32_t __fastcall MCtor(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005AEDD0u, self, a, b);
    return (uint32_t)(uintptr_t)g_list[lab::ret32() & 1];
}
uint32_t __fastcall S241(void* self, void*, uint32_t v) {
    lab::rec(241u, self, v);
    if (lab::get32(self, 0x1F1) == 0) lab::putp(self, 0x1F1, g_list[0]);
    maybeSwap();
    return (uint32_t)(uintptr_t)g_el[lab::ret32() & 1];
}
uint32_t __fastcall E6(void* self, void*, void* s) {
    lab::rec(6u, self, s);
    const uint32_t r = lab::ret32();
    maybeSwap();
    return r;
}
uint32_t __fastcall L1(void* self, void*, void* e) {
    lab::rec(1u, self, e);
    const uint32_t r = lab::ret32();
    maybeSwap();
    return r;
}
uint32_t __fastcall L12(void* self, void*, uint32_t a) {
    lab::rec(12u, self, a);
    const uint32_t r = lab::ret32();
    maybeSwap();
    return r;
}
} // namespace

LAB_TEST(0x00470310, 394, ZIKLNKOBJ_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00470310;
    lab::MockVT vt, evt, lvt;
    vt.set(205, (void*)&lab::MockU32<205>::fn);
    vt.set(241, (void*)&S241);
    evt.set(6, (void*)&E6);
    lvt.set(1, (void*)&L1);
    lvt.set(12, (void*)&L12);
    lab::CallMocks cm;
    cm.mock(0x0047C280, (void*)&MHdr);
    cm.mock(0x0042BDE0, (void*)&MRead);
    cm.mock(0x0042BE20, (void*)&MReadByte);
    cm.mock(0x0046FAA0, (void*)&lab::MockU32<0x0046FAA0, void*, void*>::fn);
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005AEDD0, (void*)&MCtor);
    cm.mock(0x004724A0, (void*)&lab::MockU32<0x004724A0, uint32_t>::fn);
    cm.sites({0x0047032F, 0x0047035E, 0x0047036C, 0x0047037A, 0x00470388, 0x00470396, 0x004703A4, 0x004703B1, 0x004703BE, 0x004703CA, 0x004703DD, 0x004703FB, 0x00470430, 0x00470480});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x240];
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t sub[0x20];
    alignas(16) uint8_t blk[0x40];
    g_self = self;
    g_selfLo = self;
    g_selfHi = self + sizeof self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(sub, sizeof sub);
    sc.add(blk, sizeof blk);
    sc.add(g_el[0], 0x40);
    sc.add(g_el[1], 0x40);
    sc.add(g_list[0], 0x40);
    sc.add(g_list[1], 0x40);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, sub, sizeof sub);
        lab::fill(c.rng, blk, sizeof blk);
        for (int k = 0; k < 2; ++k) {
            lab::fill(c.rng, g_el[k], 0x40);
            lab::fill(c.rng, g_list[k], 0x40);
            lab::putp(g_el[k], 0, evt.slot);
            lab::putp(g_list[k], 0, lvt.slot);
        }
        lab::putp(self, 0, vt.slot);
        lab::putp(blk, 0, lvt.slot);                                              // the raw allocation also looks like a list object (a stale/wrong store is then a log mismatch, not a crash)
        lab::putp(self, 0x1F5, sub);
        g_allocRet = (c.rng.below(5) == 0) ? 0u : (uint32_t)(uintptr_t)blk;
        lab::putp(self, 0x1F1, (c.rng.below(3) == 0) ? nullptr : (void*)g_list[1]);   // stale list pointer: overwritten on every path that gets past the count
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZIKLNKOBJ_vf006(self, nullptr, stream); });
    }
}
