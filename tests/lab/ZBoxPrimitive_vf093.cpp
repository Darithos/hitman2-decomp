// Differential test: ZBoxPrimitive_vf093 (0x0044BD70) against the original code. Lab v2: both direct calls are mocked:
//   0x005C2BE0  __thiscall (ECX = matrix), no stack args: the mock fills the WHOLE 36-byte matrix region with scripted dwords (R2: the callee may write the full room)
//   0x005C4D00  custom register convention: ECX = matrix, EDX = vec, 4 stack args, RET 0x10 (a __fastcall with 4 extra stack args). The mock logs the vec (3 dwords)
//               and the matrix (9 dwords) BY VALUE (they live in the caller's stack frame, so their addresses differ between the original and ours), plus the 4 stack args.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBoxPrimitive_vf093.cpp"

namespace {
// Before OUR call only: fill the 1 KB of free stack below the caller's ESP with garbage (the original just ran there and left its zero vector behind), so a local that
// our code forgets to write shows up as garbage instead of a lucky 0.
__declspec(naked) void __cdecl ZBoxPrimitive_vf093_PoisonStack() {
    __asm {
        lea  edx, [esp - 0x400]
        mov  ecx, esp
    again:
        mov  dword ptr [edx], 0xA5A5A5A5
        add  edx, 4
        cmp  edx, ecx
        jb   again
        ret
    }
}
uint32_t __fastcall ZBoxPrimitive_vf093_Ident(void* matrix, void*) {            // __thiscall, no stack args; plain RET
    lab::rec(0x005C2BE0, nullptr);
    for (size_t k = 0; k < 9; ++k) lab::put32(matrix, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall ZBoxPrimitive_vf093_Obb(const uint32_t* matrix, const uint32_t* vec, uint32_t p0, uint32_t a1, uint32_t a2, uint32_t a3) {   // RET 0x10
    lab::rec(0x005C4D00, nullptr, p0, a1, a2, a3, vec[0], vec[1], vec[2], matrix[0], matrix[1], matrix[2], matrix[3], matrix[4], matrix[5], matrix[6], matrix[7], matrix[8]);
    return lab::ret32();
}
}

LAB_TEST(0x0044BD70, 78, ZBoxPrimitive_vf093) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);       // RET 12; EAX = the 0x005C4D00 result
    const Fn original = (Fn)0x0044BD70;
    uint32_t(__fastcall * volatile mineFn)(void*, void*, uint32_t, uint32_t, uint32_t) = &h2::impl::ZBoxPrimitive_vf093;   // volatile: no inlining, so our frame is below the poisoned stack
    lab::CallMocks cm;
    cm.mock(0x005C2BE0, (void*)&ZBoxPrimitive_vf093_Ident);
    cm.mock(0x005C4D00, (void*)&ZBoxPrimitive_vf093_Obb);
    cm.sites({0x0044BD92, 0x0044BDB2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x40];                                            // two different `this` objects: the +0x18 pointer must follow
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self[0], sizeof self[0]);
        lab::fill(c.rng, self[1], sizeof self[1]);
        void* const obj = self[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();    // three distinct values: the argument order is checked through the call log
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, a1, a2, a3); },
                  [&] { ZBoxPrimitive_vf093_PoisonStack(); return mineFn(obj, nullptr, a1, a2, a3); });
    }
}
