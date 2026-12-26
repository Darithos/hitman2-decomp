// Differential test: ZWINDOWS_vf182 (0x004BDE00) against the original code (child != this->0x64 returns the argument: `mov eax,[esp+4]` is the first instruction).
//  * the current child (this->0x64) is one of two mock objects sharing a vtable: slot 115 (logs the argument; AL scripted 0/1 with random upper bits; sometimes re-points this->0x64 at the OTHER child:
//    the original re-reads this->0x64 before calling vf190 on it) and slot 190 (logs; returns one of two mock objects or null: the argument of this.vf180);
//  * this->vf180 (1 stack arg) and this->vf176 (four stack dwords) are mocked on `this` (full scripted EAX); the 0x004BE970 message constructor writes only [this] = its argument and sometimes
//    swaps this's vtable pointer for another table (slot 176 under another tag: the original reads the vtable twice, before call 1 and before call 2) or changes this->0x64;
//  * 0x00424310 (GeomPtrToRef) is mocked (logs ECX = helper = g_pSysInterface->0x98 and the argument = the re-read this->0x64); global fixture lab::SysIf;
//  * `flag` is read as a byte: random upper 24 bits.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOWS_vf182.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_childB = nullptr;
void* g_altSlots = nullptr;

uint32_t __fastcall C115(void* self, void*, uint32_t a) {
    lab::rec(115, self, a);
    const uint32_t r = lab::ret32();
    if ((r & 3u) == 0u) lab::putp(g_self, 0x64, g_childB);
    return (lab::ret32() & 0xFFFFFF00u) | ((r >> 8) & 1u) * (1u + (r >> 9) % 255u);
}
uint32_t __fastcall M424310(void* ecxv, void*, uint32_t a) {
    lab::rec(0x00424310, ecxv, a);
    return lab::ret32();
}
uint32_t __fastcall M4BE970(void* msg, void*, uint32_t a) {
    lab::rec(0x004BE970, nullptr, a);
    lab::put32(msg, 0, a);
    const uint32_t r = lab::ret32();
    if ((r & 7u) == 0u) lab::putp(g_self, 0, g_altSlots);
    if ((r & 0x18u) == 0u) lab::put32(g_self, 0x64, lab::ret32());
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(msg));
}
} // namespace

LAB_TEST(0x004BDE00, 182, ZWINDOWS_vf182) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004BDE00;
    lab::MockVT selfVt, altVt, childVt;
    selfVt.set(176, (void*)&lab::MockU32<176, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    selfVt.set(180, (void*)&lab::MockU32<180, uint32_t>::fn);
    altVt.set(176, (void*)&lab::MockU32<9176, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    altVt.set(180, (void*)&lab::MockU32<9180, uint32_t>::fn);
    childVt.set(115, (void*)&C115);
    childVt.set(190, (void*)&lab::MockPtr<190, uint32_t>::fn);
    g_altSlots = altVt.slot;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&M424310);
    cm.mock(0x004BE970, (void*)&M4BE970);
    cm.sites({0x004BDE58, 0x004BDE62, 0x004BDE81, 0x004BDE96, 0x004BDE9F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t childA[0x40];
    alignas(16) uint8_t childB[0x40];
    alignas(16) uint8_t obj1[0x40];
    alignas(16) uint8_t obj2[0x40];
    g_self = self;
    g_childB = childB;
    lab::g_retPtrs = {obj1, obj2, nullptr};
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(childA, sizeof childA);
    sc.add(childB, sizeof childB);
    sc.add(obj1, sizeof obj1);
    sc.add(obj2, sizeof obj2);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, childA, sizeof childA);
        lab::fill(c.rng, childB, sizeof childB);
        lab::fill(c.rng, obj1, sizeof obj1);
        lab::fill(c.rng, obj2, sizeof obj2);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(childA, 0, childVt.slot);
        lab::putp(childB, 0, childVt.slot);
        lab::putp(self, 0x64, childA);
        uint32_t child = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(childA));
        switch (c.rng.below(8)) {
            case 0: child = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(childB)); break;      // not the current child: early exit
            case 1: child = c.rng.u32(); break;
            case 2: child ^= 1u; break;
            default: break;
        }
        uint32_t flag = c.rng.u32();
        switch (c.rng.below(4)) { case 0: flag &= 0xFFFFFF00u; break; case 1: flag = (flag & 0xFFFFFF00u) | 1u; break; default: break; }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, child, flag); }, [&] { return h2::impl::ZWINDOWS_vf182(self, nullptr, child, flag); });
    }
    lab::g_retPtrs.clear();
}
