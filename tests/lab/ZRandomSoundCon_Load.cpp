// Differential test: ZRandomSoundCon_Load (0x004A3920). __thiscall, one stack argument (the stream), RET 4. Calls virtual slot 9 of its own vtable (no argument, result in EAX; vtable 0x0064DD08,
// target 0x00422720 `lea eax,[ecx+0x34] ; ret`), 0x004A36D0 (ECX = this, one stack argument, RET 4; site 0x004A3935) and operator>> 0x0042BDE0 (ECX = stream, one stack argument, RET 4; site 0x004A395A)
// once per record. The operator>> mock sometimes changes this+0x76 so the re-read of the count is observable. EAX = (count re-read & ~0xFF) | 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZRandomSoundCon_Load.cpp"

namespace {
uint8_t* snc_rl_self = nullptr;
uint32_t __fastcall snc_rl_M(void* ecx, void*, uint32_t p) {
    lab::rec(0x0042BDE0, ecx, p);
    const uint32_t r = lab::ret32();
    if (snc_rl_self && (r & 3) == 0) {
        const uint32_t n = (r >> 8) % 7;
        std::memcpy(snc_rl_self + 0x76, &n, 4);
    } else if (snc_rl_self && (r & 3) == 1) {
        const uint32_t n = 0x80000000u | (r & 0xFFFFFF00u);
        std::memcpy(snc_rl_self + 0x76, &n, 4);
    }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004A3920, 83, ZRandomSoundCon_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A3920;
    lab::CallMocks cm;
    cm.mock(0x004A36D0, (void*)&lab::MockU32<0x004A36D0, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&snc_rl_M);
    cm.sites({0x004A3935, 0x004A395A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t arr[0x68 * 8 + 0x40];
    alignas(16) uint8_t stream[0x40];
    lab::MockVT vt;
    vt.set(9, (void*)&lab::MockU32<9>::fn);                  // vtable 0x0064DD08 slot 9 (+0x24): no stack argument
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    sc.add(stream, sizeof stream);
    snc_rl_self = self;

    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x7E, arr);
        const int32_t counts[] = {0, 1, 2, 3, 4, 7, -1, -5, (int32_t)0x80000000, 6, 1};   // never more than 7 records: the array block holds 8
        lab::put32(self, 0x76, (uint32_t)counts[c.rng.below(11)]);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, stream); },
                  [&] { return h2::impl::ZRandomSoundCon_Load(self, nullptr, stream); });
    }
    snc_rl_self = nullptr;
}
