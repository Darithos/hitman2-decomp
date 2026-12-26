// ZWINOBJ vtable slot 136 -- 0x004BA100 -- store a value at +0x1C (OR 1 unless the second argument is -1), then for each element of the table at +0x3C
// (count +0x38, only if +0x40 is non-zero) call the virtual method at slot 3 (+0x0C) of the object g_pSysInterface->0x18A0->0x18 with the element, and
// store the stored value at +0x24 of the call's result.
//
//   uint32_t __thiscall ZWINOBJ_vf136(ZWINOBJ* this, uint32_t value, uint32_t flag);   // RET 8
//
// this->0x1C = value;
// if (flag != -1) this->0x1C = value | 1;
// if (this->0x40 == 0) return 0;                            // EAX = the loaded 0
// EAX = count = this->0x38;  edi = 0;
// while (edi < count) {                                     // loop; the first test is EAX = count, 0 skips it
//     obj = [[[0x6A8C64]+0x18A0]+0x18];                     // ECX (re-read every iteration)
//     elem = this->table(0x3C)[edi];                        // EAX = the call's argument (and EAX at the call)
//     r = obj.vf3(elem);                                    // call [edx+0xc]: __thiscall, 1 stack arg; EAX = the result
//     r->dword[0x24] = this->0x1C;                          // read after the call
//     EAX = count = this->0x38; edi++;
// }
// return EAX;                                               // = count (or 0 when +0x40 is zero)
//
// Callee-EAX: the receiver's class is unknown. The result is used as the pointer of the store (not returned), but a callee that returns without writing EAX
// hands back the element pointer, so the call goes through the naked thunk WinObjCallEax1 that preloads ECX and EAX (= elem) like the original.
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZWINOBJ_vf136.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// push arg ; mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx  -- a __thiscall virtual method with ONE stack argument (RET 4) that may return without writing EAX
__declspec(naked) uint32_t __stdcall WinObjCallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, dword ptr [esp + 8]
        mov  ecx, dword ptr [esp + 12]
        mov  eax, dword ptr [esp + 16]
        call edx
        ret  16
    }
}
uintptr_t slotFn(const void* obj, unsigned slot) {
    const void* const vt = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0)));
    return static_cast<uintptr_t>(h2::rd<uint32_t>(vt, slot * 4));
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZWINOBJ_vf136(void* self, void* /*edx*/, uint32_t value, uint32_t flag) {
    h2::wr<uint32_t>(self, 0x1C, value);                                        // mov [esi+0x1c],eax
    if (flag != 0xFFFFFFFFu) {                                                  // cmp [esp+0xc],-1; jz
        value |= 1u;
        h2::wr<uint32_t>(self, 0x1C, value);                                    // or eax,1; mov [esi+0x1c],eax
    }
    if (h2::rd<uint32_t>(self, 0x40) == 0) return 0u;                           // mov eax,[esi+0x40]; jz: EAX = 0
    uint32_t eax = h2::rd<uint32_t>(self, 0x38);                                // mov eax,[esi+0x38]
    uint32_t edi = 0;
    if (eax != 0) {                                                             // test eax,eax; jbe
        do {
            void* const sys = h2::gp(0x006A8C64);                               // mov eax,[0x6A8C64]
            void* ecx = h2::rdp(h2::rdp(sys, 0x18A0), 0x18);                    // mov ecx,[eax+0x18a0]; mov ecx,[ecx+0x18]
            const void* const table = h2::rdp(self, 0x3C);                      // mov eax,[esi+0x3c]
            eax = h2::rd<uint32_t>(table, edi * 4);                             // mov eax,[eax+edi*4]: the argument
            const uint32_t elem = eax;
            const uint32_t res = WinObjCallEax1(slotFn(ecx, 3), ptrBits(ecx), elem, elem);   // mov edx,[ecx]; push eax; call [edx+0xc]
            const uint32_t stored = h2::rd<uint32_t>(self, 0x1C);               // mov ecx,[esi+0x1c]
            h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(res)), 0x24, stored);   // mov [eax+0x24],ecx
            eax = h2::rd<uint32_t>(self, 0x38);                                 // mov eax,[esi+0x38]
            ++edi;
        } while (edi < eax);                                                    // cmp edi,eax; jc
    }
    return eax;
}

} // namespace h2::impl
