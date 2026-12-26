// Differential test: FUN_005ec6f0 (0x005EC6F0, __thiscall, no stack argument, plain RET) against the original code. EAX (0 / 1) compared in full.
// this = a 0x6400-byte block: own MockVT at +0 (vf0 pops 1: AL 0 / non-zero with junk bits, writes a random dword through its pointer argument;
// vf29 lock pops 6: writes p1 / n1 / p2 / n2 through the four pointers (p1 / p2 = test buffers, n1 / n2 = 0..0x100, zero a quarter of the time);
// vf28 unlock pops 4), the embedded decoder at +0x409D with its own MockVT (vf2 pops 0: AL 0 / non-zero; vf3 pops 2: writes got = 0..n through its
// pointer, n most of the time), the owner at +0x08 with a MockVT (vf37 pops 1: a NAKED pass-through that returns its entry EAX (the source buffer
// stored in [P+0x20]) half of the time, else a second source buffer: fails when the EAX preload is missing), the stream object at +0x21 and the
// format record P at +0x49 (kind 0x11 / 0x1000 / 1 / other, high bit random). Direct callees (naked hub mocks, logging ECX, EDX and every argument
// they pop): 0x005FA730 (RET 0x18, an EDX input: logged; returns 0 a third of the time, else 1..a6), 0x005FABD0 (RET 0x10: writes got = 0..n, returns
// 2 / 3 / random). Pointers into the caller's frame are logged relative to the p1 slot the last lock call got (the original's frame layout).
// Every block is compared afterwards (the zero-fills / copies into p1 / p2 included).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ec6f0.cpp"

namespace {
struct utt1_Regs { uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax, ret, a[8]; };
alignas(16) uint8_t utt1_self[0x6400], utt1_owner[0x10], utt1_strm[0x60], utt1_P[0x40], utt1_buf[2][0x220], utt1_src[2][0x120];
uint32_t utt1_base = 0;   // address of the p1 slot passed to the last lock call
uint32_t utt1_rel(uint32_t p) { return p - utt1_base + 0x5E000000u; }

uint32_t __cdecl utt1_Hub(uint32_t id, utt1_Regs* r) {
    uint32_t eax = lab::ret32();
    const uint32_t pol = lab::ret32();
    switch (id) {
        case 0x7000: {                                   // this vf0 (&L18)
            lab::rec(id, (void*)(uintptr_t)r->ecx);
            lab::put32(reinterpret_cast<void*>(r->a[0]), 0, lab::ret32());
            eax = (eax & 0xFFFFFF00u) | (pol % 4 == 0 ? 0u : (pol >> 8 & 0xFFu) | 1u);
            break;
        }
        case 0x701D: {                                   // this vf29 lock
            utt1_base = r->a[2];
            lab::rec(id, (void*)(uintptr_t)r->ecx, r->a[0], r->a[1], r->a[3] - r->a[2], r->a[4] - r->a[2], r->a[5] - r->a[2]);
            lab::putp(reinterpret_cast<void*>(r->a[2]), 0, utt1_buf[0]);
            lab::put32(reinterpret_cast<void*>(r->a[3]), 0, pol % 4 == 0 ? 0u : lab::ret32() % 0x101);
            lab::putp(reinterpret_cast<void*>(r->a[4]), 0, utt1_buf[1]);
            lab::put32(reinterpret_cast<void*>(r->a[5]), 0, (pol >> 4) % 4 == 0 ? 0u : lab::ret32() % 0x101);
            break;
        }
        case 0x701C:                                     // this vf28 unlock
            lab::rec(id, (void*)(uintptr_t)r->ecx, r->a[0], r->a[1], r->a[2], r->a[3]);
            break;
        case 0x7125:                                     // owner vf37 (+0x94)
            lab::rec(id, (void*)(uintptr_t)r->ecx, r->a[0], r->edx);
            eax = pol % 2 == 0 ? r->eax : (uint32_t)(uintptr_t)utt1_src[1];
            break;
        case 0x7202:                                     // decoder vf2
            lab::rec(id, (void*)(uintptr_t)r->ecx);
            eax = (eax & 0xFFFFFF00u) | (pol % 5 == 0 ? 0u : (pol >> 8 & 0xFFu) | 1u);
            break;
        case 0x7203: {                                   // decoder vf3 (n, &got)
            lab::rec(id, (void*)(uintptr_t)r->ecx, r->a[0], utt1_rel(r->a[1]), lab::get32(reinterpret_cast<void*>(r->a[1]), 0));
            const uint32_t n = r->a[0];
            const uint32_t got = pol % 3 == 0 ? n : pol % 3 == 1 ? (n ? lab::ret32() % (n + 1) : 0u) : (pol % 9 == 2 ? 0u : n);
            lab::put32(reinterpret_cast<void*>(r->a[1]), 0, got);
            break;
        }
        case 0x005FA730: {
            lab::rec(id, (void*)(uintptr_t)r->ecx, r->edx, r->a[0], r->a[1], r->a[2], r->a[3], r->a[4], r->a[5]);
            const uint32_t h = r->a[5];
            eax = pol % 3 == 0 ? 0u : (h < 0x1000u ? 1u + lab::ret32() % (h + 1) : lab::ret32());
            if (eax > h && h < 0x1000u) eax = h;
            break;
        }
        case 0x005FABD0: {
            lab::rec(id, (void*)(uintptr_t)r->ecx, r->a[0], r->a[1], utt1_rel(r->a[2]), lab::get32(reinterpret_cast<void*>(r->a[2]), 0), r->a[3]);
            const uint32_t n = r->a[1];
            const uint32_t got = pol % 3 == 0 ? n : (n ? lab::ret32() % (n + 1) : 0u);
            lab::put32(reinterpret_cast<void*>(r->a[2]), 0, got);
            eax = (pol >> 4) % 3 == 0 ? 2u : (pol >> 4) % 3 == 1 ? 3u : lab::ret32();
            break;
        }
        default: lab::rec(0xBAD0BAD0u, nullptr, id); break;
    }
    r->ecx = lab::ret32();
    r->edx = lab::ret32();
    return eax;
}
#define UTT1_M(NAME, ID, POP) __declspec(naked) void NAME() { __asm pushad __asm push esp __asm push ID __asm call utt1_Hub __asm add esp, 8 \
    __asm mov dword ptr [esp + 28], eax __asm popad __asm ret POP }
UTT1_M(utt1_V0, 0x7000, 4)
UTT1_M(utt1_V29, 0x701D, 24)
UTT1_M(utt1_V28, 0x701C, 16)
UTT1_M(utt1_O37, 0x7125, 4)
UTT1_M(utt1_D2, 0x7202, 0)
UTT1_M(utt1_D3, 0x7203, 8)
UTT1_M(utt1_FA730, 0x005FA730, 24)
UTT1_M(utt1_FABD0, 0x005FABD0, 16)

uint32_t utt1_small(lab::Rng& r) {
    const uint32_t k = r.below(6);
    return k == 0 ? 0u : k == 1 ? 1u : k == 2 ? 2u : 1u + r.below(0x100);
}
} // namespace

LAB_TEST(0x005EC6F0, 1141, FUN_005ec6f0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*);
    const Fn original = (Fn)0x005EC6F0;
    lab::CallMocks cm;
    cm.mock(0x005FA730, (void*)&utt1_FA730);
    cm.mock(0x005FABD0, (void*)&utt1_FABD0);
    cm.sites({0x005EC82E, 0x005EC883, 0x005EC8EE, 0x005ECAA8, 0x005ECAF7});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT vtS, vtD, vtO;
    vtS.set(0, (void*)&utt1_V0);
    vtS.set(29, (void*)&utt1_V29);
    vtS.set(28, (void*)&utt1_V28);
    vtD.set(2, (void*)&utt1_D2);
    vtD.set(3, (void*)&utt1_D3);
    vtO.set(37, (void*)&utt1_O37);
    lab::Scene sc;
    sc.add(utt1_self, sizeof utt1_self);
    sc.add(utt1_owner, sizeof utt1_owner);
    sc.add(utt1_strm, sizeof utt1_strm);
    sc.add(utt1_P, sizeof utt1_P);
    sc.add(utt1_buf, sizeof utt1_buf);
    sc.add(utt1_src, sizeof utt1_src);
    static const uint32_t kinds[5] = {0x11u, 0x1000u, 1u, 2u, 0x12u};

    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, utt1_self, sizeof utt1_self);
        lab::fill(c.rng, utt1_owner, sizeof utt1_owner);
        lab::fill(c.rng, utt1_strm, sizeof utt1_strm);
        lab::fill(c.rng, utt1_P, sizeof utt1_P);
        lab::fill(c.rng, utt1_buf, sizeof utt1_buf);
        lab::fill(c.rng, utt1_src, sizeof utt1_src);
        lab::putp(utt1_self, 0, vtS.slot);
        lab::putp(utt1_self, 0x409D, vtD.slot);
        lab::putp(utt1_self, 0x08, utt1_owner);
        lab::putp(utt1_owner, 0, vtO.slot);
        lab::putp(utt1_self, 0x21, utt1_strm);
        lab::putp(utt1_self, 0x49, utt1_P);
        const uint32_t tk = c.rng.below(5);
        lab::put32(utt1_self, 0x61, tk < 2 ? 1u : tk < 4 ? 3u : (tk == 4 && c.rng.coin() ? 2u : c.rng.u32()));
        utt1_self[0x68] = c.rng.coin() ? 0 : (uint8_t)(c.rng.u32() | 1u);
        lab::put32(utt1_self, 0x10, utt1_small(c.rng));
        lab::put32(utt1_P, 0x14, utt1_small(c.rng));
        lab::putp(utt1_P, 0x20, utt1_src[0]);
        lab::put32(utt1_P, 0x08, kinds[c.rng.below(5)] | (c.rng.coin() ? 0x80000000u : 0u));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(utt1_self, nullptr); }, [&] { return h2::impl::FUN_005ec6f0(utt1_self, nullptr); });
    }
}
