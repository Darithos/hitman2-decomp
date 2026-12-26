// Differential test: ZBoid_vf006 (0x004F5E30, __thiscall, one stack argument = the stream, RET 4) against the original code. Both are called through a naked caller (bv6_Call)
// that pushes the stream argument itself and records the address of that argument slot, so the readers can tell the caller's ARGUMENT SLOT (rule (bb)) from any other frame address.
// All 85 direct call sites are mocked (callmock.h):
//   0x0047C280 (base-class load, ECX = this, RET 4): scripted full EAX whose AL is 0 about a quarter of the time (the early return hands that full EAX back);
//   0x0042BDE0 (dword) / 0x0042BE20 (byte) / 0x0042BEA0 (12 bytes) / 0x0042BEE0 (36 bytes): __thiscall on the stream, RET 4; log the stream and the destination as an offset into
//   this, 0xFFFF0001 for the argument slot, 0xFFFF0002 for any other address (the frame dword); they write scripted bytes of their width through it (a frame destination only
//   3 times out of 4, so the slot's / the frame dword's earlier contents show up too) and return a random full EAX (the last one reaches EAX bits 8..31);
//   0x00424330 (GeomRefToPtr, ECX = engine, RET 4): logs the engine and the reference, random result (stored into this, compared in the post-state).
// Every reader may also overwrite a random dword of the field range and swap [sys+0x98] between two engine blocks (the global must be re-read before every lookup).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBoid_vf006.cpp"

namespace {
uint8_t* bv6_self = nullptr;
uint8_t* bv6_sys = nullptr;
uint8_t* bv6_eng[2] = {nullptr, nullptr};
bool bv6_poke = false;
uintptr_t bv6_fn = 0;
uintptr_t bv6_slot = 0;
// __fastcall(self, stream): pushes `stream` as the one stack argument, records that slot's address, calls bv6_fn with ECX = self (EDX = stream, unread). The callee pops the slot (RET 4).
__declspec(naked) uint32_t __fastcall bv6_Call(void* /*self*/, void* /*stream*/) {
    __asm {
        push edx
        mov  dword ptr [bv6_slot], esp
        call dword ptr [bv6_fn]
        ret
    }
}
uint32_t bv6_off(const void* p) {
    const uint8_t* q = static_cast<const uint8_t*>(p);
    if (q >= bv6_self && q < bv6_self + 0x2C0) return (uint32_t)(q - bv6_self);
    return ((uintptr_t)p == bv6_slot) ? 0xFFFF0001u : 0xFFFF0002u;
}
void bv6_disturb() {
    if (!bv6_poke) return;
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::put32(bv6_self, 0x105 + (lab::ret32() % (0x2A9 - 0x105)), lab::ret32());
    if ((r & 0x30) == 0) lab::putp(bv6_sys, 0x98, (lab::get32(bv6_sys, 0x98) == (uint32_t)(uintptr_t)bv6_eng[0]) ? (void*)bv6_eng[1] : (void*)bv6_eng[0]);
}
uint32_t __fastcall bv6_Hdr(void* self, void*, void* s) {
    lab::rec(0x0047C280u, self, s);
    const uint32_t r = lab::ret32();
    const uint32_t v = lab::ret32();
    return ((r & 3) == 0) ? (v & 0xFFFFFF00u) : ((v & 0xFFFFFF00u) | (1u + ((v & 0xFF) % 255u)));
}
template <unsigned ADDR, unsigned N> uint32_t __fastcall bv6_Rd(void* s, void*, uint8_t* dst) {
    const uint32_t o = bv6_off(dst);
    lab::rec(ADDR, s, o);
    if (o < 0xFFFF0000u || (lab::ret32() & 3) != 0)
    {
        if (N == 1) dst[0] = static_cast<uint8_t>(lab::ret32());
        else for (unsigned k = 0; k < N; k += 4) { const uint32_t v = lab::ret32(); memcpy(dst + k, &v, 4); }   // N = 4 / 12 / 36: one scripted dword per 4 bytes (keeps the traced run short)
    }
    bv6_disturb();
    return lab::ret32();
}
uint32_t __fastcall bv6_Ptr(void* eng, void*, uint32_t ref) {
    lab::rec(0x00424330u, eng, ref);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004F5E30, 1334, ZBoid_vf006) {
    lab::CallMocks cm;
    cm.mock(0x0047C280, (void*)&bv6_Hdr);
    cm.mock(0x0042BDE0, (void*)&bv6_Rd<0x0042BDE0, 4>);
    cm.mock(0x0042BE20, (void*)&bv6_Rd<0x0042BE20, 1>);
    cm.mock(0x0042BEA0, (void*)&bv6_Rd<0x0042BEA0, 12>);
    cm.mock(0x0042BEE0, (void*)&bv6_Rd<0x0042BEE0, 36>);
    cm.mock(0x00424330, (void*)&bv6_Ptr);
    cm.sites({0x004F5E3A, 0x004F5E52, 0x004F5E60, 0x004F5E6E, 0x004F5E7C, 0x004F5E8A, 0x004F5E98, 0x004F5EA6, 0x004F5EB4, 0x004F5EC2, 0x004F5ED0, 0x004F5EDC, 0x004F5EF1, 0x004F5F03,
              0x004F5F18, 0x004F5F2A, 0x004F5F42, 0x004F5F50, 0x004F5F5E, 0x004F5F6C, 0x004F5F7A, 0x004F5F88, 0x004F5F96, 0x004F5FA4, 0x004F5FB2, 0x004F5FC0, 0x004F5FCE, 0x004F5FDC,
              0x004F5FEA, 0x004F5FF8, 0x004F6006, 0x004F6014, 0x004F6022, 0x004F6030, 0x004F603E, 0x004F604C, 0x004F605A, 0x004F6066, 0x004F607C, 0x004F6090, 0x004F609E, 0x004F60AA,
              0x004F60C0, 0x004F60D4, 0x004F60E2, 0x004F60F0, 0x004F60FE, 0x004F610C, 0x004F611A, 0x004F6128, 0x004F6136, 0x004F6144, 0x004F6152, 0x004F6160, 0x004F616E, 0x004F617A,
              0x004F6190, 0x004F61A4, 0x004F61B2, 0x004F61C0, 0x004F61CE, 0x004F61DC, 0x004F61E8, 0x004F61FD, 0x004F6211, 0x004F621F, 0x004F622B, 0x004F6241, 0x004F6255, 0x004F6263,
              0x004F6271, 0x004F627D, 0x004F6293, 0x004F62A7, 0x004F62B5, 0x004F62C3, 0x004F62CF, 0x004F62E5, 0x004F62F7, 0x004F630D, 0x004F6321, 0x004F632F, 0x004F633D, 0x004F634B,
              0x004F6359});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x2C0];
    alignas(16) static uint8_t stream[0x40];
    alignas(16) static uint8_t sysblk[0x2000];
    alignas(16) static uint8_t eng0[0x40];
    alignas(16) static uint8_t eng1[0x40];
    bv6_self = self;
    bv6_sys = sysblk;
    bv6_eng[0] = eng0;
    bv6_eng[1] = eng1;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(eng0, sizeof eng0);
    sc.add(eng1, sizeof eng1);
    sc.globalPtr(0x006A8C64, sysblk, sizeof sysblk);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, sysblk, sizeof sysblk);
        lab::fill(c.rng, eng0, sizeof eng0);
        lab::fill(c.rng, eng1, sizeof eng1);
        lab::putp(sysblk, 0x98, (c.rng.u32() & 1) ? (void*)eng1 : (void*)eng0);
        bv6_poke = c.rng.below(3) != 0;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { bv6_fn = 0x004F5E30; return bv6_Call(self, stream); },
                  [&] { bv6_fn = (uintptr_t)&h2::impl::ZBoid_vf006; return bv6_Call(self, stream); });
    }
}
