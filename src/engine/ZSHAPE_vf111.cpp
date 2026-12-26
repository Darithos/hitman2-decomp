// ZSHAPE vtable slot 111 -- 0x0044F6B0 -- copy-from: run the base copy (0x0043C870), and when the source object `a1` has the property 0x04000022 and a non-zero +0x1C link, copy that link into
// this+0x1C and, unless the link points inside the engine's own heap block, report it to the engine manager through its vf45 (a TAIL call).
//
//   uint32_t __thiscall ZSHAPE_vf111(ZSHAPE* this, ZSHAPE* a1);        // RET 4; EAX: see below
//
// thiscall 0x0043C870(this, a1);                                   // the ZGEOM vf111 thunk (`mov eax,[ecx]; jmp [eax+0x4C]`), RET 4, result ignored (EAX is reloaded from [a1] next)
// r = a1->vf115(0x04000022);        [EAX = a1's vtable pointer]    // [vt]+0x1CC, __thiscall, ONE stack argument (RET 4; 0x0043E880 in all 114 vtables), only AL is tested
// if ((uint8_t)r == 0) return r;                                   // exit 1: EAX = the full result of vf115 (the callee writes AL last: `xor al,al` / `mov al,1`)
// p = *(uint32_t*)(a1 + 0x1C);
// if (p == 0) return 0;                                            // exit 2: EAX = 0 (the value just loaded)
// *(uint32_t*)(this + 0x1C) = p;
// engine = [[0x006A8C64] + 0x98];  q = *(uint32_t*)(a1 + 0x1C);    // g_pSysInterface (global POINTER, unchecked); the link is RE-READ from a1
// P = *(uint32_t*)(engine + 0x1C47);                               // start of the engine's heap block (a heap block header sits at P-8: low 29 bits = size)
// if (q >= P && P != 0 && q < P + (*(uint32_t*)(P - 8) & 0x1FFFFFFF)) return P;     // exit 3: unsigned compares; EAX = P (the last value loaded into EAX)
// m = [0x006A8C58];                                                // the engine manager object (vtable 0x0063C158, global POINTER, unchecked)
// return m->vf45(*(uint32_t*)(this + 0x1C));    [EAX = m's vtable pointer]    // TAIL JUMP: `mov eax,[ecx]; ...; mov [esp+4],edx; jmp [eax+0xB4]`, RET 4 (0x0041B8E0)
// EAX AT THE RET: exit 1 = the vf115 result, exit 2 = 0, exit 3 = P, otherwise the vf45 target's EAX. Both virtual calls go through naked preload thunks with EAX = the vtable pointer like the
// original (callee-EAX rule; the real targets 0x0043E880 / 0x0041B8E0 do not read their entry EAX, audit_callee_eax: not leaky, so this is belt and braces). The receiver of vf115 is
// `a1` (any class; one single target 0x0043E880 exists in every vtable with a slot 115). The manager's class is not in data\vtables_raw.json (vtable 0x0063C158); its slot 45 = 0x0041B8E0
// (RET 4) was read from the exe image.
// Globals read: 0x006A8C64, 0x006A8C58 (pointers). Unchecked by the lab: the real callees (mocked); the original's CALL/JMP return address differences of the tail jump.
// Verified in the function lab (tests/lab/ZSHAPE_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZSHAPE_vf111_CallEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uintptr_t slotFn(uint32_t vt, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4));
}
} // namespace

uint32_t __fastcall ZSHAPE_vf111(void* self, void* /*edx*/, void* a1) {
    h2::callThis<uint32_t>(0x0043C870, self, a1);
    const uint32_t vt = h2::rd<uint32_t>(a1, 0);
    const uint32_t r = ZSHAPE_vf111_CallEax1(slotFn(vt, 115), ptrBits(a1), vt, 0x04000022u);
    if ((r & 0xFFu) == 0u) return r;
    const uint32_t p = h2::rd<uint32_t>(a1, 0x1C);
    if (p == 0u) return 0u;
    h2::wr<uint32_t>(self, 0x1C, p);
    void* const sys = h2::gp(0x006A8C64);
    void* const engine = h2::rdp(sys, 0x98);
    const uint32_t q = h2::rd<uint32_t>(a1, 0x1C);
    const uint32_t P = h2::rd<uint32_t>(engine, 0x1C47);
    if (!(q < P) && P != 0u) {
        const uint32_t end = (h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(P - 8u)), 0) & 0x1FFFFFFFu) + P;
        if (q < end) return P;
    }
    const uint32_t arg = h2::rd<uint32_t>(self, 0x1C);
    void* const m = h2::gp(0x006A8C58);
    const uint32_t vt2 = h2::rd<uint32_t>(m, 0);
    return ZSHAPE_vf111_CallEax1(slotFn(vt2, 45), ptrBits(m), vt2, arg);
}

} // namespace h2::impl
