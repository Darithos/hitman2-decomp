// ZEngineDataBase::InitializeGeoms -- 0x00420130 -- initialise every geom referenced by the reference table a1 and the geom list at this+0x5D13, reporting the progress
// through 0x00422CF0 (the loading bar: kind 5).
//
//   uint32_t __thiscall ZEngineDataBase_InitializeGeoms(ZEngineDataBase* this, REFTAB* a1);       // RET 4; EAX = 0 on every path (the loops end on `mov eax,it; test eax,eax; jz`)
//
//   total = a1.vf5() * 2 + this[0x5D17];  i = 0;                                       // +0x14, no args; EAX at the call = a1's vtable pointer (naked thunk)
//   E = [0x006A8C64][0x98];  E[0xAD8].vf82();                                          // +0x148
//   a1.vf18(&it);  r = a1.vf20(&it);                                                   // +0x48 / +0x50, 1 arg each; EAX at the vf20 call = &it (naked thunk)
//   if (it) { denom = (float)total;  do { frac = (float)(i / denom); ++i;  0x00422CF0(this, 5, 0, frac);           // FILD i; FDIV float; FSTP float (float result in ST0, popped)
//            (EAX at the vf20 calls: &it at the first call of each loop and inside the last loop, a1's vtable pointer inside this first loop)
//            o = 0x00424320([0x006A8C64][0x98], r);  if (o && o[0x54]) o[0x54].vf82();  r = a1.vf20(&it); } while (it); }
//   for (n = this[0x5D13]; n; n = next) { ++i; f = byte n[0x20]; next = n[0x56];
//       if (f & 1) { 0x00422CF0(this, 5, 0, (float)((double)i / total));                  // FILD i; FIDIV dword total; FSTP float
//                    g = 0x00424330([0x006A8C64][0x98], n[0x48]);
//                    if (g) { if ((n[0x20] & 0x200) || !((g[8][0x3C] >> 10) & 1)) n.vf20(1, 0, 0);  g.vf117(); } } }      // +0x50 3 args, +0x1D4 no args
//   for (n = this[0x5D13]; n; n = next) { ++i; f = byte n[0x20]; next = n[0x56];
//       if (f & 2) { 0x00422CF0(this, 5, 0, (float)((double)i / total));
//                    g = 0x00424330([0x006A8C64][0x98], n[0x48]);
//                    if (g && ((n[0x20] & 0x200) || !((g[8][0x3C] >> 10) & 1))) n.vf20(2, 0, 0); } }
//   [0x006A8C64][0x98][0xAD8].vf83();                                                  // +0x14C
//   a1.vf18(&it);  r = a1.vf20(&it);
//   if (it) { denom = (float)total;  do { frac = (float)(i / denom); ++i;  0x00422CF0(this, 5, 0, frac);
//            o = 0x00424320([0x006A8C64][0x98], r);  if (o) { 0x005BBFA0(o, 0x800000, 0);  if (o[0x54]) o[0x54].vf83(); }  r = a1.vf20(&it); } while (it); }
//   return 0;
//
// 0x00424320 / 0x00424330 are `mov ecx,[ecx+4]; jmp` thunks into 0x00428400 / 0x00428470 (RET 4, EAX written on every path): pop count 4 inferred from those targets.
// FRAME (R2): the original reserves 0x18 bytes of locals; the iterator `it` is at +0xC with 0xC bytes of room up to the end of the frame: `frame[0x18]`, it = frame + 0xC.
// The x87 steps run in __asm (FILD/FDIV/FIDIV/FSTP) so the live precision control applies as in the original.
// UNCHECKED by the lab: the real classes behind the virtual slots; the pop counts 0 (a1.vf5, vf82, vf83, g.vf117), 4 (a1.vf18 / vf20) and 12 (n.vf20) are inferred from the pushes before
// each call (the original addresses its frame relative to ESP after every call, so any other count would break it).
// Global read: 0x006A8C64 (pointer, re-read at every use as the original does). Verified in the function lab (tests/lab/ZEngineDataBase_InitializeGeoms.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

// ecx = obj ; edx = [[obj] + byteOff] ; eax = eaxIn ; call edx ; ret 12          (a virtual method without stack arguments, EAX preloaded)
__declspec(naked) uint32_t __stdcall InitGeoms_VcEax0(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        mov  edx, [esp + 8]
        mov  edx, [eax + edx]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// the same with ONE stack argument ; ret 16
__declspec(naked) uint32_t __stdcall InitGeoms_VcEax1(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        mov  edx, [esp + 8]
        mov  edx, [eax + edx]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t IntToFloat(int32_t v) {        // FILD dword ; FSTP float
    uint32_t r;
    __asm {
        fild dword ptr [v]
        fstp dword ptr [r]
    }
    return r;
}
inline uint32_t DivF(int32_t i, uint32_t denom) {   // FILD dword i ; FDIV float denom ; FSTP float
    uint32_t r;
    __asm {
        fild dword ptr [i]
        fdiv dword ptr [denom]
        fstp dword ptr [r]
    }
    return r;
}
inline uint32_t DivI(int32_t i, int32_t total) {    // FILD dword i ; FIDIV dword total ; FSTP float
    uint32_t r;
    __asm {
        fild  dword ptr [i]
        fidiv dword ptr [total]
        fstp  dword ptr [r]
    }
    return r;
}
inline void* Engine() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
inline bool WantVf20(const void* n, const void* g) {
    if (h2::rd<uint32_t>(n, 0x20) & 0x200u) return true;
    const uint32_t v = h2::rd<uint32_t>(h2::rdp(g, 8), 0x3C);
    return ((v >> 10) & 1u) == 0;
}
} // namespace

uint32_t __fastcall ZEngineDataBase_InitializeGeoms(void* self, void* /*edx*/, void* a1) {
    uint8_t frame[0x18];
    void* const it = frame + 0xC;
    const uint32_t cnt = InitGeoms_VcEax0(a1, 0x14, h2::rd<uint32_t>(a1, 0));
    void* const adb = h2::rdp(Engine(), 0xAD8);
    const int32_t total = static_cast<int32_t>(cnt * 2u + h2::rd<uint32_t>(self, 0x5D17));
    int32_t i = 0;
    h2::vcall<uint32_t>(adb, 82);
    h2::vcall<uint32_t>(a1, 18, A(it));
    uint32_t r = InitGeoms_VcEax1(a1, 0x50, A(it), A(it));
    if (h2::rd<uint32_t>(it, 0) != 0) {
        const uint32_t denom = IntToFloat(total);
        do {
            const uint32_t frac = DivF(i, denom);
            ++i;
            h2::callThis<float>(0x00422CF0, self, 5u, 0u, frac);
            void* const o = h2::callThis<void*>(0x00424320, Engine(), r);
            if (o != nullptr) {
                void* const o2 = h2::rdp(o, 0x54);
                if (o2 != nullptr) h2::vcall<uint32_t>(o2, 82);
            }
            r = InitGeoms_VcEax1(a1, 0x50, h2::rd<uint32_t>(a1, 0), A(it));      // here the original has EAX = a1's vtable pointer (mov eax,[ebp])
        } while (h2::rd<uint32_t>(it, 0) != 0);
    }
    for (void* n = h2::rdp(self, 0x5D13); n != nullptr;) {
        ++i;
        const uint8_t f = h2::rd<uint8_t>(n, 0x20);
        void* const next = h2::rdp(n, 0x56);
        if (f & 1u) {
            h2::callThis<float>(0x00422CF0, self, 5u, 0u, DivI(i, total));
            const uint32_t id = h2::rd<uint32_t>(n, 0x48);
            void* const g = h2::callThis<void*>(0x00424330, Engine(), id);
            if (g != nullptr) {
                if (WantVf20(n, g)) h2::vcall<uint32_t>(n, 20, 1u, 0u, 0u);
                h2::vcall<uint32_t>(g, 117);
            }
        }
        n = next;
    }
    for (void* n = h2::rdp(self, 0x5D13); n != nullptr;) {
        ++i;
        const uint8_t f = h2::rd<uint8_t>(n, 0x20);
        void* const next = h2::rdp(n, 0x56);
        if (f & 2u) {
            h2::callThis<float>(0x00422CF0, self, 5u, 0u, DivI(i, total));
            const uint32_t id = h2::rd<uint32_t>(n, 0x48);
            void* const g = h2::callThis<void*>(0x00424330, Engine(), id);
            if (g != nullptr && WantVf20(n, g)) h2::vcall<uint32_t>(n, 20, 2u, 0u, 0u);
        }
        n = next;
    }
    h2::vcall<uint32_t>(h2::rdp(Engine(), 0xAD8), 83);
    h2::vcall<uint32_t>(a1, 18, A(it));
    r = InitGeoms_VcEax1(a1, 0x50, A(it), A(it));
    if (h2::rd<uint32_t>(it, 0) != 0) {
        const uint32_t denom = IntToFloat(total);
        do {
            const uint32_t frac = DivF(i, denom);
            ++i;
            h2::callThis<float>(0x00422CF0, self, 5u, 0u, frac);
            void* const o = h2::callThis<void*>(0x00424320, Engine(), r);
            if (o != nullptr) {
                h2::callThis<uint32_t>(0x005BBFA0, o, 0x800000u, 0u);
                void* const o2 = h2::rdp(o, 0x54);
                if (o2 != nullptr) h2::vcall<uint32_t>(o2, 83);
            }
            r = InitGeoms_VcEax1(a1, 0x50, A(it), A(it));
        } while (h2::rd<uint32_t>(it, 0) != 0);
    }
    return 0u;
}

} // namespace h2::impl
