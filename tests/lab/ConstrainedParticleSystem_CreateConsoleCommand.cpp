// Differential test: ConstrainedParticleSystem_CreateConsoleCommand (0x004E3D40) against the original code. Global fixtures: 0x006AECCC (use counter, read-modify-write; 0 -> the create path,
// others -> exit with counter+1, 0xFFFFFFFF wraps), 0x006AECC4 / 0x006AECC8 (the two object pointers written by the function; random before), 0x006A8C64 (g_pSysInterface, sysif.h fixture).
// Direct calls mocked (callmock.h): 0x004DFA10 (cdecl allocator, 1 arg) returns 0 about half of the time else a fake pointer; 0x005B3510 (thiscall constructor, 3 stack args, RET 12)
// returns a random value (the real one returns this), which must be what is stored and passed on. The system-interface slot 67 (+0x10C) is a NAKED mock that, like real callees may,
// sometimes returns its ENTRY EAX unchanged: the full EAX of the function (the last virtual call's result) is compared.
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ConstrainedParticleSystem_CreateConsoleCommand.cpp"

namespace {
uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __cdecl HSlot67(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(67, ecxv, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void MSlot67() {                                 // __thiscall(ecx, 1 stack arg), RET 4: HSlot67(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HSlot67
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004E3D40, 218, ConstrainedParticleSystem_CreateConsoleCommand) {
    typedef uint32_t(__fastcall * Fn)(void*);                      // `void __fastcall f(void)`: ECX unused; EAX compared
    const Fn original = (Fn)0x004E3D40;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x005B3510, (void*)&lab::MockU32<0x005B3510, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004E3D70, 0x004E3D96, 0x004E3DC0, 0x004E3DE6});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::SysIf sys;
    sys.vt.set(67, (void*)&MSlot67);
    lab::Scene sc;
    sys.declare(sc);
    sc.global(0x006AECCC);                                         // the counter
    sc.global(0x006AECC4);                                         // object pointers written by the function
    sc.global(0x006AECC8);
    for (int i = 0; i < 6000; ++i) {
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        const uint32_t pick = c.rng.below(8);
        sc.setG<uint32_t>(0x006AECCC, pick < 4 ? 0u : pick == 4 ? 0xFFFFFFFFu : pick == 5 ? 1u : c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(nullptr); }, [&] { return h2::impl::ConstrainedParticleSystem_CreateConsoleCommand(nullptr, nullptr); });
    }
}
