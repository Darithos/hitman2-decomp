// Differential test: ConstrainedParticleSystem::SetParticleValues, 4-argument overload (0x004DF6A0) against the original code. Lab v2: the only call (0x004DEFB0,
// __thiscall, 2 stack args: position pointer + byte flag) is mocked.
//   * the mock writes scripted bytes into the record (rec+0x0C..0x17, as the real callee does) and sometimes switches the particle array pointer at this+0x0F to a second
//     array: the original re-reads the pointer after the call, ours must too;
//   * the vector source overlaps the record being written (read/write interleaving), or one dword of the destination replaces the array pointer (the mass store then uses
//     the new pointer);
//   * the mass float is a raw bit pattern (signalling NaNs, denormals, infinities...): FLD/FSTP quiets signalling NaNs; the FPU status word after the call is compared too;
//   * EAX (= the destination pointer of the vector copy) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ConstrainedParticleSystem_SetParticleValues_004DF6A0.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_alt = nullptr;                                            // the second particle array
bool g_switch = true;                                                // the mock may switch the array pointer

uint32_t __fastcall SetPosMock(void* rec, void*, uint32_t pos, uint32_t flag) {
    lab::rec(0x004DEFB0, rec, pos, flag);
    for (int i = 0; i < 3; ++i) lab::put32(rec, 0x0C + 4 * i, lab::ret32());
    const uint32_t r = lab::ret32();
    if (g_switch && (r & 7) == 0) lab::putp(g_self, 0x0F, g_alt);
    return lab::ret32();
}
__declspec(noinline) void clearX87Flags() { __asm { fnclex } }
__declspec(noinline) uint32_t readStatusWord() {
    uint32_t r;
    __asm {
        fnstsw ax
        movzx eax, ax
        mov r, eax
    }
    return r;
}
}

LAB_TEST(0x004DF6A0, 71, ConstrainedParticleSystem_SetParticleValues_004DF6A0) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, const void*, const void*, uint32_t);
    const Fn original = (Fn)0x004DF6A0;
    lab::CallMocks cm;
    cm.mock(0x004DEFB0, (void*)&SetPosMock);
    cm.sites({0x004DF6B7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], arrA[8 * 0x34], arrB[8 * 0x34], va[0x20], vb[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arrA, sizeof arrA);
    sc.add(arrB, sizeof arrB);
    sc.add(va, sizeof va);
    sc.add(vb, sizeof vb);
    g_alt = arrB + 2 * 0x34;
    for (int it = 0; it < 8000; ++it) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arrA, sizeof arrA);
        lab::fill(c.rng, arrB, sizeof arrB);
        lab::fill(c.rng, va, sizeof va);
        lab::fill(c.rng, vb, sizeof vb);
        const int k = (int)c.rng.below(3);
        const int rno = 1 + (int)c.rng.below(5);
        const int32_t index = rno - k;
        uint8_t* const rec = arrA + rno * 0x34;
        lab::putp(self, 0x0F, arrA + k * 0x34);
        uint8_t* obj = self;
        const void* pos = va;
        const void* v2 = vb;
        g_switch = true;
        switch (c.rng.below(10)) {
            case 0: v2 = rec + 0x24; break;                          // source == destination
            case 1: v2 = rec + 0x28; break;                          // source shifted by one dword
            case 2: v2 = rec + 0x20; break;
            case 3: v2 = rec + 0x1E; break;                          // unaligned overlap
            case 4: v2 = rec + 0x0C; break;                          // the position vector (just written by the mock)
            case 5: pos = rec + 0x0C; break;
            case 6:
            case 7: {                                                // dword j of the destination is the array pointer field: the copy replaces it with v2[j]
                const uint32_t j = c.rng.below(3);
                obj = rec + 0x24 + 4 * j - 0x0F;
                lab::putp(obj, 0x0F, arrA + k * 0x34);
                lab::putp(vb, 4 * j, g_alt);
                g_switch = false;
                break;
            }
            default: break;
        }
        g_self = obj;
        const uint32_t massBits = (c.rng.below(3) == 0) ? c.rng.u32() : lab::specialF32(c.rng);
        uint32_t swo = 0, swm = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { clearX87Flags(); const uint32_t r = original(obj, index, pos, v2, massBits); swo = readStatusWord(); return r; },
                  [&] { clearX87Flags(); const uint32_t r = h2::impl::ConstrainedParticleSystem_SetParticleValues_004DF6A0(obj, nullptr, index, pos, v2, massBits); swm = readStatusWord(); return r; });
        c.eq32(swo, swm, "x87 status word after the call");
    }
}
