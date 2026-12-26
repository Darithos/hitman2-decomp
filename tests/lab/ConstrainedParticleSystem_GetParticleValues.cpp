// Differential test: ConstrainedParticleSystem_GetParticleValues (0x004DF550) against the original code. Lab v2: the per-particle getter 0x004DF010 (__thiscall, 1 stack arg, RET 4)
// is mocked: it logs this (= particle address) + the out pointer and writes three scripted dwords into the out buffer. In 1 of 8 cases it also rewrites the array pointer
// at this+0x0F (to a second particle array): the original re-reads that pointer after the call and again before the last load, ours must do the same.
// EAX of the original is the 4th argument pointer (`val`), compared in full; the function is `void` in the decompile but callers see EAX.
// The output pointers are also aliased with the particle record and with the array pointer field itself, to check the order "read, write, read, write, ..., re-read array pointer":
//   mode 1: vec = record+0x28 (the second store lands on the source of the third load of the triple)      mode 2: vec = record+0x20
//   mode 3: vec = record+0x2C (the stores overwrite the dword the `val` load reads)                          mode 4: pos == vec == val
//   mode 5: vec = this+7: the 3rd vec store overwrites the array pointer at this+0x0F with the particle's +0x2C dword (set to a valid pointer into the second array),
//           so the last re-read of this+0x0F, used for `val`, must see the NEW pointer    mode 6: val = this+0x0F (last store hits the pointer field)
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ConstrainedParticleSystem_GetParticleValues.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_arrB = nullptr;                                            // center of the second particle array
bool g_scribblePtr = false;
uint32_t __fastcall Mock4DF010(void* self, void*, void* out) {
    lab::rec(0x004DF010, self, out);
    lab::put32(out, 0, lab::ret32());
    lab::put32(out, 4, lab::ret32());
    lab::put32(out, 8, lab::ret32());
    if (g_scribblePtr) lab::putp(g_self, 0x0F, g_arrB);               // the array pointer changes while the callee runs
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004DF550, 73, ConstrainedParticleSystem_GetParticleValues) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, void*, void*, void*);   // RET 16; EAX = val
    const Fn original = (Fn)0x004DF550;
    lab::CallMocks cm;
    cm.mock(0x004DF010, (void*)&Mock4DF010);
    cm.sites({0x004DF565});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    alignas(16) uint8_t self[0x40], partsA[0x34 * 12], partsB[0x34 * 12], outs[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(partsA, sizeof partsA);
    sc.add(partsB, sizeof partsB);
    sc.add(outs, sizeof outs);
    g_self = self;
    g_arrB = partsB + 0x34 * 6;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, partsA, sizeof partsA);
        lab::fill(c.rng, partsB, sizeof partsB);
        lab::fill(c.rng, outs, sizeof outs);
        lab::putp(self, 0x0F, partsA + 0x34 * 6);
        const int32_t index = (int32_t)c.rng.below(12) - 6;
        uint8_t* rec = partsA + 0x34 * 6 + 0x34 * index;
        uint8_t* pos = outs;                                          // disjoint defaults: pos / vec / val in separate parts of `outs`
        uint8_t* vec = outs + 0x10;
        uint8_t* val = outs + 0x24;
        g_scribblePtr = false;
        switch (i & 7) {
            case 1: vec = rec + 0x28; break;
            case 2: vec = rec + 0x20; break;
            case 3: vec = rec + 0x2C; break;
            case 4: vec = pos; val = pos; break;
            case 5:
                vec = self + 7;
                lab::putp(rec, 0x2C, partsB + 0x34 * 6);              // v2 = the value the third store writes into this+0x0F: a valid pointer
                break;
            case 6: val = self + 0x0F; break;
            case 7: g_scribblePtr = true; break;
            default: break;
        }
        if ((i & 7) == 0 && (i & 8)) { vec = rec + 0x24; val = rec + 0x30; }      // vec / val exactly on their own source dwords
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, index, pos, vec, val); },
                  [&] { return h2::impl::ConstrainedParticleSystem_GetParticleValues(self, nullptr, index, pos, vec, val); });
    }
}
