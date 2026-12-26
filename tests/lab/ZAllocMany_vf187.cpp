// Differential test: ZAllocMany_vf187 (0x0042C3E0) against the original code. x87 + the cdecl runtime call 0x005A145C (__ftol) mocked: the mock pops ST0 with an
// 80-bit FSTP and logs the three dwords it popped (the exact FMUL product), then returns a scripted EAX.
// Global fixture: 0x006A8C64 -> the lab::SysIf block (the field at +0x38 is read after the call).
//
// The stack frame matters here: the alias case returns the address of the saved-ECX slot (E-4). The original and the reimplementation run through PinnedFastcall, which
// switches ESP to one fixed top of a private stack, so E is the same in both runs and EAX can be compared bit for bit. The alias case uses an object at top-0x28
// (this+0x1C is the saved-ECX slot); that object is NOT a Scene region (the original's push writes into it, a C++ frame cannot copy those writes), so only EAX is compared there.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZAllocMany_vf187.cpp"

namespace {
uint32_t __cdecl M5A() {                         // cdecl, no stack args: pops ST0 like __ftol does
    unsigned char b[12] = {};
    __asm {
        lea  eax, b
        fstp tbyte ptr [eax]
    }
    uint32_t w[3];
    memcpy(w, b, sizeof w);
    lab::rec(0x005A145C, nullptr, w[0], w[1], w[2]);
    return lab::ret32();
}

// mov esi,esp ; the arguments are read from the old stack, ESP is switched to `top`, the callee gets ECX = ecxv and one stack argument, then ESP is restored.
__declspec(naked) uint32_t __stdcall PinnedFastcall(uintptr_t fn, uintptr_t top, uint32_t ecxv, uint32_t arg) {
    __asm {
        push esi
        push edi
        mov  esi, esp
        mov  edi, [esi + 12]            // fn
        mov  ecx, [esi + 20]            // ecxv
        mov  eax, [esi + 16]            // top
        mov  esp, eax
        push dword ptr [esi + 24]       // arg
        call edi
        mov  esp, esi
        pop  edi
        pop  esi
        ret  16
    }
}
} // namespace

LAB_TEST(0x0042C3E0, 46, ZAllocMany_vf187) {
    lab::CallMocks cm;
    cm.mock(0x005A145C, (void*)&M5A);
    cm.sites({0x0042C3F7});
    if (!cm.ok()) c.fail("call mock setup failed");
    uint8_t* const stk = static_cast<uint8_t*>(VirtualAlloc(nullptr, 0x2000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!stk) c.fail("VirtualAlloc failed");
    const uintptr_t top = reinterpret_cast<uintptr_t>(stk) + 0x1000;
    uint8_t* const aliasSelf = reinterpret_cast<uint8_t*>(top - 0x28);      // this+0x1C == top-0xC == the saved-ECX slot (E = top-8)
    alignas(16) uint8_t normal[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(normal, sizeof normal);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, normal, sizeof normal);
        sys.fill(c.rng);
        const bool alias = (i % 4 == 0);
        uint8_t* const self = alias ? aliasSelf : normal;
        if (!alias) lab::put32(normal, 0x1C, c.rng.u32());
        const uint32_t arg = c.rng.u32();
        const uint32_t bits = (i % 7 == 0) ? 0x7FC00000u : arg;             // a quiet NaN now and then; the rest random
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return PinnedFastcall(0x0042C3E0, top, lab::u32Of(self), bits); },
                  [&] { return PinnedFastcall(reinterpret_cast<uintptr_t>(&h2::impl::ZAllocMany_vf187), top, lab::u32Of(self), bits); });
    }
    VirtualFree(stk, 0, MEM_RELEASE);
}
