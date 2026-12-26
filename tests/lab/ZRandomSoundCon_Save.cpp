// Differential test: ZRandomSoundCon_Save (0x004A3980). __thiscall, one stack argument (the stream), RET 4. Calls operator<< 0x0042BDC0 (ECX = stream, one stack argument, RET 4; site 0x004A39AA)
// once per record. The mock logs ECX and the value and sometimes changes this+0x76 (the record count) so the re-read of the count after the call is observable. EAX = (count re-read & ~0xFF) | 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZRandomSoundCon_Save.cpp"

namespace {
uint8_t* snc_rs_self = nullptr;
uint32_t __fastcall snc_rs_M(void* ecx, void*, uint32_t v) {
    lab::rec(0x0042BDC0, ecx, v);
    const uint32_t r = lab::ret32();
    if (snc_rs_self && (r & 3) == 0) {                         // the callee changes the count: 0..6
        const uint32_t n = (r >> 8) % 7;
        std::memcpy(snc_rs_self + 0x76, &n, 4);
    } else if (snc_rs_self && (r & 3) == 1) {                  // or to a value with junk in bits 8..31 (<= 0 : leaves the loop)
        const uint32_t n = 0x80000000u | (r & 0xFFFFFF00u);
        std::memcpy(snc_rs_self + 0x76, &n, 4);
    }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004A3980, 67, ZRandomSoundCon_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A3980;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&snc_rs_M);
    cm.sites({0x004A39AA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t arr[0x68 * 8 + 0x40];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    sc.add(stream, sizeof stream);
    snc_rs_self = self;

    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0x7E, arr);
        const int32_t counts[] = {0, 1, 2, 3, 4, 7, -1, -5, (int32_t)0x80000000, 6, 1};   // never more than 7 records: the array block holds 8
        lab::put32(self, 0x76, (uint32_t)counts[c.rng.below(11)]);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, stream); },
                  [&] { return h2::impl::ZRandomSoundCon_Save(self, nullptr, stream); });
    }
    snc_rs_self = nullptr;
}
