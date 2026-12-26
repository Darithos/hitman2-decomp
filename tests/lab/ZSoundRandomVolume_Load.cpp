// Differential test: ZSoundRandomVolume_Load (0x004A4180, __thiscall, one stack argument = the ZSaveGame stream, RET 4) against the original code. The stream readers are __thiscall on the stream with one stack argument (the destination ADDRESS), RET 4, random full EAX: each mock logs the destination (as an offset into this, or a marker for the original's own argument slot) and WRITES scripted bytes of its width through it, so a wrong address or width shows in the post-state. The upper 24 bits of the LAST result reach EAX (mov al,1); the post-state includes the cleared bit 6 of this+8.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSoundRandomVolume_Load.cpp"

namespace {
uint8_t* g_ssSelf = nullptr;
uint32_t ss_off(const void* p) { const uint8_t* q = static_cast<const uint8_t*>(p); return (q >= g_ssSelf && q < g_ssSelf + 0x100) ? (uint32_t)(q - g_ssSelf) : 0xFFFFFFFFu; }
template <int N> uint32_t __fastcall ss_Rd(void* self, void*, uint8_t* dst) {
    lab::rec(N, self, ss_off(dst));
    const int n = (N == 0x0042BE20) ? 1 : (N == 0x0042BDA0) ? 2 : 4;
    for (int k = 0; k < n; ++k) dst[k] = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}} // namespace


LAB_TEST(0x004A4180, 216, ZSoundRandomVolume_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A4180;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&ss_Rd<0x0042BDE0>);
    cm.mock(0x0042BE20, (void*)&ss_Rd<0x0042BE20>);
    cm.sites({0x004A4198, 0x004A41AA, 0x004A41B8, 0x004A41C3, 0x004A41CE, 0x004A41DC, 0x004A41EA, 0x004A41F8, 0x004A4206, 0x004A4214, 0x004A4222, 0x004A4230, 0x004A423E, 0x004A424C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    g_ssSelf = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZSoundRandomVolume_Load(self, nullptr, stream); });
    }
}
