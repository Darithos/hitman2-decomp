// ZGROUP vtable slot 158 -- 0x00440430 -- ask the object at engine+4 (engine = [g_pSysInterface+0x98]) for a record via its vf2, hand it to vf156 of this, return a field of it.
//
//   uint32_t __thiscall ZGROUP_vf158(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);     // RET 16
//
// eng = [0x006A8C64] + 0x98 -> object;  src = eng->0x04;                          // g_pSysInterface is a global POINTER, used unchecked (no null test in the original)
// rec = src->vf2(a1, a2, 0, 0);                                                    // vtable +0x08, 4 stack arguments pushed (0, 0, a2, a1); EAX at the call = a1
// if (!rec) return 0;                                                              // EAX = 0 (the zero result)
// this.vf156(rec, a3, a4);                                                         // vtable +0x270 of this, read AFTER the call above; 3 stack arguments (a4, a3, rec); result dead
// return rec->0x54;                                                                // mov eax,[esi+0x54]
//
// EAX AT THE RET: 0 on the null path, otherwise the DWORD at rec+0x54 (a full write); the vf156 result is dead. The vf2 result is USED (stored in ESI, tested, dereferenced): the original calls
// it with EAX = a1 (the last instruction before the call that touches EAX is `mov eax,[esp+0x18]`, a1), and the receiver class is not known (object at engine+4), so a callee that returns
// without writing all of EAX would hand a1's bits back: the call goes through a naked helper that preloads ECX and EAX like the original.
// The slot read of the receiver's vtable happens once ([ecx] before the pushes), the vtable of THIS is read after the call.
// Not checked by the lab: the real callees (mocked); EDX at the vf2 entry (the original's EDX = the vtable pointer, the helper's = the function pointer).
// Verified in the function lab (tests/lab/ZGROUP_vf158.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a4..a1 ; mov edx, fn ; mov ecx, ecxv ; mov eax, eaxIn ; call edx   -- a __thiscall virtual method with FOUR stack arguments whose result is used (it may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZGROUP_vf158_CallEax4(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    __asm {
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        mov  edx, [esp + 20]
        mov  ecx, [esp + 24]
        mov  eax, [esp + 28]
        call edx
        ret  28
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZGROUP_vf158(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    void* const sys = h2::gp(0x006A8C64);
    void* const eng = h2::rdp(sys, 0x98);
    void* const src = h2::rdp(eng, 4);
    const uint32_t vt = h2::rd<uint32_t>(src, 0);
    const uint32_t rec = ZGROUP_vf158_CallEax4(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x08), ptrBits(src), a1, a1, a2, 0u, 0u);
    if (rec == 0u) return 0u;
    void* const r = reinterpret_cast<void*>(static_cast<uintptr_t>(rec));
    h2::vcall<uint32_t>(self, 156, rec, a3, a4);
    return h2::rd<uint32_t>(r, 0x54);
}

} // namespace h2::impl
