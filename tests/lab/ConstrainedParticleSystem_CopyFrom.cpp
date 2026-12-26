// Differential test: ConstrainedParticleSystem::CopyFrom (0x004E00F0) against the original code. Lab v2, direct calls mocked.
//   Callees: 0x004029D0 free (cdecl), 0x004DFA10 alloc (cdecl, returns one of four test buffers or null), 0x004DEF20 / 0x004DF140 element initialisers (__thiscall; the second keeps EDX,
//   the original counts in EDX across it, so its mock is naked). A null allocation makes the original (and the reimplementation, same rep movsd) fault in `rep movsd` at page 0:
//   a vectored handler skips that one instruction for both sides.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ConstrainedParticleSystem_CopyFrom.cpp"

namespace {
void __cdecl MFree(uint32_t p) { lab::rec(0x004029D0u, nullptr, p); }
uint32_t __cdecl MAlloc(uint32_t sz) {
    lab::rec(0x004DFA10u, nullptr, sz);
    return lab::u32Of(lab::retPtr());
}
void __cdecl Rec140(void* s) { lab::rec(0x004DF140u, s); }
__declspec(naked) void M140() {
    __asm {
        push edx
        push ecx
        push ecx
        call Rec140
        add  esp, 4
        pop  ecx
        pop  edx
        ret
    }
}
volatile bool g_armed = false;
LONG CALLBACK Veh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    const uint8_t* ip = reinterpret_cast<const uint8_t*>(e->ContextRecord->Eip);
    if (ip[0] == 0xF3 && ip[1] == 0xA5 && e->ContextRecord->Edi < 0x10000) { e->ContextRecord->Eip += 2; return EXCEPTION_CONTINUE_EXECUTION; }
    return EXCEPTION_CONTINUE_SEARCH;
}
} // namespace

LAB_TEST(0x004E00F0, 467, ConstrainedParticleSystem_CopyFrom) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004E00F0;
    PVOID veh = AddVectoredExceptionHandler(1, Veh);
    g_armed = true;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t src[0x80];
    alignas(16) uint8_t dstbuf[4][0x400];
    alignas(16) uint8_t a1[0x400], a2[0x400], a3[0x400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (auto& b : dstbuf) sc.add(b, sizeof b);
    sc.add(a1, sizeof a1);
    sc.add(a2, sizeof a2);
    sc.add(a3, sizeof a3);
    lab::g_retPtrs = {dstbuf[0], dstbuf[1], dstbuf[2], dstbuf[3], nullptr};
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&MFree);
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x004DEF20, (void*)&lab::MockU32<0x004DEF20>::fn);
    cm.mock(0x004DF140, (void*)&M140);
    cm.sites({0x004E0136, 0x004E0148, 0x004E0172, 0x004E01C2, 0x004E01D4, 0x004E01F0, 0x004E0238, 0x004E024A, 0x004E0264});
    if (!cm.ok()) c.fail("callmock setup");
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::fill(c.rng, a1, sizeof a1);
        lab::fill(c.rng, a2, sizeof a2);
        lab::fill(c.rng, a3, sizeof a3);
        for (auto& b : dstbuf) lab::fill(c.rng, b, sizeof b);
        // counts in src (they are copied into self): small, often zero
        for (uint32_t off : {0x28u, 0x2Cu, 0x30u, 0x34u}) {
            uint32_t n = c.rng.below(9);
            if (c.rng.below(4) == 0) n = 0;
            lab::put32(src, off, n);
        }
        if (i % 11 == 0) lab::put32(src, 0x28, 0);
        if (i % 13 == 0) lab::put32(src, 0x2C, 0);
        if (i % 17 == 0) lab::put32(src, 0x30, 0);
        lab::putp(src, 0x0F, a1);
        lab::putp(src, 0x13, a2);
        lab::putp(src, 0x17, a3);
        // old pointers in self: null or random (only passed to the free mock)
        for (uint32_t off : {0x0Fu, 0x13u, 0x17u}) lab::put32(self, off, c.rng.below(3) == 0 ? 0u : c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::ConstrainedParticleSystem_CopyFrom(self, nullptr, src); });
    }
    g_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
