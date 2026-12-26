// Differential test: ZActor_vf376 (0x0046A0E0) against the original code. Mocks (callmock.h + vtable arenas):
//  * 0x00424330 (thiscall, 1 arg, result ignored by the original): may rewrite p->f18 (the record field is re-read AFTER it) and swap [this] to vtable B (slot 217 is fetched after it);
//  * slot 217 (+0x364, 3 stack args, first = pointer to the out dword): logs the dword that is in the out slot at entry (must be the VALUE OF p, i.e. the original's argument slot), writes ONE byte code
//    (0..11: every case of the 9-entry jump table plus both out-of-range sides), may rewrite p->f1c / p->f20 and swap [this] to B (slots 272 / 70 are fetched later);
//  * 0x00484990 (thiscall, 1 arg RET 4, float result in ST0): random float, may rewrite p->f1c (FMUL reads it after the call); 0x005A145C (__ftol) runs for REAL in both;
//  * slot 272 (+0x440, naked, E = vtable): returns the string buffer S with a partial-AL write when the window of EAX matches (S lives 0x80 bytes after the vtable base in the same 256-byte window),
//    logs the out dword, the low byte of the bool (the upper bytes are stack garbage in the original), the third argument;
//  * 0x004DFA10 (cdecl allocator, naked, E = 0 must be logged): returns the destination block; may rewrite the string behind S (shorten / remove the NUL: the copy re-reads it), [this+0x52D], swap [this];
//  * slot 70 (+0x118, naked, E = vtable): logs all 11 dwords of the record and scribbles over them, returns its entry EAX / partial / random (full EAX compared).
// The tail result (EAX) is compared in full. Float edge values around the 0x32 compare (49.99, 50, 50.5, 51), NaN, inf, huge (indefinite integer) and +-0 drive __ftol and the signed compare.
// Run at FNLAB_PC=24, 53 and 64. Global fixture: 0x006A8C64 (sysif.h; only +0x98 is read, passed to 0x00424330).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZActor_vf376.cpp"

namespace {
uint8_t* g_P;
uint8_t* g_self;
uint8_t* g_arA;
uint8_t* g_arB;
uint8_t* g_dest;
int g_flags;

uint32_t valueResult(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t specialQ(lab::Rng& r) { return lab::specialF32q(r); }

uint32_t __fastcall M424330(void* ecxv, void*, uint32_t a) {
    lab::rec(0x00424330, ecxv, a);
    if (g_flags & 1) lab::put32(g_P, 0x18, lab::ret32());
    if (g_flags & 2) lab::put32(g_self, 0, (uint32_t)(uintptr_t)g_arB);
    return lab::ret32();
}
uint32_t M217common(uint32_t tag, void* self, uint32_t* outp, void* P, void* Pc) {
    lab::rec(tag, self, P, Pc, *outp);
    *reinterpret_cast<uint8_t*>(outp) = (uint8_t)(lab::ret32() % 12u);
    if (g_flags & 4) lab::put32(g_P, 0x1C, specialQ(lab::g_env.ret));
    if (g_flags & 8) g_P[0x20] = (uint8_t)lab::ret32();
    if (g_flags & 64) lab::put32(g_P, 0x18, lab::ret32());                 // p->f18 is copied into the record BEFORE this call
    if ((g_flags & 16) && tag == 217) lab::put32(g_self, 0, (uint32_t)(uintptr_t)g_arB);
    return lab::ret32();
}
uint32_t __fastcall M217a(void* self, void*, uint32_t* outp, void* P, void* Pc) { return M217common(217, self, outp, P, Pc); }
uint32_t __fastcall M217b(void* self, void*, uint32_t* outp, void* P, void* Pc) { return M217common(0x1217, self, outp, P, Pc); }
float __fastcall M484990(void* self, void*, uint32_t a) {
    lab::rec(0x00484990, self, a);
    if (g_flags & 32) lab::put32(g_P, 0x1C, specialQ(lab::g_env.ret));
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return 1.0f;
        case 1: return 0.5f;
        default: return lab::retF();
    }
}
uint32_t __cdecl H272(uint32_t tag, void* ecxv, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(tag, ecxv, eaxIn, a[1] & 0xFFu, a[2], *reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(a[0])));
    const uint32_t s = (uint32_t)(uintptr_t)(g_arA + 0x80);
    if ((lab::ret32() & 1) && (eaxIn & 0xFFFFFF00u) == (s & 0xFFFFFF00u)) return (eaxIn & 0xFFFFFF00u) | (s & 0xFFu);
    return s;
}
__declspec(naked) void M272a() {
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        push 272
        call H272
        add  esp, 16
        ret  12
    }
}
__declspec(naked) void M272b() {
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        push 0x1272
        call H272
        add  esp, 16
        ret  12
    }
}
uint32_t __cdecl H4DFA10(uint32_t eaxIn, uint32_t size) {
    lab::rec(0x004DFA10, nullptr, eaxIn, size);
    uint8_t* const s = g_arA + 0x80;
    if (g_flags & 256) {
        const uint32_t r = lab::ret32();
        switch (r % 3) {
            case 0: s[(r >> 8) % 120] = 0; break;                 // shorten
            case 1: for (int k = 0; k < 127; ++k) if (s[k] == 0) s[k] = 1; break;      // remove every NUL below the fixed one at 127
            default: break;
        }
    }
    if (g_flags & 512) { const uint32_t r = lab::ret32(); g_self[0x52D] = (uint8_t)r; g_self[0x52E] = (uint8_t)(r >> 8); }
    if (g_flags & 128) lab::put32(g_self, 0, (uint32_t)(uintptr_t)g_arB);
    return (uint32_t)(uintptr_t)g_dest;
}
__declspec(naked) void M4DFA10() {                                // cdecl, one stack argument
    __asm {
        push dword ptr [esp + 4]
        push eax
        call H4DFA10
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H70(uint32_t tag, void* ecxv, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(tag, ecxv, eaxIn, a[0], a[2]);
    uint8_t* const rec = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(a[1]));
    for (int k = 0; k < 11; ++k) lab::g_env.log.push_back(lab::get32(rec, 4 * k));
    for (int k = 0; k < 11; ++k) lab::put32(rec, 4 * k, lab::ret32());                // the callee may write the whole 0x2C-byte record room
    return valueResult(eaxIn);
}
__declspec(naked) void M70a() {
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        push 70
        call H70
        add  esp, 16
        ret  12
    }
}
__declspec(naked) void M70b() {
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        push 0x1070
        call H70
        add  esp, 16
        ret  12
    }
}
} // namespace

LAB_TEST(0x0046A0E0, 335, ZActor_vf376) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0046A0E0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x00484990, (void*)&M484990);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.sites({0x0046A0FC, 0x0046A130, 0x0046A1C6});
    if (!cm.ok()) c.fail("call mock setup failed");

    alignas(16) uint8_t P[0x30], self[0x540], dest[0x100];
    alignas(256) static uint8_t arA[0x600];
    alignas(256) static uint8_t arB[0x600];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(P, sizeof P); sc.add(self, sizeof self); sc.add(dest, sizeof dest);
    sc.add(arA, sizeof arA); sc.add(arB, sizeof arB);
    sys.declare(sc);
    g_P = P; g_self = self; g_arA = arA; g_arB = arB; g_dest = dest;
    static const uint32_t f1c[] = {0x42480000u, 0x42494000u, 0x424C0000u, 0x4247FAE1u, 0x00000000u, 0x80000000u, 0x501502F9u, 0xD01502F9u, 0x7FC00000u, 0x7F800000u, 0xFF800000u, 0x3F800000u, 0x42500000u, 0x41F00000u};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, P, sizeof P); lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, dest, sizeof dest);
        lab::fill(c.rng, arA, sizeof arA); lab::fill(c.rng, arB, sizeof arB);
        sys.fill(c.rng);
        if (c.rng.below(3) != 0) lab::put32(P, 0x1C, f1c[c.rng.below(sizeof f1c / sizeof f1c[0])]);
        else lab::put32(P, 0x1C, lab::specialF32q(c.rng));
        if (c.rng.coin()) P[0x20] = 0;
        // vtable A: slots 70 / 217 / 272 (arA is 256-aligned; the string S sits at +0x80 in the same window as the vtable base)
        lab::putp(arA, 0x118, (void*)&M70a);  lab::putp(arA, 0x364, (void*)&M217a); lab::putp(arA, 0x440, (void*)&M272a);
        lab::putp(arB, 0x118, (void*)&M70b);  lab::putp(arB, 0x364, (void*)&M217b); lab::putp(arB, 0x440, (void*)&M272b);
        uint8_t* const s = arA + 0x80;
        uint32_t len;
        switch (c.rng.below(4)) { case 0: len = 0; break; case 1: len = 1; break; default: len = c.rng.below(100); break; }
        for (int k = 0; k < 128; ++k) if (s[k] == 0) s[k] = 1;
        s[len] = 0; s[127] = 0;
        lab::putp(self, 0, arA);
        g_flags = c.rng.coin() ? 0 : (int)(c.rng.u32() & 1023u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, P); }, [&] { return h2::impl::ZActor_vf376(self, nullptr, P); });
    }
}
