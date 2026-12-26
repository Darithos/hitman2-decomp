// Differential test: ConstrainedParticleSystem_LoadPositions (0x004DF200) against the original code. Lab v2: the stream operator 0x0042BEA0 (ZLoadGame::operator>>(float*), __thiscall,
// 1 stack arg, RET 4) is mocked; it logs the stream and the POINTER and writes 12 scripted bytes through it (so the post-state shows exactly which record fields were targeted),
// and returns a scripted full EAX.
// The original ends `mov al,1`: only AL is written and bits 8..31 are the last count load (mov eax,[ebp+0x28]) -> the full EAX is compared; counts are zero / negative (incl. INT_MIN,
// values below -256) / 1..6 and, in 1 case of 100, 256..300 (a positive count with nonzero bits 8..31; the loop really runs 256+ times).
// The mock sometimes changes this->0x28 (the loop bound is re-read after the four calls), the array pointer this->0x0F (read once, before the first call) or a record dword.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ConstrainedParticleSystem_LoadPositions.cpp"

namespace {
constexpr int CAP = 300;
alignas(16) uint8_t g_self[0x40];
alignas(16) uint8_t g_A[CAP * 0x34], g_A2[CAP * 0x34];
alignas(16) uint8_t g_strm[0x20];
bool g_scribble = false;

int32_t pickCount(lab::Rng& r, bool big) {
    if (big) return 256 + (int32_t)r.below(45);
    switch (r.below(10)) {
        case 0: return 0;
        case 1: return -1;
        case 2: return (int32_t)0x80000000u;
        case 3: return -(int32_t)(256 + r.below(100000));
        case 4: return -(int32_t)r.below(256);
        default: return 1 + (int32_t)r.below(6);
    }
}
void scribble() {
    if (!g_scribble) return;
    const uint32_t r = lab::ret32();
    switch (r & 15) {
        case 0: case 1: lab::put32(g_self, 0x28, (uint32_t)((int32_t)((r >> 4) % 9) - 2)); break;       // count -> -2..6
        case 2: lab::putp(g_self, 0x0F, g_A2); break;                                                    // array pointer
        case 3: case 4: lab::put32(g_A, 4 * ((r >> 4) % (6 * 0x34 / 4)), lab::ret32()); break;           // a record dword (first six records)
        default: break;
    }
}
uint32_t __fastcall MockLoadF(void* self, void*, uint32_t p) {
    lab::rec(0x0042BEA0, self, p);
    uint8_t* const dst = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(p));
    for (int k = 0; k < 12; k += 4) lab::put32(dst, k, lab::ret32());                 // 12 bytes read from the stream
    scribble();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004DF200, 83, ConstrainedParticleSystem_LoadPositions) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                      // RET 4; EAX = (count & 0xFFFFFF00) | 1
    const Fn original = (Fn)0x004DF200;
    lab::CallMocks cm;
    cm.mock(0x0042BEA0, (void*)&MockLoadF);
    cm.sites({0x004DF21C, 0x004DF224, 0x004DF22F, 0x004DF23A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_A, sizeof g_A);
    sc.add(g_A2, sizeof g_A2);
    sc.add(g_strm, sizeof g_strm);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_A, 0x34 * 12);                                 // only the first records are ever scribbled; the rest is written by the mock on both sides alike
        lab::fill(c.rng, g_A2, 0x34 * 12);
        lab::fill(c.rng, g_strm, sizeof g_strm);
        const bool big = (i % 100) == 37;
        g_scribble = !big && (i & 1);
        lab::put32(g_self, 0x28, (uint32_t)pickCount(c.rng, big));
        lab::putp(g_self, 0x0F, g_A);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, g_strm); },
                  [&] { return h2::impl::ConstrainedParticleSystem_LoadPositions(g_self, nullptr, g_strm); });
    }
}
