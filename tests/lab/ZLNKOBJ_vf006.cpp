// Differential test: ZLNKOBJ_vf006 (0x0047C280), a load-game deserialiser. Mock objects: the stream (vtable: slot 6 read(ptr,len), slot 11 read-dword), this (vtable: slot 128, slot 144 -> the EAX
// of the function), the list object this[0x18] (slot 1 -> returns one of two node blocks, slot 13 -> scripted value) and the object this[0x54] (slot 1). Direct callees mocked: 0x43BC30 (AL == 0 about
// 1/8 of the time: the early return path hands back its full EAX), 0x6134E0, 0x47B760, 0x42BEE0, 0x42BEA0, 0x4DFA10 (cdecl; always non-null, since a null allocation would crash the original in
// the following loop), 0x5AEDD0 (returns the list object) and 0x42BDE0 (the out-parameter reads: call #0 of a run writes the scripted count g_cnt, later calls a value 0..3; logs the value).
// The allocation-failure path (0x47C32E `xor eax,eax`, this[0x18] := 0) is driven by a null 0x4DFA10 result; the original then RE-READS this[0x18] after the next 0x42BDE0 call, so in
// those cases that mock stores the list object into this[0x18] (a stand-in side effect: it also proves the re-read). The stream's slot 6 (ZLoadGame::Get(p, n)) and the direct readers
// 0x42BEE0 / 0x42BEA0 write n / 0x24 / 0xC scripted bytes through their pointer. this's slot 144 is a NAKED mock that returns its entry EAX (the vtable pointer the original loads)
// half of the time, so a missing EAX preload is caught.
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf006.cpp"

namespace {
uint32_t g_cnt = 0, g_n42 = 0;
bool g_fixList = false;
uint8_t* g_self = nullptr;
alignas(16) uint8_t g_scratch[0x40];
alignas(16) uint8_t g_lst[0x40];

uint32_t __fastcall Mock43BC30(void* self, void*, uint32_t s) {
    lab::rec(0x0043BC30, self, s);
    const uint32_t r = lab::ret32();
    return (r & 0x700u) == 0 ? (r & 0xFFFFFF00u) : (r | 1u);
}
uint32_t __fastcall Mock42BDE0(void* self, void*, uint32_t* p) {
    const uint32_t r = lab::ret32();
    const uint32_t v = (g_n42++ == 0) ? g_cnt : ((r >> 8) & 3u);
    lab::rec(0x0042BDE0, self, v);
    *p = v;
    if (g_fixList && g_n42 > 1 && lab::get32(g_self, 0x18) == 0) lab::putp(g_self, 0x18, g_lst);
    return lab::ret32();
}
uint32_t __cdecl MockAlloc(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    if (g_fixList && (r & 1)) return 0u;                       // allocation failure
    return (uint32_t)(uintptr_t)g_scratch;
}
template <uint32_t ADDR, uint32_t N>
uint32_t __fastcall MockRead(void* self, void*, uint8_t* p) {   // ZLoadGame::operator>>(T (&)[k]): reads N bytes into p, returns the stream
    lab::rec(ADDR, self, p);
    for (uint32_t i = 0; i < N; ++i) p[i] = (uint8_t)lab::ret32();
    return (uint32_t)(uintptr_t)self;
}
uint32_t __cdecl H144(void* self, uint32_t eaxIn) {
    lab::rec(144, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M144() {                                // __thiscall, no stack arguments
    __asm {
        push eax
        push ecx
        call H144
        add  esp, 8
        ret
    }
}
uint32_t __fastcall Mock5AEDD0(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005AEDD0, self, a, b);
    (void)lab::ret32();
    return (uint32_t)(uintptr_t)g_lst;
}
} // namespace

LAB_TEST(0x0047C280, 438, ZLNKOBJ_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0047C280;
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&Mock43BC30);
    cm.mock(0x006134E0, (void*)&lab::MockU32<0x006134E0, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&Mock42BDE0);
    cm.mock(0x004DFA10, (void*)&MockAlloc);
    cm.mock(0x005AEDD0, (void*)&Mock5AEDD0);
    cm.mock(0x0047B760, (void*)&lab::MockU32<0x0047B760, uint32_t>::fn);
    cm.mock(0x0042BEE0, (void*)&MockRead<0x0042BEE0, 0x24>);
    cm.mock(0x0042BEA0, (void*)&MockRead<0x0042BEA0, 0x0C>);
    cm.sites({0x0047C2A1, 0x0047C2E4, 0x0047C2F3, 0x0047C309, 0x0047C327, 0x0047C34C, 0x0047C364, 0x0047C3A5, 0x0047C3DC, 0x0047C3E7, 0x0047C3F5, 0x0047C403});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);

    alignas(16) uint8_t self[0x100], strm[0x40], p54[0x40], ent[3 * 0x18 + 0x10], node[2][0x90];
    lab::MockVT vSelf, vStrm, vLst, v54;
    vSelf.set(128, (void*)&lab::MockU32<128>::fn);
    vSelf.set(144, (void*)&M144);
    vStrm.set(6, (void*)&lab::MockBytesIn<6>::fn);
    vStrm.set(11, (void*)&lab::MockU32<11>::fn);
    vLst.set(1, (void*)&lab::MockPtr<1, uint32_t>::fn);
    vLst.set(13, (void*)&lab::MockU32<13, uint32_t>::fn);
    v54.set(1, (void*)&lab::MockU32<1, uint32_t>::fn);
    lab::g_retPtrs = {node[0], node[1]};

    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    sc.add(p54, sizeof p54);
    sc.add(ent, sizeof ent);
    sc.add(node[0], sizeof node[0]);
    sc.add(node[1], sizeof node[1]);
    sc.add(g_lst, sizeof g_lst);
    sc.add(g_scratch, sizeof g_scratch);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        lab::fill(c.rng, p54, sizeof p54);
        lab::fill(c.rng, ent, sizeof ent);
        lab::fill(c.rng, node[0], sizeof node[0]);
        lab::fill(c.rng, node[1], sizeof node[1]);
        lab::fill(c.rng, g_lst, sizeof g_lst);
        lab::fill(c.rng, g_scratch, sizeof g_scratch);
        lab::putp(self, 0, vSelf.slot);
        lab::putp(strm, 0, vStrm.slot);
        lab::putp(g_lst, 0, vLst.slot);
        lab::putp(p54, 0, v54.slot);
        const uint32_t sel = c.rng.u32();
        const bool noList = (sel & 3) == 0;
        lab::putp(self, 0x18, noList ? nullptr : (void*)g_lst);
        lab::putp(self, 0x1C, ent);
        lab::put32(self, 0x20, (sel >> 4) & 3);                          // 0..3 entries
        lab::putp(self, 0x54, (sel & 0x40) ? (void*)p54 : nullptr);
        g_cnt = (sel >> 8) & 3;
        if (noList && g_cnt == 0) g_cnt = 1;                             // a null list with an empty first loop could be dereferenced in the second loop
        g_fixList = noList && ((sel >> 12) & 1);                         // allocation may fail; the next 0x42BDE0 then installs the list
        g_self = self;
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { g_n42 = 0; return original(self, (uint32_t)(uintptr_t)strm); },
                  [&] { g_n42 = 0; return h2::impl::ZLNKOBJ_vf006(self, nullptr, (uint32_t)(uintptr_t)strm); });
    }
}
