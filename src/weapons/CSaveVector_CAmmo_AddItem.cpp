// CSaveVector_CAmmo_AddItem -- 0x00555E30 -- CSaveVector<CAmmo>::AddItem(CAmmo const&) (PS2 name, saveinv.cpp): appends a copy of a 0x88-byte CAmmo record (vtable dword
// + 0x80 bytes + one dword at +0x84) to a growable array { int cap @0, int count @4, CAmmo* data @8 }, doubling the capacity when it is full.
//
//   uint32_t __thiscall CSaveVector_CAmmo_AddItem(void* this, const CAmmo* item);   // RET 4
//
//   n = ++count                                             (stored before anything else; the new record goes to data[n], the index AFTER the increment, as in the original)
//   if (n < cap) { copy item bytes 4..0x83 and dword 0x84 into data[n] ; return &data[n] }
//   cap = 2 * cap ; d = 0x004DFA10(cap * 0x88)              (operator new, __cdecl, 1 arg; the caller pops)
//   if (d) for each of the cap new records: [rec] = 0x0065C84C (CAmmo vtable)   (the loop runs only when cap - 1 >= 0)
//   data = d (0 when the allocation failed)
//   for (i = 0; i < count; ++i) copy old[i] bytes 4..0x83 and dword 0x84 into data[i]   (data and count re-read every iteration, as the original does)
//   copy item into data[count] ; return 0x004029D0(old)    (operator delete, __cdecl, 1 arg)
//
// Copies are byte loops in the original's order (bytes 4..0x83 forward, then the dword at 0x84).
// EAX: &data[n] on the no-grow path; on the grow path the result of 0x004029D0, which may hand back its entry EAX (it tail-jumps to the CRT free or returns an allocator's vf3):
// called through a naked thunk entered with EAX = &data[count], as in the original (callee-EAX rule).
// Verified in the function lab (tests/lab/CSaveVector_CAmmo_AddItem.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov eax,eaxIn ; push a ; call edx ; add esp,4    (__cdecl callee with 1 arg that may return without writing EAX)
__declspec(naked) uint32_t __stdcall CSVAI_CdeclEax1(uintptr_t /*fn*/, uint32_t /*eaxIn*/, uint32_t /*a*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  eax, [esp + 8]
        push dword ptr [esp + 12]
        call edx
        add  esp, 4
        ret  12
    }
}
void CSVAI_Copy(uint8_t* dst, const uint8_t* src) {
    for (uint32_t i = 4; i < 0x84; ++i) dst[i] = src[i];
    h2::wr<uint32_t>(dst, 0x84, h2::rd<uint32_t>(src, 0x84));
}
} // namespace

uint32_t __fastcall CSaveVector_CAmmo_AddItem(void* self, void* /*edx*/, const uint8_t* item) {
    const int32_t cap = h2::rd<int32_t>(self, 0x0);
    uint8_t* const old = (uint8_t*)h2::rdp(self, 0x8);
    const int32_t n = (int32_t)((uint32_t)h2::rd<int32_t>(self, 0x4) + 1u);
    h2::wr<int32_t>(self, 0x4, n);
    if (n < cap) {
        uint8_t* const e = old + (uint32_t)n * 0x88u;
        CSVAI_Copy(e, item);
        return (uint32_t)(uintptr_t)e;
    }
    const uint32_t nc = (uint32_t)cap * 2u;
    h2::wr<uint32_t>(self, 0x0, nc);
    uint8_t* const d = h2::callCdecl<uint8_t*>(0x004DFA10, nc * 0x88u);
    if (d != nullptr) {
        const int32_t last = (int32_t)(nc - 1u);
        if (last >= 0) {
            uint8_t* r = d;
            uint32_t k = (uint32_t)last + 1u;
            do {
                h2::wr<uint32_t>(r, 0, 0x0065C84Cu);
                r += 0x88;
            } while (--k != 0);
        }
    }
    h2::wr<void*>(self, 0x8, d);
    for (int32_t i = 0; i < h2::rd<int32_t>(self, 0x4); ++i) {
        uint8_t* const dst = (uint8_t*)h2::rdp(self, 0x8) + (uint32_t)i * 0x88u;
        CSVAI_Copy(dst, old + (uint32_t)i * 0x88u);
    }
    uint8_t* const e = (uint8_t*)h2::rdp(self, 0x8) + (uint32_t)h2::rd<int32_t>(self, 0x4) * 0x88u;
    CSVAI_Copy(e, item);
    return CSVAI_CdeclEax1(h2::resolveCall(0x004029D0), (uint32_t)(uintptr_t)e, (uint32_t)(uintptr_t)old);
}

} // namespace h2::impl
