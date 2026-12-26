// Differential test: ZGEOM_vf026 (0x0043C7D0) against the original code.
//   * 0x005BDBA0 (__thiscall, no args) returns a full EAX whose AL is zero about a third of the time (the result is returned in full on that path, junk upper bits included).
//   * the container (this->0x10)->8 is a mock object with vf18 (begin) and vf20 (next: rewrites ALL 12 bytes of the iterator, sets its first dword to 0 about a quarter of the time,
//     returns a handle) -- both also sometimes re-point this->0x10, so the "re-read through this on every call" order is checked.
//   * 0x0040D7D0 (handle -> object, ECX = handle), 0x005C09F0 (writes its argument at *this, like the real one) and the elements' vf0 (4 stack args) are mocked.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf026.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_d[2] = {nullptr, nullptr};
uint8_t* g_item[3] = {nullptr, nullptr, nullptr};

void Repoint(uint32_t k) { if (k & 1) lab::putp(g_self, 0x10, g_d[(k >> 1) & 1]); }

uint32_t __fastcall OkMock(void* ecx, void*) {
    lab::rec(0x005BDBA0, ecx);
    const uint32_t k = lab::ret32();
    uint32_t r = lab::ret32();
    if (k % 3 == 0) r &= 0xFFFFFF00u;                                // AL == 0 (upper bits stay random junk)
    else if ((r & 0xFFu) == 0) r |= 1u;
    return r;
}
void __fastcall Slot18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    for (int j = 0; j < 3; ++j) it[j] = lab::ret32();               // the whole 12 bytes
    Repoint(lab::ret32());
}
uint32_t __fastcall Slot20(void* self, void*, uint32_t* it) {
    lab::rec(20, self, it[0], it[1], it[2]);                         // the iterator state the original passes on
    const uint32_t k = lab::ret32();
    it[0] = ((k & 3) == 0) ? 0u : (lab::ret32() | 1u);              // zero ends the walk
    it[1] = lab::ret32();
    it[2] = lab::ret32();
    Repoint(k >> 4);
    return lab::ret32();                                             // a handle
}
uint32_t __fastcall ObjMock(void* ecx, void*) {
    lab::rec(0x0040D7D0, ecx);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_item[lab::ret32() % 3]));
}
uint32_t __fastcall SetMock(void* self, void*, uint32_t a) {
    lab::rec(0x005C09F0, self, a);
    lab::put32(self, 0, a);
    return lab::ret32();
}
}

LAB_TEST(0x0043C7D0, 153, ZGEOM_vf026) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);   // RET 0x10
    const Fn original = (Fn)0x0043C7D0;
    lab::MockVT vtList, vtItem;
    vtList.set(18, (void*)&Slot18);
    vtList.set(20, (void*)&Slot20);
    vtItem.set(0, (void*)&lab::MockU32<0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x005BDBA0, (void*)&OkMock);
    cm.mock(0x0040D7D0, (void*)&ObjMock);
    cm.mock(0x005C09F0, (void*)&SetMock);
    cm.sites({0x0043C7D9, 0x0043C822, 0x0043C830});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], dA[0x40], dB[0x40], listA[0x40], listB[0x40], item0[0x60], item1[0x60], item2[0x60];
    g_self = self; g_d[0] = dA; g_d[1] = dB; g_item[0] = item0; g_item[1] = item1; g_item[2] = item2;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(dA, sizeof dA); sc.add(dB, sizeof dB); sc.add(listA, sizeof listA); sc.add(listB, sizeof listB);
    sc.add(item0, sizeof item0); sc.add(item1, sizeof item1); sc.add(item2, sizeof item2);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, dA, sizeof dA); lab::fill(c.rng, dB, sizeof dB);
        lab::fill(c.rng, listA, sizeof listA); lab::fill(c.rng, listB, sizeof listB);
        lab::fill(c.rng, item0, sizeof item0); lab::fill(c.rng, item1, sizeof item1); lab::fill(c.rng, item2, sizeof item2);
        lab::putp(listA, 0, vtList.slot);
        lab::putp(listB, 0, vtList.slot);
        lab::putp(item0, 0, vtItem.slot);
        lab::putp(item1, 0, vtItem.slot);
        lab::putp(item2, 0, vtItem.slot);
        lab::putp(dA, 8, listA);
        lab::putp(dB, 8, listB);
        if ((i & 7) == 0) lab::putp(self, 0x10, dA), lab::put32(dA, 8, 0);   // no container: EAX = this->0x10
        else lab::putp(self, 0x10, (c.rng.u32() & 1) ? dA : dB);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); },
                  [&] { return h2::impl::ZGEOM_vf026(self, nullptr, a1, a2, a3, a4); });
    }
}
