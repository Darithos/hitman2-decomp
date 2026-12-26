// Differential test: FUN_00584ab0 (0x00584AB0, RET 4) against the original code: parent step 0x00588980 (mocked at 0x00584ABA: __thiscall, one argument, RET 4, logs ECX and the argument; it
// sometimes REWRITES this's vtable pointer to a second mock vtable, so the `mov eax,[esi]` after the call must be a fresh read), then `r1 = this.vf14()` (slot 0x38, no argument; a NAKED mock
// that logs ECX and its entry EAX (= the vtable pointer), returns the entry EAX unchanged / with only AL replaced / random; it sometimes rewrites the STREAM's vtable pointer, which the
// original read BEFORE this call (EBX) and must not re-read), then `stream.vf0(r1)` (slot 0 of the stream's vtable value read earlier; a NAKED mock that pops its one argument, logs ECX,
// the argument and its entry EAX (= r1) and returns the entry EAX unchanged / with only AL replaced / random). The full EAX of the last call is the result.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00584ab0.cpp"

namespace {
lab::MockVT* g_vtA_584ab0 = nullptr;
lab::MockVT* g_vtB_584ab0 = nullptr;
lab::MockVT* g_svtA_584ab0 = nullptr;
lab::MockVT* g_svtB_584ab0 = nullptr;
void* g_stream_584ab0 = nullptr;
uint32_t Leak_584ab0(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H14_584ab0(void* ecxIn, uint32_t eaxIn) {
    lab::rec(14, ecxIn, eaxIn);
    if (lab::ret32() & 1) lab::putp(g_stream_584ab0, 0, (lab::ret32() & 1) ? g_svtB_584ab0->slot : g_svtA_584ab0->slot);
    return Leak_584ab0(eaxIn);
}
__declspec(naked) void M14_584ab0() {              // __thiscall, no stack argument, plain RET
    __asm {
        push eax
        push ecx
        call H14_584ab0
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H0_584ab0(void* ecxIn, uint32_t eaxIn, uint32_t arg, uint32_t id) {
    lab::rec(id, ecxIn, arg, eaxIn);
    return Leak_584ab0(eaxIn);
}
__declspec(naked) void M0A_584ab0() { __asm { push 0x1000
                                             push dword ptr [esp + 8]
                                             push eax
                                             push ecx
                                             call H0_584ab0
                                             add  esp, 16
                                             ret  4 } }
__declspec(naked) void M0B_584ab0() { __asm { push 0x1001
                                             push dword ptr [esp + 8]
                                             push eax
                                             push ecx
                                             call H0_584ab0
                                             add  esp, 16
                                             ret  4 } }
uint32_t __fastcall M588980_584ab0(void* self, void*, void* arg) {
    lab::rec(0x00588980, self, arg);
    if (lab::ret32() & 1) lab::putp(self, 0, g_vtB_584ab0->slot);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00584AB0, 35, FUN_00584ab0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00584AB0;
    lab::CallMocks cm;
    cm.mock(0x00588980, (void*)&M588980_584ab0);
    cm.sites({0x00584ABA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB, svtA, svtB;
    vtA.set(14, (void*)&M14_584ab0);
    vtB.set(14, (void*)&M14_584ab0);
    svtA.set(0, (void*)&M0A_584ab0);
    svtB.set(0, (void*)&M0B_584ab0);
    g_vtA_584ab0 = &vtA; g_vtB_584ab0 = &vtB; g_svtA_584ab0 = &svtA; g_svtB_584ab0 = &svtB;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stream[0x40];
    g_stream_584ab0 = stream;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, (i & 1) ? vtB.slot : vtA.slot);
        lab::putp(stream, 0, (i & 2) ? svtB.slot : svtA.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00584ab0(self, nullptr, stream); });
    }
}
