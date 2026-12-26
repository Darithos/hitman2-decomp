// Differential test: ZSIGTE_HideAll (0x004A2730, plain RET) against the original code. Global fixture: g_pSysInterface (0x006A8C64, lab::SysIf; the engine object at +0x98 is the receiver
// of 0x00424300). Object graph: this->0x78 = a group block whose +0x50 is the head of a chain of 0..4 node blocks linked through +0x60. 0x00424300 (GeomPtrToRef thunk, __thiscall RET 4,
// logs ECX = engine and the node) is mocked with a script that returns the dword at this+0xE5 about a quarter of the time (the `jz` skip), else a random value; 0x005BC210 (Hide,
// __thiscall RET 4, logs ECX = node and the argument 1) returns random full EAX. EAX at the ret is compared in full: the group pointer for the empty chain, the last pass's result otherwise.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSIGTE_HideAll.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall M424300(void* ecx, void*, uint32_t node) {
    lab::rec(0x00424300, ecx, node);
    const uint32_t r = lab::ret32();
    return (r & 3u) == 0 ? lab::get32(g_self, 0xE5) : r;
}
} // namespace

LAB_TEST(0x004A2730, 61, ZSIGTE_HideAll) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004A2730;
    lab::CallMocks cm;
    cm.mock(0x00424300, (void*)&M424300);
    cm.mock(0x005BC210, (void*)&lab::MockU32<0x005BC210, uint32_t>::fn);
    cm.sites({0x004A274D, 0x004A275E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t group[0x80];
    alignas(16) uint8_t node[4][0x80];
    g_self = self;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(group, sizeof group);
    for (auto& n : node) sc.add(n, sizeof n);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, group, sizeof group);
        for (auto& n : node) lab::fill(c.rng, n, sizeof n);
        sys.fill(c.rng);
        const int len = i % 5;                                          // 0..4 nodes
        lab::putp(self, 0x78, group);
        lab::putp(group, 0x50, len ? node[0] : nullptr);
        for (int k = 0; k < 4; ++k) lab::putp(node[k], 0x60, (k + 1 < len) ? node[k + 1] : nullptr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSIGTE_HideAll(self, nullptr); });
    }
}
