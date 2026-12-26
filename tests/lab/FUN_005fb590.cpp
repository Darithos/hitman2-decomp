// Differential test: FUN_005fb590 (0x005FB590, __thiscall, one out pointer, RET 4) against the original code. g_pSysInterface (sysif.h) holds the limit at +0x38 (read through the .rdata
// pointer cell 0x006643D8). The container object at this+8 is a mock with vtable slots 18 (0x48: start iteration, one stack arg = iterator address) and 21 (0x54: next entry or 0). Slot 21
// returns 0, a pointer to one of four entry blocks (key dword at +8: limit-1 / limit / limit+1 / random, so the signed `jge` is driven both ways), or the SENTINEL entry (iterator-12, whose +8
// is the address of the frame local the original compares with: the mock never logs stack addresses). Both mocks write 12 bytes at the iterator argument (R2) and log only slot and receiver.
// this+8 is null in some cases. EAX = a1 in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005fb590.cpp"

namespace {
uint8_t* s_fb590_ents = nullptr;                       // 4 entry blocks of 0x10 bytes
void __fastcall fb590_M18(void* self, void*, uint32_t it) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) { const uint32_t v = lab::ret32(); std::memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(it) + 4u * k), &v, 4); }
}
uint32_t __fastcall fb590_M21(void* self, void*, uint32_t it) {
    lab::rec(21, self);
    for (int k = 0; k < 3; ++k) { const uint32_t v = lab::ret32(); std::memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(it) + 4u * k), &v, 4); }
    const uint32_t r = lab::ret32();
    switch (r % 6) {
        case 0: return 0u;
        case 1: return it - 12u;                       // the sentinel: entry+8 == &local[0]
        default: return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s_fb590_ents + 0x10 * ((r / 6) % 4)));
    }
}
} // namespace

LAB_TEST(0x005FB590, 102, FUN_005fb590) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t*);
    const Fn original = (Fn)0x005FB590;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t recv[0x20];
    alignas(16) uint8_t ents[4][0x10];
    alignas(16) uint8_t outBlk[0x10];
    s_fb590_ents = &ents[0][0];
    lab::MockVT vt;
    vt.set(18, (void*)&fb590_M18);
    vt.set(21, (void*)&fb590_M21);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recv, sizeof recv);
    sc.add(ents, sizeof ents);
    sc.add(outBlk, sizeof outBlk);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recv, sizeof recv);
        lab::fill(c.rng, ents, sizeof ents);
        lab::fill(c.rng, outBlk, sizeof outBlk);
        sys.fill(c.rng);
        lab::putp(recv, 0, vt.slot);
        const uint32_t limit = lab::get32(sys.blk, 0x38);
        for (int e = 0; e < 4; ++e) {
            const uint32_t pick = c.rng.below(4);
            lab::put32(ents[e], 8, pick == 0 ? limit - 1 : pick == 1 ? limit : pick == 2 ? limit + 1 : c.rng.u32());
        }
        lab::putp(self, 8, c.rng.below(8) == 0 ? nullptr : (void*)recv);
        uint32_t* const out = reinterpret_cast<uint32_t*>(outBlk + 4);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out); }, [&] { return h2::impl::FUN_005fb590(self, nullptr, out); });
    }
}
