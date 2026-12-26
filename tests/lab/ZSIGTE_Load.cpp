// Differential test: ZSIGTE_Load (0x004A2FD0, __thiscall, one stack argument = the ZSaveGame stream, RET 4) against the original code. The stream readers are __thiscall on the stream with one stack argument
// (the destination ADDRESS), RET 4: 0x0042BDE0 (dword), 0x0042BE20 (byte), 0x0042BEA0 (12-byte vector). Each mock logs the destination and WRITES scripted bytes through it (4 / 1 / 12), so a wrong address or
// size shows in the post-state; random full EAX. this->vf33() (+0x84, no argument) returns a scripted full EAX: its upper 24 bits reach EAX (`mov al,1`). The post-state includes the cleared bit 6 of this+8.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSIGTE_Load.cpp"

namespace {
template <int N> uint32_t __fastcall zl_Rd(void* self, void*, uint32_t dst) {
    lab::rec(N, self, dst);
    uint8_t* d = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(dst));
    const int n = (N == 0x0042BE20) ? 1 : (N == 0x0042BEA0) ? 12 : 4;
    for (int k = 0; k < n; ++k) d[k] = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004A2FD0, 252, ZSIGTE_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A2FD0;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&zl_Rd<0x0042BDE0>);
    cm.mock(0x0042BE20, (void*)&zl_Rd<0x0042BE20>);
    cm.mock(0x0042BEA0, (void*)&zl_Rd<0x0042BEA0>);
    cm.sites({0x004A2FE7, 0x004A2FF5, 0x004A3003, 0x004A3011, 0x004A301F, 0x004A302D, 0x004A303B, 0x004A3049, 0x004A3057, 0x004A3065, 0x004A3073, 0x004A3081, 0x004A308F, 0x004A309D, 0x004A30AB, 0x004A30B6});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf;
    vtSelf.set(33, (void*)&lab::MockU32<33>::fn);
    alignas(16) uint8_t self[0x120];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vtSelf.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZSIGTE_Load(self, nullptr, stream); });
    }
}