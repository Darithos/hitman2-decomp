// ZTreeGroup vtable slot 194 -- 0x00456A10 -- (re)build the group's tree-LOD helper object and refresh every child.
//
//   uint32_t __thiscall ZTreeGroup_vf194(ZTreeGroup* this);          // plain RET; EAX = the last value read from this+0x7B (see below)
//
// p = cdecl 0x004DFA10(0x2D);                                        (allocator)
// this[0x71] = p ? thiscall 0x005C77D0(p, 0x2800) : 0;               (RET 4; the callee ends in MOV EAX,ESI = p; the stored value is its EAX)
// f = thiscall 0x00456FB0(this, &vec3)  -> float in ST0;             (RET 4; vec3 = 12-byte local written by the callee)
//     the original then does `fst [slot]; fcomp [0x00640A60 = 1000.0f]; fnstsw ax; test ah,5; jp keep;  mov [slot], 0x447A0000 (1000.0f)`:  slot = float(f); if (f < 1000.0f) slot = 1000.0f
//     (NaN / equal / greater keep the stored value: the parity of C0|C2 is even for those);  the compare runs on the live FPU in a naked thunk (CallFloatClamp)
// thiscall 0x005C78B0(this[0x71], &vec3);  (RET 4; this[0x71] is re-read)
// arg = float( 32000.0f [0x006465FC] / slot );   x87: fld [0x6465FC]; fdiv [slot]; fstp arg      (executed as inline asm: live precision control, NaN / inf / 0 slot values)
// thiscall 0x005C78D0(this[0x71] (re-read), arg);  (RET 4)
// this.vf181(this[8]);   (vtable +0x2D4, one stack arg, result ignored)
// base = this[0x7B];  if (base && u16(base+2) != 0) {
//     i = 0;  do { child = *(base_current + 0x404 + 4*i)   (base_current = base for i == 0, re-read from this[0x7B] afterwards);   child.vf194();   (vtable +0x308, no stack args, result ignored)
//                  base_current = this[0x7B];  ++i; } while (i != u16(base_current + 2));       (the count is re-read each pass)
// }
// EAX AT THE RET: every exit path ends with EAX = the LAST read of this[0x7B] (0 when it was null; the re-read after the last child call otherwise). No callee result reaches EAX; the
// ignored results (vf181, child vf194) are overwritten by those loads. The two result-dependent callees: 0x005C77D0 (writes all of EAX: single ret after MOV EAX,ESI) and 0x00456FB0
// (float in ST0).
// The MSVC 6 exception frame (push -1 / handler / fs:[0], the saved allocation pointer in the frame) is not reproduced: it is not observable unless an exception propagates.
// Frame room (R2): the original's `sub esp,0x10`: one dword (the float slot, S+8) + the 12-byte vec3 (S+0xC..S+0x18) = the two locals below, laid out contiguously.
// Verified in the function lab (tests/lab/ZTreeGroup_vf194.cpp), at FNLAB_PC=24/53/64. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; push outv ; call fn ; (ST0 = float result) ; fst [slot] ; fcomp [1000.0f] ; fnstsw ax ; test ah,5 ; jp keep ; mov [slot], 1000.0f
// fn is a __thiscall callee with one stack argument (popped by the callee).
__declspec(naked) void __stdcall ZTreeGroup_vf194_CallFloatClamp(uintptr_t fn, void* ecxv, void* outv, float* slot) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 12]
        call eax
        mov  edx, [esp + 16]
        fst  dword ptr [edx]
        fcomp dword ptr ds:[0x00640A60]
        fnstsw ax
        test ah, 5
        jp   keep
        mov  dword ptr [edx], 0x447A0000
    keep:
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZTreeGroup_vf194(void* self, void* /*edx*/) {
    struct Locals { float slot; uint32_t vec3[3]; } L;       // S+8, S+0xC .. S+0x18
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x2Du);
    uint32_t objv = 0u;
    if (p != 0u) objv = h2::callThis<uint32_t>(0x005C77D0, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0x2800u);
    wr<uint32_t>(self, 0x71, objv);
    ZTreeGroup_vf194_CallFloatClamp(h2::resolveCall(0x00456FB0), self, L.vec3, &L.slot);
    h2::callThis<uint32_t>(0x005C78B0, rdp(self, 0x71), L.vec3);
    uint32_t arg;
    {
        float* const slotp = &L.slot;
        uint32_t* const argp = &arg;
        __asm {
            mov  edx, slotp
            mov  ecx, argp
            fld  dword ptr ds:[0x006465FC]
            fdiv dword ptr [edx]
            fstp dword ptr [ecx]
        }
    }
    h2::callThis<uint32_t>(0x005C78D0, rdp(self, 0x71), arg);
    h2::vcall<uint32_t>(self, 181, rd<uint32_t>(self, 8));
    uint32_t base = rd<uint32_t>(self, 0x7B);
    if (base == 0u) return base;
    uint32_t count = rd<uint16_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(base)), 2);
    if (count == 0u) return base;
    for (uint32_t i = 0;;) {
        const uint32_t child = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(base)), 0x404u + 4u * i);
        h2::vcall<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(child)), 194);
        base = rd<uint32_t>(self, 0x7B);
        count = rd<uint16_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(base)), 2);
        ++i;
        if (i == count) break;
    }
    return base;
}

} // namespace h2::impl
