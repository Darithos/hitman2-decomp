// ZEngineDataBase::GetZDefines -- 0x004203E0 -- walk a comma-separated list of define names a1 (the commas are overwritten with NULs) together with a typed value stream
// starting at a2+4, and register each name/value pair with the define table of the engine (the object returned by 0x00422270, i.e. engine+0x1C4B).
//
//   uint32_t __thiscall ZEngineDataBase_GetZDefines(ZEngineDataBase* this, char* a1, void* a2);     // RET 8; `this` is never used
//
//   cur = a2 + 4;  name = a1;  if (!name) return cur;                                                  // EAX = a2 + 4
//   for (;;) {
//       next = strchr(name, ',') /* 0x005A0ED0, cdecl */;  if (next) *next++ = 0;
//       k = (byte[cur] & 0x3F) - 1;            // (the original's `movsx edx,al; cmp edx,0xFF; je` can never be taken: the AND is unconditional)
//       if (k > 11) return k;                  // EAX = k (0xFFFFFFFF or 12..62); type 6 (k == 5) also returns: EAX = 5
//       T = 0x00422270([0x006A8C64][0x98]);    // `lea eax,[ecx+0x1C4B]; ret`; the global is read once per entry, after the value was parsed
//       k 0:  n = 0x005C0E40(&cur, buf) /*doubles*/; f = alloca((n*4+3)&~3); f[i] = (float)buf_d[i] (FLD double/FSTP float) for i < n;  eax = T.vf12(name, f, n, 3)   // +0x30
//       k 1:  n = 0x005C0C30(&cur, buf);                                              eax = T.vf12(name, buf, n, 3)
//       k 2:  n = 0x005C0A00(&cur, buf);                                              eax = T.vf13(name, buf, n, 2)   // +0x34
//       k 3/4: v = 0x005C1630(&cur);                                                  eax = T.vf16(name, v, 0xC / 0xE)  // +0x40
//       k 6/11: (T first) T.vf15(name, cur + 1, 0xF);                                 eax = 0x005C1050(&cur)            // +0x3C
//       k 7/9/10: v = 0x005C1430(&cur);                                               eax = T.vf24(name, v, 0x10 / 0x12 / 0x13)   // +0x60
//       k 8:  0x005ADE50(&L, 0x20, 0); 0x005C10C0(&cur, &L); t = T.vf17(name, &L, 0xF) /* +0x44 */; eax = 0x005ADE90(&L)  // ~L
//       if (!next) return eax;  name = next;
//   }
//
// EAX at the loop exit = the result of the last call of the last entry. Callee-EAX: the virtual calls are made with EAX = T (the original's `mov ecx,eax`), through the naked
// thunks GZD_Vc3/GZD_Vc4 (receiver T: an embedded object of the engine; its class is not checked by the lab). 0x005ADE90 (a list destructor) leaves EAX untouched when the list is
// empty: the original then returns vf17's result -> GZD_CallEax preloads it. 0x005C1050, 0x005C0E40, 0x005C0C30, 0x005C0A00, 0x005C1630, 0x005C1430 write EAX on every path.
// The doubles -> floats loop allocates on the stack with the game's __alloca_probe (0x005A1750) each time this entry type appears (never freed before the return): reproduced with
// _alloca in the loop body. FRAME (R2): 0x21C bytes of locals: buf = [0, 0x200), L = [0x200, 0x21C) -- `frame[0x21C]` has the same layout.
// Pop counts: the vf12/vf13 (4 args) and vf15/vf16/vf17/vf24 (3 args) callers rely on EBP, not ESP, after the calls; the counts are inferred from the pushes. The SEH frame is not reproduced.
// LIMIT: an entry with n > 64 doubles makes the original read past buf into L and its own saved registers/return address; not reproduced (our frame above L differs), not tested.
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZEngineDataBase_GetZDefines.cpp).
#include <cstdint>
#include <malloc.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

// ecx = obj ; eax = obj ; push c, b, a ; call [[obj] + byteOff] ; ret 20
__declspec(naked) uint32_t __stdcall GZD_Vc3(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        mov  edx, [esp + 8]
        mov  edx, [eax + edx]
        mov  eax, ecx
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call edx
        ret  20
    }
}
// the same with four stack arguments ; ret 24
__declspec(naked) uint32_t __stdcall GZD_Vc4(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*d*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        mov  edx, [esp + 8]
        mov  edx, [eax + edx]
        mov  eax, ecx
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        call edx
        ret  24
    }
}
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx ; ret 12      (a __thiscall callee without stack arguments that may return without writing EAX)
__declspec(naked) uint32_t __stdcall GZD_CallEax(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
inline void DoubleToFloat(const void* src, void* dst) {     // FLD double ; FSTP float
    __asm {
        mov  eax, src
        mov  edx, dst
        fld  qword ptr [eax]
        fstp dword ptr [edx]
    }
}
inline void* Table() { return h2::callThis<void*>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98)); }
} // namespace

uint32_t __fastcall ZEngineDataBase_GetZDefines(void* /*self*/, void* /*edx*/, char* a1, void* a2) {
    uint8_t frame[0x21C];
    uint8_t* const buf = frame;
    uint8_t* const L = frame + 0x200;
    uint32_t cur = A(a2) + 4u;
    char* name = a1;
    if (name == nullptr) return cur;
    uint32_t eax = 0;
    for (;;) {
        char* next = h2::callCdecl<char*>(0x005A0ED0, name, 0x2Cu);
        if (next != nullptr) { *next = 0; ++next; }
        const uint32_t k = (static_cast<uint32_t>(h2::rd<uint8_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(cur)), 0)) & 0x3Fu) - 1u;
        if (k > 11u) return k;
        switch (k) {
            case 0: {
                const int32_t n = h2::callThis<int32_t>(0x005C0E40, &cur, buf);
                uint8_t* const f = static_cast<uint8_t*>(_alloca((static_cast<uint32_t>(n) * 4u + 3u) & ~3u));
                for (int32_t i = 0; i < n; ++i) DoubleToFloat(buf + 8 * i, f + 4 * i);
                void* const T = Table();
                eax = GZD_Vc4(T, 0x30, A(name), A(f), static_cast<uint32_t>(n), 3u);
                break;
            }
            case 1: {
                const uint32_t n = h2::callThis<uint32_t>(0x005C0C30, &cur, buf);
                void* const T = Table();
                eax = GZD_Vc4(T, 0x30, A(name), A(buf), n, 3u);
                break;
            }
            case 2: {
                const uint32_t n = h2::callThis<uint32_t>(0x005C0A00, &cur, buf);
                void* const T = Table();
                eax = GZD_Vc4(T, 0x34, A(name), A(buf), n, 2u);
                break;
            }
            case 3:
            case 4: {
                const uint32_t v = h2::callThis<uint32_t>(0x005C1630, &cur);
                void* const T = Table();
                eax = GZD_Vc3(T, 0x40, A(name), v, k == 3 ? 0xCu : 0xEu);
                break;
            }
            case 5:
                return 5u;
            case 6:
            case 11: {
                const uint32_t p = cur + 1u;
                void* const T = Table();
                GZD_Vc3(T, 0x3C, A(name), p, 0xFu);
                eax = h2::callThis<uint32_t>(0x005C1050, &cur);
                break;
            }
            case 7:
            case 9:
            case 10: {
                const uint32_t v = h2::callThis<uint32_t>(0x005C1430, &cur);
                void* const T = Table();
                eax = GZD_Vc3(T, 0x60, A(name), v, k == 7 ? 0x10u : (k == 9 ? 0x12u : 0x13u));
                break;
            }
            default: {   // 8
                h2::callThis<uint32_t>(0x005ADE50, L, 0x20u, 0u);
                h2::callThis<uint32_t>(0x005C10C0, &cur, L);
                void* const T = Table();
                const uint32_t t = GZD_Vc3(T, 0x44, A(name), A(L), 0xFu);
                eax = GZD_CallEax(h2::resolveCall(0x005ADE90), A(L), t);
                break;
            }
        }
        if (next == nullptr) return eax;
        name = next;
    }
}

} // namespace h2::impl
