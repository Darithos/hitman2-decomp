// FUN_00564c00 -- 0x00564C00 -- boid_if.cpp (module guess from the tracked row before it, 0x005647C0): a script-interface call method of the boid
// interface (referenced only as an immediate at 0x005643D9, the registration list; no direct caller). It copies input parameters 0..3 of the call into
// the boid object held at this+0x14: float p0 -> +0x1B3, dword p1 -> +0x1B7, dword p2 -> +0x1BB, byte (p3 != 0) -> +0x1BF.
//
//   uint32_t __thiscall FUN_00564c00(BoidIf* this, OpaqueCallParameters_t* p);     // RET 4; ECX = this (read first: `mov ebp,ecx`)
//
//   p+4 -> input list = { holder** at +0, first index at +4, count at +8 }; records are 8 bytes { dword value, type byte at +4 } at [[holder]] + first * 8.
//   elemK = (count > K) ? &records[first + K] : (hook(), fallback)        hook = [0x006A8C88] (null-handler; INT3 when null)
//     fallback = p for K = 3, 2, 1; for K = 0 it is the value of parameter 1 (the original stores that value into its own argument slot [esp+0x18]
//     before it fetches element 0, and the hook path reloads the record pointer from that slot: writes own arg slot, thiscall RET 4)
//   e3 = elem3 (no type check); e2 = elem2, type in {0,2} else hook(); v2 = e2.value; e1 = elem1, type check; v1 = e1.value; e0 = elem0, type check
//   obj = this[+0x14]; obj[+0x1B7] = v1; obj[+0x1B3] = (float)e0.value (FLD/FSTP: kept as x87 in a naked helper); obj[+0x1BB] = v2; obj[+0x1BF] = (e3.value != 0)
//   EAX = obj (`mov eax,[ebp+0x14]` before the stores; all of EAX).
//
// The x87 copy (fld dword / fstp dword: quiets a signalling NaN) runs in a naked helper; the dword is read where the original's FLD reads it (before
// [this+0x14] and the stores). The element fetches' and hooks' EAX values never reach the RET. With a null hook the original executes INT3 (0x00564C32,
// 0x00564C5C, 0x00564C77, 0x00564CA5, 0x00564CC0, 0x00564CEE, 0x00564D09); after a resumed fetch trap the record pointer is EAX (`mov reg,eax` in the
// unreached bytes): written as __debugbreak() and a null record (not driven: cov_waiver, rule (aa)).
// Verified in the function lab (tests/lab/FUN_00564c00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// the null-handler hook, entered like the original (EAX = the hook's address, no argument, plain RET)
__declspec(naked) void __fastcall FUN_00564c00_CallHook(uint32_t /*hook*/) {
    __asm {
        mov  eax, ecx
        call eax
        ret
    }
}

// fld dword ptr [src] ; fstp dword ptr [dst], as the original's float copy
__declspec(naked) void __fastcall FUN_00564c00_CopyF(const uint32_t* /*src*/, void* /*dst*/) {
    __asm {
        fld  dword ptr [ecx]
        fstp dword ptr [edx]
        ret
    }
}

// hook() or INT3 when it is null
void FUN_00564c00_Hook() {
    const uint32_t hook = h2::g<uint32_t>(0x006A8C88);
    if (hook != 0u) { FUN_00564c00_CallHook(hook); return; }
    __debugbreak();
}

// element k of the input list of p; `fallback` is the record the hook path uses
uint8_t* FUN_00564c00_Elem(void* p, uint32_t k, uint8_t* fallback) {
    void* list = h2::rdp(p, 4);
    if (h2::rd<uint32_t>(list, 8) > k) {
        const uint32_t first = h2::rd<uint32_t>(list, 4);
        const uint32_t base = h2::rd<uint32_t>(h2::rdp(list, 0), 0);
        return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(base + first * 8u + k * 8u));
    }
    const uint32_t hook = h2::g<uint32_t>(0x006A8C88);
    if (hook != 0u) { FUN_00564c00_CallHook(hook); return fallback; }
    __debugbreak();
    return nullptr;
}

// the type check of the parameter (type byte 0 or 2), hook on a mismatch
void FUN_00564c00_Check(const uint8_t* rec) {
    const uint8_t t = h2::rd<uint8_t>(rec, 4);
    if (t != 0u && t != 2u) FUN_00564c00_Hook();
}
} // namespace

uint32_t __fastcall FUN_00564c00(void* self, void* /*edx*/, void* p) {
    uint8_t* const pb = static_cast<uint8_t*>(p);
    const uint8_t* e3 = FUN_00564c00_Elem(p, 3, pb);
    const uint8_t* e2 = FUN_00564c00_Elem(p, 2, pb);
    FUN_00564c00_Check(e2);
    const uint32_t v2 = h2::rd<uint32_t>(e2, 0);
    const uint8_t* e1 = FUN_00564c00_Elem(p, 1, pb);
    FUN_00564c00_Check(e1);
    const uint32_t v1 = h2::rd<uint32_t>(e1, 0);
    const uint8_t* e0 = FUN_00564c00_Elem(p, 0, reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(v1)));
    FUN_00564c00_Check(e0);
    const uint32_t v3 = h2::rd<uint32_t>(e3, 0);
    const uint32_t f0 = h2::rd<uint32_t>(e0, 0);
    uint8_t* obj = static_cast<uint8_t*>(h2::rdp(self, 0x14));
    h2::wr<uint32_t>(obj, 0x1B7, v1);
    FUN_00564c00_CopyF(&f0, obj + 0x1B3);
    h2::wr<uint32_t>(obj, 0x1BB, v2);
    h2::wr<uint8_t>(obj, 0x1BF, v3 != 0u ? 1u : 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj));
}

} // namespace h2::impl
