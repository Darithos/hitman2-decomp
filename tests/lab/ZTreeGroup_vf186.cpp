// Differential test: ZTreeGroup_vf186 (0x004568B0) against the original code (flag byte at this+0x76, only for the engine's current tree group).
//  * g_pSysInterface (0x006A8C64) is the ready-made SysIf fixture; the engine object's +0xAD8 equals `this` three quarters of the time;
//  * the flag argument is 0, 1 or a random byte (upper stack bytes random: the original reads only the low byte); this->0x76 equals it a fifth of the time;
//  * self vtable: slot 189 (0x2F4) is a NAKED mock that writes only AL (like the real `mov al,[ecx+0x5c]; ret`) and logs ECX/entry EAX, so the full EAX returned by the function
//    proves the entry-EAX preload; slot 9 returns a block pointer or null (g_retPtrs), slot 198 returns random;
//  * 0x005BDA60 returns a pointer or null; 0x00455C00 / 0x00455CF0 (RET 4) sometimes swap this->0x7B between two item arrays (same count): the list pointer is RE-READ after each call;
//  * the item array at this->0x7B has a word count at +2 (0..4, zero now and then) and the items at +0x404.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTreeGroup_vf186.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_arrA = nullptr;
uint8_t* g_arrB = nullptr;
void Swap() {
    const uint32_t cur = lab::get32(g_self, 0x7B);
    if (cur == (uint32_t)(uintptr_t)g_arrA) lab::putp(g_self, 0x7B, g_arrB);
    else if (cur == (uint32_t)(uintptr_t)g_arrB) lab::putp(g_self, 0x7B, g_arrA);
}
uint32_t __fastcall M455C00(void* ecxv, void*, uint32_t a) {
    lab::rec(0x00455C00, ecxv, a);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) Swap();
    return r;
}
uint32_t __fastcall M455CF0(void* ecxv, void*, uint32_t a) {
    lab::rec(0x00455CF0, ecxv, a);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) Swap();
    return r;
}
uint32_t __cdecl H189(void* ecxv, uint32_t eaxIn) {
    lab::rec(189u, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    return (eaxIn & 0xFFFFFF00u) | ((r & 1) ? 0u : ((r >> 8) | 1u) & 0xFFu);
}
__declspec(naked) void Mock189() {          // __thiscall, RET 0; writes only AL
    __asm {
        push eax
        push ecx
        call H189
        add  esp, 8
        ret
    }
}
int g_n9 = 0;
uint8_t* g_t1 = nullptr;
uint8_t* g_t2 = nullptr;
void* __fastcall M9(void* self, void*) {      // the first call may return null; the second one is dereferenced unchecked by the original, so it never does
    lab::rec(9u, self);
    const uint32_t r = lab::ret32();
    const int n = g_n9++;
    if (n == 0 && (r & 1)) return nullptr;
    return (r & 2) ? g_t1 : g_t2;
}
} // namespace

LAB_TEST(0x004568B0, 294, ZTreeGroup_vf186) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004568B0;
    lab::CallMocks cm;
    cm.mock(0x005BDA60, (void*)&lab::MockPtr<0x005BDA60>::fn);
    cm.mock(0x00455C00, (void*)&M455C00);
    cm.mock(0x00455CF0, (void*)&M455CF0);
    cm.sites({0x0045690D, 0x0045691F, 0x00456946, 0x0045698E, 0x0045699C, 0x004569BB});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT selfVt;
    selfVt.set(9, (void*)&M9);
    selfVt.set(189, (void*)&Mock189);
    selfVt.set(198, (void*)&lab::MockU32<198>::fn);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t arrA[0x500];
    alignas(16) uint8_t arrB[0x500];
    alignas(16) uint8_t t1[0x20];
    alignas(16) uint8_t t2[0x20];
    g_self = self;
    g_t1 = t1;
    g_t2 = t2;
    g_arrA = arrA;
    g_arrB = arrB;
    lab::g_retPtrs = {nullptr, t1, t2, t2};
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arrA, sizeof arrA);
    sc.add(arrB, sizeof arrB);
    sc.add(t1, sizeof t1);
    sc.add(t2, sizeof t2);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arrA, sizeof arrA);
        lab::fill(c.rng, arrB, sizeof arrB);
        lab::fill(c.rng, t1, sizeof t1);
        lab::fill(c.rng, t2, sizeof t2);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::put32(sys.engine, 0xAD8, c.rng.below(4) == 0 ? c.rng.u32() : (uint32_t)(uintptr_t)self);
        const uint32_t k = c.rng.below(3);
        const uint32_t flag = (k == 0 ? 0u : k == 1 ? 1u : c.rng.u32());
        const uint8_t cur = (c.rng.below(5) == 0) ? (uint8_t)flag : (uint8_t)(flag + 1u + c.rng.below(200));
        self[0x76] = (flag & 0xFF) == 0 && c.rng.below(2) ? 1 : cur;
        if ((flag & 0xFF) == 0 && self[0x76] == 0) self[0x76] = 0;
        const uint32_t cnt = c.rng.below(6) == 0 ? 0u : 1 + c.rng.below(4);
        *(uint16_t*)(arrA + 2) = (uint16_t)cnt;
        *(uint16_t*)(arrB + 2) = (uint16_t)cnt;
        lab::putp(self, 0x7B, c.rng.below(8) == 0 ? nullptr : (c.rng.below(2) ? arrA : arrB));
        lab::Both(c, sc, c.rng.u32(), [&] { g_n9 = 0; return original(self, flag); }, [&] { g_n9 = 0; return h2::impl::ZTreeGroup_vf186(self, nullptr, flag); });
    }
}
