// FUN_00572b70 -- 0x00572B70 (774 bytes, 0x00572B70..0x00572E76) -- a script-interface call method of tracklnk_hm2_if.cpp (module guess from the
// tracked row before it, 0x005716F0; census r1225: referenced only by the pointer immediate at 0x00570601, the registration-table writer of the
// same module; no direct caller, no Ghidra function).
// p = the parameter record: p[+4] = the input argument vector, p[+8] = the output vector (desc {elems**, start, count}, 8-byte elements
// {value, type byte}). elem(v, k) = count > k ? &(*elems)[start + k] : (hook(), (elem*)p)   hook = [0x006A8C88] (null-handler; INT3 when null)
//
//   uint32_t __thiscall FUN_00572b70(void* this, void* p);        // RET 4
//
//   e = elem(in, 0); 0x00567360(e, 1) (type check, RET 4); buf.id = e.value;
//   for k = 1..8: e = elem(in, k); 0x00567360(e, 2); buf.f[k-1] = e.value as float (FLD / FSTP: x87 kept, see below);
//   obj = this[+0x1C];  r = 0x00572E80(obj + 0x6CA, obj, &buf)  (__thiscall, RET 8; buf = the 36-byte frame of the original, rule R2);
//   o = elem(out, 0); v = r[0]; 0x00567360(o, 1); o.type = 1; o.value = v;
//   eax = 0x005690D0(elem(out, 1), r[1])   (RET 4: sets {value, type 2}, returns its ECX on every path but the INT3 one);
//   for k = 2..6: eax = 0x005690D0(0x00569110(p[+8], k) (RET 4: element k of the vector, or the hook's result), r[k]);
//   return eax.
//
// Convention: thiscall (ECX read first: `mov ebx,ecx` at 0x00572B7D; RET 4). EAX = the last 0x005690D0's EAX (it writes all of EAX on every
// path that returns: `mov eax,esi`).
// x87: the 8 float arguments are copied with `fld dword ptr [elem] ; fstp dword ptr [buf+..]` (a signalling NaN is quieted, the x87 status
// flags see the loads): kept as x87 instructions in the naked helper FUN_00572b70_Fcopy (no x87 compare in the function).
// The hook is called through a naked thunk with EAX = its own address like the original's `mov eax,[0x6A8C88] ; call eax`; its EAX is never
// used (the original reloads EDI / EBP / EAX from its argument slot [esp+0x38] = p after the call). With a null hook the original executes
// INT3 (0x00572BA4, 0x00572BDD, 0x00572C16, 0x00572C4F, 0x00572C88, 0x00572CC1, 0x00572CFA, 0x00572D33, 0x00572D6C, 0x00572DBB, 0x00572DF7);
// after a resumed trap the element pointer is EAX = 0 (`mov edi,eax` / `mov ebp,eax` dead bytes, or the fall-through with EAX = 0): written as
// __debugbreak() and a null element (not driven, rule (aa)).
// Global: [0x006A8C88] (the hook, read only). Verified in tests/lab/FUN_00572b70.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// the null-handler hook, entered like the original (EAX = the hook's address, no argument, plain RET)
__declspec(naked) uint32_t __fastcall FUN_00572b70_CallHook(uint32_t /*hook*/) {
    __asm {
        mov  eax, ecx
        call eax
        ret
    }
}

// `fld dword ptr [src] ; fstp dword ptr [dst]` as in the original (x87 kept: sNaN quieting and status flags)
__declspec(naked) void __fastcall FUN_00572b70_Fcopy(const void* /*src*/, void* /*dst*/) {
    __asm {
        fld  dword ptr [ecx]
        fstp dword ptr [edx]
        ret
    }
}

// element k of the vector at [p+off], or p after the hook when the vector has no element k
uint8_t* FUN_00572b70_Elem(void* p, uint32_t off, uint32_t k) {
    void* v = h2::rdp(p, off);
    if (h2::rd<uint32_t>(v, 8) > k) {
        const uint32_t first = h2::rd<uint32_t>(v, 4);
        const uint32_t base = h2::rd<uint32_t>(h2::rdp(v, 0), 0);
        return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(base + (first + k) * 8u));
    }
    const uint32_t hook = h2::g<uint32_t>(0x006A8C88);
    if (hook != 0u) {
        FUN_00572b70_CallHook(hook);
        return static_cast<uint8_t*>(p);
    }
    __debugbreak();
    return nullptr;
}
} // namespace

uint32_t __fastcall FUN_00572b70(void* self, void* /*edx*/, void* p) {
    uint32_t buf[9];                                   // {id, 8 floats}: the original's whole 0x24-byte frame
    uint8_t* e = FUN_00572b70_Elem(p, 4, 0);
    h2::callThis<uint32_t>(0x00567360, e, 1u);
    buf[0] = h2::rd<uint32_t>(e, 0);
    for (uint32_t k = 1; k <= 8; ++k) {
        e = FUN_00572b70_Elem(p, 4, k);
        h2::callThis<uint32_t>(0x00567360, e, 2u);
        FUN_00572b70_Fcopy(e, &buf[k]);
    }
    uint8_t* obj = static_cast<uint8_t*>(h2::rdp(self, 0x1C));
    const uint32_t* r = h2::callThis<const uint32_t*>(0x00572E80, obj + 0x6CA, obj, buf);
    uint8_t* o = FUN_00572b70_Elem(p, 8, 0);
    const uint32_t v0 = r[0];
    h2::callThis<uint32_t>(0x00567360, o, 1u);
    h2::wr<uint8_t>(o, 4, 1);
    h2::wr<uint32_t>(o, 0, v0);
    uint8_t* o1 = FUN_00572b70_Elem(p, 8, 1);
    uint32_t eax = h2::callThis<uint32_t>(0x005690D0, o1, r[1]);
    for (uint32_t k = 2; k <= 6; ++k) {
        const uint32_t v = r[k];
        void* ek = h2::callThis<void*>(0x00569110, h2::rdp(p, 8), k);
        eax = h2::callThis<uint32_t>(0x005690D0, ek, v);
    }
    return eax;
}

} // namespace h2::impl
