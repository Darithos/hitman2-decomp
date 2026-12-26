// Differential test: ZBloodSpray_vf082 (0x0042DEE0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; the engine object at +0x98 is `sys.engine`).
// Mocked direct calls: 0x00422270 (plain RET, returns ECX+0x1C4B: the mock logs ECX and does the same lea, so the "log object" lies inside sys.engine and carries a mock vtable there) and
// 0x00424300 (__thiscall, 1 stack arg). The virtual call is slot 24 of the log object (3 stack args). The function fills pointer tables inside `this` (post-state compare).
// EAX of the original is `lea eax,[esp+0x10]`, the address of a stack slot of its own frame = entry ESP - 4. That cannot be equal for two calls made from different frames, so BOTH sides are
// called through a thunk that records the entry ESP (`mov [slot],esp ; jmp target`) and the test compares (EAX - entry ESP) = 0xFFFFFFFC on each side: this checks the stack-slot relation
// exactly and nothing else is masked.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBloodSpray_vf082.cpp"

namespace {
uint32_t __fastcall LogObjMock(void* self, void*) {                 // 0x00422270: lea eax,[ecx+0x1C4B] ; ret
    lab::rec(0x00422270, self);
    return (uint32_t)(uintptr_t)self + 0x1C4Bu;
}
// `mov [saved], esp ; jmp target`: remembers the ESP the function was entered with (it points at the return address)
struct EspThunk {
    uint8_t* code;
    volatile uint32_t saved = 0;
    explicit EspThunk(uintptr_t target) {
        code = static_cast<uint8_t*>(VirtualAlloc(nullptr, 16, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        code[0] = 0x89; code[1] = 0x25;                                                 // mov [imm32], esp
        *reinterpret_cast<uint32_t*>(code + 2) = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&saved));
        code[6] = 0xE9;                                                                 // jmp target
        *reinterpret_cast<int32_t*>(code + 7) = static_cast<int32_t>(target - (reinterpret_cast<uintptr_t>(code) + 11));
    }
    ~EspThunk() { VirtualFree(code, 0, MEM_RELEASE); }
    EspThunk(const EspThunk&) = delete;
    EspThunk& operator=(const EspThunk&) = delete;
};
}

LAB_TEST(0x0042DEE0, 151, ZBloodSpray_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    EspThunk origTh(0x0042DEE0);
    EspThunk mineTh(reinterpret_cast<uintptr_t>(&h2::impl::ZBloodSpray_vf082));
    const Fn original = reinterpret_cast<Fn>(origTh.code);
    typedef uint32_t(__fastcall * FnMine)(void*, void*);
    const FnMine mine = reinterpret_cast<FnMine>(mineTh.code);
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&LogObjMock);
    cm.mock(0x00424300, (void*)&lab::MockU32<0x00424300, uint32_t>::fn);
    cm.sites({0x0042DEF5, 0x0042DF0D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::MockVT logVt;
    logVt.set(24, (void*)&lab::MockU32<24, uint32_t, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(sys.engine, 0x1C4B, logVt.slot);                  // the log object (engine+0x1C4B) has a vtable pointer at its dword 0
        lab::Both(c, sc, c.rng.u32(),
                  [&] { const uint32_t r = original(self); return r - origTh.saved; },
                  [&] { const uint32_t r = mine(self, nullptr); return r - mineTh.saved; });
    }
}
