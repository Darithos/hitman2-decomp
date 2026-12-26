// Differential test: ZMatPosAnim_Load (0x004B5CB0, __thiscall, one stack argument = the ZSaveGame stream, RET 4) against the original code. The stream readers are __thiscall on the stream with one stack argument (the
// destination ADDRESS), RET 4, random full EAX: 0x0042BEA0 (12 bytes), 0x0042BEE0 (36 bytes), 0x0042BE20 (byte), 0x0042BDA0 (word), 0x0042BDE0 (dword); each mock logs the destination as an offset into this and WRITES
// scripted bytes of the reader's width through it. this[0x6E] has slot 20 (+0x50, ONE argument 0x4B455953: scripted full EAX, logged); 0x005CABF0 (site 0x004B5D6F, ECX = this+0x72, one argument, RET 4),
// 0x005CAA20 (site 0x004B5D77, ECX = this+0x72, one argument = the stream, RET 4) and 0x004B5D90 (site 0x004B5D7E, thiscall, no stack argument, plain RET: random full EAX) log. EAX = (0x004B5D90 result & 0xFFFFFF00) | 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZMatPosAnim_Load.cpp"

namespace {
uint8_t* g_mlSelf = nullptr;
uint32_t ml_off(const void* p) { const uint8_t* q = static_cast<const uint8_t*>(p); return (q >= g_mlSelf && q < g_mlSelf + 0x120) ? (uint32_t)(q - g_mlSelf) : 0xFFFFFFFFu; }
template <int N, int W> uint32_t __fastcall ml_Rd(void* stream, void*, uint8_t* dst) {
    lab::rec(N, stream, ml_off(dst));
    for (int k = 0; k < W; ++k) dst[k] = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall ml_MABF0(void* ecx, void*, uint32_t a) { lab::rec(0x005CABF0, nullptr, ml_off(ecx), a); return lab::ret32(); }
uint32_t __fastcall ml_MAA20(void* ecx, void*, void* stream) { lab::rec(0x005CAA20, stream, ml_off(ecx)); return lab::ret32(); }
uint32_t __fastcall ml_M5D90(void* ecx, void*) { lab::rec(0x004B5D90, nullptr, ml_off(ecx)); return lab::ret32(); }
} // namespace

LAB_TEST(0x004B5CB0, 219, ZMatPosAnim_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B5CB0;
    lab::CallMocks cm;
    cm.mock(0x0042BEA0, (void*)&ml_Rd<0x0042BEA0, 12>);
    cm.mock(0x0042BEE0, (void*)&ml_Rd<0x0042BEE0, 36>);
    cm.mock(0x0042BE20, (void*)&ml_Rd<0x0042BE20, 1>);
    cm.mock(0x0042BDA0, (void*)&ml_Rd<0x0042BDA0, 2>);
    cm.mock(0x0042BDE0, (void*)&ml_Rd<0x0042BDE0, 4>);
    cm.mock(0x005CABF0, (void*)&ml_MABF0);
    cm.mock(0x005CAA20, (void*)&ml_MAA20);
    cm.mock(0x004B5D90, (void*)&ml_M5D90);
    cm.sites({0x004B5CCB, 0x004B5CD9, 0x004B5CE7, 0x004B5CF5, 0x004B5D03, 0x004B5D11, 0x004B5D1F, 0x004B5D2D, 0x004B5D3B, 0x004B5D49, 0x004B5D57, 0x004B5D6F, 0x004B5D77, 0x004B5D7E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtCtl;
    vtCtl.set(20, (void*)&lab::MockU32<20, uint32_t>::fn);
    alignas(16) uint8_t self[0x120], ctl[0x20];
    alignas(16) uint8_t stream[0x40];
    g_mlSelf = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ctl, sizeof ctl);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ctl, sizeof ctl);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(ctl, 0, vtCtl.slot);
        lab::putp(self, 0x6E, ctl);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZMatPosAnim_Load(self, nullptr, stream); });
    }
}