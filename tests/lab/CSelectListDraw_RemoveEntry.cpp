// Differential test: CSelectListDraw_RemoveEntry (0x0055B7F0, __thiscall, one stack argument, RET 4) against the original code. self holds a list of 0..5 records of 0x48 bytes at +0x9A
// (count at +0x96), a parallel dword table at +0x249A and the cursor words +0x26AA / +0x26A2 / +0x26A6 / +0x275A (small values so every comparison chain of the selection fix-up is
// reached); records' id dwords equal the entry's id half of the time. 0x00619070 (cdecl strcmpi, 2 args) answers zero a third of the time. Slot 47 of self's vtable (no args, receiver =
// this) is a naked pass-through entered with EAX = 0 that returns 0 / partial / random. All memory (the record shift and the table shift included), the call log and the full EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CSelectListDraw_RemoveEntry.cpp"

namespace {
lab::MockVT T55B7F0_vt;
alignas(16) uint8_t T55B7F0_ent[0x50];
uint32_t __cdecl T55B7F0_M619070(uint32_t a, uint32_t b) {
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : (r | 1u);
}
uint32_t __cdecl T55B7F0_H47(uint32_t eaxIn, void* ecxv) {
    lab::rec(47, ecxv);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T55B7F0_M47() {
    __asm {
        push ecx
        push eax
        call T55B7F0_H47
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0055B7F0, 316, CSelectListDraw_RemoveEntry) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0055B7F0;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&T55B7F0_M619070);
    cm.sites({0x0055B818});
    if (!cm.ok()) c.fail("call mock setup failed");
    T55B7F0_vt.set(47, (void*)&T55B7F0_M47);
    alignas(16) uint8_t self[0x2780];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(T55B7F0_ent, sizeof T55B7F0_ent);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, T55B7F0_ent, sizeof T55B7F0_ent);
        lab::putp(self, 0, T55B7F0_vt.slot);
        const uint32_t cnt = c.rng.below(6);
        lab::put32(self, 0x96, cnt);
        uint32_t id;
        std::memcpy(&id, T55B7F0_ent, 4);
        for (uint32_t k = 0; k < cnt; ++k)
            if (c.rng.below(2) == 0) lab::put32(self, 0x9A + k * 0x48, id);
        lab::put32(self, 0x26AA, c.rng.below(7));
        lab::put32(self, 0x26A2, c.rng.below(6));
        lab::put32(self, 0x26A6, c.rng.below(3));
        lab::put32(self, 0x275A, c.rng.below(7));
        if (cnt >= 1 && c.rng.below(3) == 0) {                         // bias: only the last record can match, cursor a == idx == count-1, so the deep selection chain is reached
            for (uint32_t k = 0; k + 1 < cnt; ++k) lab::put32(self, 0x9A + k * 0x48, id ^ 0x5A5A5A5Au);
            lab::put32(self, 0x9A + (cnt - 1) * 0x48, id);
            lab::put32(self, 0x26AA, cnt - 1);
            const uint32_t lim = c.rng.below(cnt + 1);
            lab::put32(self, 0x275A, lim);
            lab::put32(self, 0x26A2, lim == 0 ? 0u : lim - 1 - (c.rng.below(4) == 0 ? 1u : 0u));
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, T55B7F0_ent); }, [&] { return h2::impl::CSelectListDraw_RemoveEntry(self, nullptr, T55B7F0_ent); });
    }
}
