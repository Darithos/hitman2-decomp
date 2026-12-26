// Differential test: ZCloth_vf006 (0x00435E30) against the original code. Lab v2 + global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; helper object = sys+0x98).
// Direct calls mocked: 0x0043BC30 (__thiscall RET 4, AL random: early return driven), 0x0042BDE0 (operator>>, RET 4: writes a scripted dword through its pointer argument;
// when the pointer is the function's own argument slot (a stack address, different in the two runs) the mock logs the dword it finds there instead of the address: it must hold
// the stream pointer at the first call, the scripted value of the previous read afterwards), 0x00424330 (GeomRefToPtr), 0x004DFA10 (__cdecl allocation).
// The stream's virtual method at slot 6 (+0x18, two stack args) is a naked mock that sometimes returns its ENTRY EAX unchanged (the allocation): full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZCloth_vf006.cpp"

namespace {
uint8_t* g_selfBlk = nullptr;
size_t   g_selfLen = 0;
uint32_t __fastcall M42BDE0(void* stream, void*, uint32_t p) {     // operator>>(stream, uint32_t* out): reads 4 bytes into *out, RET 4
    const bool inSelf = p >= (uint32_t)(uintptr_t)g_selfBlk && p < (uint32_t)(uintptr_t)g_selfBlk + g_selfLen;
    if (inSelf) lab::rec(0x0042BDE0, stream, p);
    else lab::rec(0x0042BDE0, stream, 0xFFFF0000u, *reinterpret_cast<uint32_t*>(p));   // the old content of the argument slot
    *reinterpret_cast<uint32_t*>(p) = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    return lab::ret32();
}
uint32_t __cdecl H6Read(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t a1, uint32_t a2) {
    lab::rec(id, ecxv, a1, a2);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void MRead() {                                   // __thiscall(ecx, 2 stack args), RET 8: H6Read(ecx, eax, 6, a1, a2)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push 6
        push eax
        push ecx
        call H6Read
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x00435E30, 184, ZCloth_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00435E30;
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&lab::MockBool<0x0043BC30, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.sites({0x00435E39, 0x00435E51, 0x00435E5D, 0x00435E72, 0x00435E84, 0x00435E99, 0x00435EAD, 0x00435EBB, 0x00435EC5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD0];
    alignas(16) uint8_t strm[0x40];
    g_selfBlk = self;
    g_selfLen = sizeof self;
    lab::MockVT vtStream;
    vtStream.set(6, (void*)&MRead);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        lab::putp(strm, 0, vtStream.slot);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); }, [&] { return h2::impl::ZCloth_vf006(self, nullptr, (uint32_t)(uintptr_t)strm); });
    }
}
