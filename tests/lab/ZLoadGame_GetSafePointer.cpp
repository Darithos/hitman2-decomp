// Differential test: ZLoadGame_GetSafePointer (0x0042BCC0) against the original code. Lab v2 + globals 0x006A8C64 (g_pSysInterface, lab::SysIf) and 0x006A8C88 (g_pInt3Handler).
//   JUMP TABLE: the type read by this.vf5(&type) is 0..6 half of the time (0 and 5/6 -> default, 1 -> return 0, 2 -> 0x41C1B0, 3 -> 0x41C1C0, 4 -> the virtual call), else random.
//   Every table target is driven. slot 5 WRITES through its pointer argument (4 bytes): first call = type, second call = offset. 0x0041C1B0 / 0x0041C1C0 are mocked (ECX = the engine object,
//   full EAX result, plain RET); the offset is added after the call. The type-4 path calls slot 3 of the object at [[g+0x18A0]+0x18] through a NAKED pass-through mock (RET 4, one stack
//   arg): half of the time it returns its ENTRY EAX unchanged (= the object's vtable pointer in the original), so the reimplementation must preload EAX like the original. Two vtables alternate.
//   The default path calls the global hook (a logging mock function) or, with a null hook, executes INT3 (skipped by a vectored handler in both runs). Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZLoadGame_GetSafePointer.cpp"

namespace {
int g_bp = 0;
LONG CALLBACK SkipBreak(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    if (*reinterpret_cast<const uint8_t*>(e->ContextRecord->Eip) == 0xCC) e->ContextRecord->Eip += 1;
    ++g_bp;
    lab::rec(0xCCCCCCCCu, nullptr);
    return EXCEPTION_CONTINUE_EXECUTION;
}
void __cdecl Hook() { lab::rec(0x006A8C88u, nullptr); }
uint32_t __fastcall M5(void* self, void*, uint32_t* p) {
    const bool first = lab::g_env.log.empty();                              // the first slot-5 call is the first logged event of a run
    lab::rec(5, self);
    const uint32_t r = lab::ret32();
    if (first) *p = (r & 8) ? (r >> 4) % 7 : lab::ret32();                  // type: 0..6 or random
    else *p = lab::ret32();                                                 // offset
    return lab::ret32();
}
uint32_t __cdecl H3(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(3u, self, a1, eaxIn == *reinterpret_cast<const uint32_t*>(self) ? 1u : 0u);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M3() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H3
        add  esp, 12
        ret  4
    }
}
}

LAB_TEST(0x0042BCC0, 168, ZLoadGame_GetSafePointer) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0042BCC0;
    lab::CallMocks cm;
    cm.mock(0x0041C1B0, (void*)&lab::MockU32<0x0041C1B0>::fn);
    cm.mock(0x0041C1C0, (void*)&lab::MockU32<0x0041C1C0>::fn);
    cm.sites({0x0042BD0E, 0x0042BD26});
    if (!cm.ok()) c.fail("call mock setup failed");
    PVOID veh = AddVectoredExceptionHandler(1, SkipBreak);
    lab::MockVT vtSelf, vtA, vtB;
    vtSelf.set(5, (void*)&M5);
    vtA.set(3, (void*)&M3);
    vtB.set(3, (void*)&M3);
    alignas(16) uint8_t self[0x40], mid[0x40], obj[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mid, sizeof mid);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mid, sizeof mid);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(obj, 0, (i & 1) ? vtA.slot : vtB.slot);
        lab::putp(mid, 0x18, obj);
        lab::putp(sys.blk, 0x18A0, mid);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.u32() & 3) ? (uint32_t)(uintptr_t)&Hook : 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLoadGame_GetSafePointer(self, nullptr); });
    }
    RemoveVectoredExceptionHandler(veh);
    if (g_bp == 0) c.fail("the INT3 path was never taken");
}
