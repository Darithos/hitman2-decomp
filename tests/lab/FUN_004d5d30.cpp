// Differential test: FUN_004d5d30 (0x004D5D30) against the original code (called through lab::EaxThunk: the null-list path returns the caller's EAX). __thiscall, one stack
// argument (flag, low byte read), RET 4.
// Mocks: the list object (this+0x72, null in some cases): slot 18 (+0x48, &it: writes a scripted iterator dword), slot 20 (+0x50, &it: logs the iterator's value BY VALUE, its
// address differs between the runs, writes a new iterator dword (0 ends the loop, about 1 in 4) and returns an element id); direct 0x00424330 (thunk, __thiscall, one argument:
// logs ECX and the id; returns one of three object blocks, or null only for the first lookup of a round, the one the original tests); objects' slot 115 (+0x1CC, one argument:
// scripted full EAX, the original tests AL), slots 128 / 129 / 12 / 11 (no argument). Global g_pSysInterface: lab::SysIf. Full EAX compared.
// List mocks write what the real REFTAB methods write (slot 18: 12 bytes head / 0 / 1, slot 20 / 21: 8; lab::refRunInit / refRunNext; refRunSeen logs
// the iterator's upper dwords), so an iterator declared too small is overrun as in the game (round r1226a, live run 2026-12-25).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004d5d30.cpp"

namespace {
uint8_t* FUN_004d5d30_pool[3];
bool FUN_004d5d30_first;
void __fastcall FUN_004d5d30_M18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    lab::refRunInit(it, lab::ret32());
    FUN_004d5d30_first = true;
}
uint32_t __fastcall FUN_004d5d30_M20(void* self, void*, uint32_t* it) {
    lab::rec(20, self, *it);
    lab::refRunSeen(it);
    const uint32_t r = lab::ret32();
    lab::refRunNext(it, (r % 4u) == 0u ? 0u : (r | 1u), lab::get32(it, 4) + 1u);
    FUN_004d5d30_first = true;
    return lab::ret32();
}
void* __fastcall FUN_004d5d30_M424330(void* self, void*, uint32_t e) {
    lab::rec(0x00424330, self, e);
    const uint32_t r = lab::ret32();
    const bool first = FUN_004d5d30_first;
    FUN_004d5d30_first = false;
    if (first && (r % 5u) == 0u) return nullptr;
    return FUN_004d5d30_pool[(r >> 4) % 3u];
}
uint32_t __fastcall FUN_004d5d30_M115(void* self, void*, uint32_t type) {
    lab::rec(115, self, type);
    const uint32_t r = lab::ret32();
    return (r & 0x100u) ? r : (r & 0xFFFFFF00u);           // AL zero about half of the time, upper bits random
}
}

LAB_TEST(0x004D5D30, 331, FUN_004d5d30) {
    lab::FrameWatch(true);
    lab::EaxThunk th(0x004D5D30);
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&FUN_004d5d30_M424330);
    cm.sites({0x004D5D7D, 0x004D5DAB, 0x004D5DE4, 0x004D5E3B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80], list[0x20], obj[3][0x20];
    for (int k = 0; k < 3; ++k) FUN_004d5d30_pool[k] = obj[k];
    lab::MockVT lvt, ovt;
    lvt.set(18, (void*)&FUN_004d5d30_M18);
    lvt.set(20, (void*)&FUN_004d5d30_M20);
    ovt.set(115, (void*)&FUN_004d5d30_M115);
    ovt.set(128, (void*)&lab::MockU32<128>::fn);
    ovt.set(129, (void*)&lab::MockU32<129>::fn);
    ovt.set(12, (void*)&lab::MockU32<12>::fn);
    ovt.set(11, (void*)&lab::MockU32<11>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    for (auto& o : obj) sc.add(o, sizeof o);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        for (auto& o : obj) lab::fill(c.rng, o, sizeof o);
        sys.fill(c.rng);
        lab::putp(list, 0, lvt.slot);
        for (auto& o : obj) lab::putp(o, 0, ovt.slot);
        lab::putp(self, 0x72, (i % 10) == 0 ? nullptr : static_cast<void*>(list));
        const uint32_t flag = (i & 1) ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32() | 1u;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::FUN_004d5d30(self, k, flag); });
    }
}
