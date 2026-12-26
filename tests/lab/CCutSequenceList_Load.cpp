// Differential test: CCutSequenceList_Load (0x00493860, __thiscall, one argument lg, RET 4). this has a mock vtable (slot 9 returns a value that slot 34 logs as its argument);
// lg is a block with a mock vtable whose slot 4 (2 args) stores a pointer to one of two random source blocks into its first argument and logs the count. The operator>> mocks
// 0x0042BDE0 / 0x0042BE20 / 0x0042C010 (__thiscall, RET 4) log ECX and the target pointer (relative to this when it points into this, else a stack marker: the local n of the
// original and of ours live at different addresses) and write a scripted dword (0..63: it becomes the copy size n) / byte / dword there. 0x004DFA10 (operator new, __cdecl)
// logs n and returns one of two 0x40-byte destination blocks (compared). The queue 0x006AC664 is a block with slot 3 mocked; 0x0042C050 logs ECX and the queue pointer.
// EAX = the last call's result with AL = 1, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CCutSequenceList_Load.cpp"

namespace {
uint8_t* ccll_self = nullptr;
uint8_t* ccll_src[2] = {};
uint8_t* ccll_dst[2] = {};
uint32_t ccll_Rel(const void* p) {
    const uint8_t* q = static_cast<const uint8_t*>(p);
    return (q >= ccll_self && q < ccll_self + 0x180) ? (uint32_t)(q - ccll_self) : 0x57AC0000u;
}
uint32_t __fastcall ccll_RdDword(void* self, void*, void* p) {
    lab::rec(0x0042BDE0, self, ccll_Rel(p));
    lab::put32(p, 0, lab::ret32() & 0x3Fu);
    return lab::ret32();
}
uint32_t __fastcall ccll_RdBool(void* self, void*, void* p) {
    lab::rec(0x0042BE20, self, ccll_Rel(p));
    *static_cast<uint8_t*>(p) = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall ccll_RdRef(void* self, void*, void* p) {
    lab::rec(0x0042C010, self, ccll_Rel(p));
    lab::put32(p, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall ccll_V4(void* self, void*, uint8_t** pp, uint32_t n) {
    lab::rec(4, self, n);
    *pp = ccll_src[lab::ret32() & 1];
    return lab::ret32();
}
void* __cdecl ccll_New(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    return ccll_dst[lab::ret32() & 1];
}
} // namespace

LAB_TEST(0x00493860, 514, CCutSequenceList_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00493860;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&ccll_RdDword);
    cm.mock(0x0042BE20, (void*)&ccll_RdBool);
    cm.mock(0x0042C010, (void*)&ccll_RdRef);
    cm.mock(0x004DFA10, (void*)&ccll_New);
    cm.mock(0x0042C050, (void*)&lab::MockU32<0x0042C050, uint32_t>::fn);
    cm.sites({0x0049388D, 0x0049389B, 0x004938A9, 0x004938B7, 0x004938C5, 0x004938D3, 0x004938E1, 0x004938EF, 0x004938FD, 0x0049390B, 0x00493919,
              0x00493927, 0x00493935, 0x00493943, 0x00493951, 0x0049395F, 0x0049396D, 0x0049397B, 0x00493987, 0x004939A3, 0x004939E0, 0x00493A0F,
              0x00493A1D, 0x00493A2B, 0x00493A39, 0x00493A51});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtLg, vtQ;
    vtSelf.set(9, (void*)&lab::MockU32<9>::fn);
    vtSelf.set(34, (void*)&lab::MockU32<34, uint32_t>::fn);
    vtLg.set(4, (void*)&ccll_V4);
    vtQ.set(3, (void*)&lab::MockU32<3>::fn);
    alignas(16) uint8_t self[0x180];
    alignas(16) uint8_t lg[0x40];
    alignas(16) uint8_t q[0x40];
    alignas(16) uint8_t src0[0x40], src1[0x40], dst0[0x40], dst1[0x40];
    ccll_self = self;
    ccll_src[0] = src0; ccll_src[1] = src1;
    ccll_dst[0] = dst0; ccll_dst[1] = dst1;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(lg, sizeof lg);
    sc.add(src0, sizeof src0);
    sc.add(src1, sizeof src1);
    sc.add(dst0, sizeof dst0);
    sc.add(dst1, sizeof dst1);
    sc.globalPtr(0x006AC664, q, sizeof q);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, lg, sizeof lg);
        lab::fill(c.rng, q, sizeof q);
        lab::fill(c.rng, src0, sizeof src0);
        lab::fill(c.rng, src1, sizeof src1);
        lab::fill(c.rng, dst0, sizeof dst0);
        lab::fill(c.rng, dst1, sizeof dst1);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(lg, 0, vtLg.slot);
        lab::putp(q, 0, vtQ.slot);
        if (c.rng.coin()) lab::put32(self, 8, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, lg); }, [&] { return h2::impl::CCutSequenceList_Load(self, nullptr, lg); });
    }
}
