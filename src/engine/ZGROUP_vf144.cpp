// ZGROUP vtable slot 144 -- 0x004410E0 -- find a child object of a group by (path) name; "\" separates path components, an optional "ROOT\" prefix is skipped.
//
//   void* __thiscall ZGROUP_vf144(ZGROUP* this, const char* name, void* startLink);        // RET 8; EAX = the found object (the link's +0x54 payload), `this`, a recursive result, or 0
//
// Objects: a "link" node L: L+0x30 flags, L+0x54 = payload P, L+0x60 = next link; this+0x50 = first link. A payload P: P+0 = vtable (slot 144 = +0x240 is this very function for groups), P+4 = name
// (NULL means "<NONAME>" at 0x00684A94), P+0xC = class object whose dword at +0x23 holds flags (bit 0x100000 = group; a NULL P counts as flags 0x200002), P+0x30 = flags (0x802 = skip).
//
//   r = this->vf9();                                                          // slot 9 = +0x24, thiscall, no args; ECX = this, EAX = the vtable pointer at the call
//   if (r == 0 && 0x00619070(name, "ROOT") == 0) return this;                // strcmpi (cdecl): the group's own name
//   if (startLink != 0) {                                                     // search the links AFTER startLink
//       p = 0x005A0E90(name, '\\');  if (p) name = p + 1;                     // strrchr: only the last component
//       for (L = startLink->+0x60; L; L = L->+0x60) {
//           P = L->+0x54;  f = P ? P->+0xC->+0x23 : 0x200002;
//           if (f & 0x100000) { f = P ? ... (read again); if (!(f & 0x100000) || (L->+0x30 & 0x802)) continue; }          // note: the flags word is L's here
//           if (P == 0) continue;
//           n = P->+4 or "<NONAME>";  if (0x005B2020(ECX = n, EDX = name) == 0) return L->+0x54;
//       }
//       return 0;
//   }
//   len = strlen(name) (repne scasb);  if (len > 5 && memcmp(name, "ROOT\\", 5) == 0 (repe cmpsb vs 0x00685170)) name += 5;
//   p = 0x005A0ED0(name, '\\');                                               // strchr
//   if (p != 0) {                                                             // "group\rest": the first component must name a group child
//       n = p - name;  L = this->+0x50;
//       if (!0x00429240(L)) return 0;                                         // thiscall, ECX = link: link && its payload's class flag 0x100000
//       do { P = L->+0x54;
//            if (!(P->+0x30 & 0x802)) { nm = P->+4 or "<NONAME>"; if (strlen(nm) == n && 0x00619100(nm, name, n) == 0) {      // strnicmp (cdecl, 3 args)
//                 r = P->vf144(p + 1, 0);   [ECX = P, EDX = P's vtable, EAX = p+1 at the call; slot 144 = +0x240, RET 8]    if (r) return r; } }
//            L = L->+0x60;
//       } while (0x00429240(L));
//       return 0;
//   }
//   for (L = this->+0x50; L; L = L->+0x60) {                                  // no backslash: leaf search among the children
//       P = L->+0x54;  f = P ? P->+0xC->+0x23 : 0x200002;
//       if ((f & 0x100000) && (P->+0x30 & 0x802)) continue;
//       if (P == 0) continue;
//       n = P->+4 or "<NONAME>";  if (0x005B2020(ECX = n, EDX = name) == 0) return L->+0x54;
//   }
//   return 0;
//
// EAX AT THE RET: a full write on every path: `mov eax,ebx` (this), `xor eax,eax` (and the `test eax,eax` zero of 0x00429240 on the loop-exit path), `mov eax,[esi+0x54]`, or the result of the
// recursive virtual call (slot 144 of any payload class: it can leave EAX untouched = p + 1, so that call goes through a naked thunk with ECX = payload, EDX = its vtable, EAX = p + 1 like the original).
// The slot-9 call is also a thunk (EAX = the vtable pointer at the call; only tested). The libc callees (strcmpi, strrchr, strchr, strnicmp, 0x005B2020 = wildcard compare, 0x00429240) write EAX on every
// path (read in the disassembly) and only their results are tested.
// 0x005B2020 takes its two inputs in ECX / EDX and returns with a plain RET (called as __fastcall). strrchr (0x005A0E90) uses STD and ends with CLD: the original's later `repne scasb` relies on DF = 0;
// the string instructions here are forward loops (DF assumed clear on entry).
// The `[esp+0x14]` / `[esp+0x18]` argument slots are used as variables by the original (name after the skip, the strchr result): dead after the call, kept in locals here.
// Unchecked by the lab: the real libc callees (mocked; they preserve EBX/ESI/EDI/EBP, read in their code), the real payload classes behind slot 144.
// Verified in the function lab (tests/lab/ZGROUP_vf144.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; call fn   (__thiscall, no stack arguments, may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZGROUP_vf144_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; push a2 ; push a1 ; call fn   (__thiscall virtual, TWO stack arguments, RET 8)
__declspec(naked) uint32_t __stdcall ZGROUP_vf144_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1, uint32_t a2) {
    __asm {
        mov  ecx, [esp + 8]             // ecxv
        mov  eax, [esp + 12]            // eaxIn
        mov  edx, [esp + 16]            // edxv
        push dword ptr [esp + 24]       // a2
        push dword ptr [esp + 24]       // a1 (the push moved a1 from +20 to +24)
        call dword ptr [esp + 12]       // fn (two pushes: +4 -> +12)
        ret  24
    }
}
inline uint32_t u32p(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline const char* cstr(uint32_t a) { return reinterpret_cast<const char*>(static_cast<uintptr_t>(a)); }
inline uint32_t strlenScas(const char* s) {           // repne scasb with ECX = -1: ~ECX - 1
    const volatile uint8_t* p = reinterpret_cast<const volatile uint8_t*>(s);
    uint32_t ecx = 0xFFFFFFFFu;
    for (;;) {
        if (ecx == 0) break;
        --ecx;
        const uint8_t b = *p++;
        if (b == 0) break;
    }
    return ~ecx - 1u;
}
inline uint32_t flagsOf(uint32_t payload) {            // P ? [[P+0xC]+0x23] : 0x200002
    if (payload == 0) return 0x200002u;
    const void* cls = h2::rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(payload)), 0xC);
    return h2::rd<uint32_t>(cls, 0x23);
}
inline const void* ptr(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }
constexpr uint32_t kNoName = 0x00684A94u;              // "<NONAME>"
} // namespace

uint32_t __fastcall ZGROUP_vf144(void* self, void* /*edx*/, const char* name, void* startLink) {
    const uint32_t me = u32p(self);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t r9 = ZGROUP_vf144_CallEax0(h2::rd<uint32_t>(ptr(vt), 0x24), me, vt);
    uint32_t ebp = u32p(name);                                           // mov ebp,[esp+0x14] (after the call)
    if (r9 == 0) {
        if (h2::callCdecl<uint32_t>(0x00619070, name, 0x00684578u) == 0) return me;
    }
    uint32_t esi = u32p(startLink);                                      // mov esi,[esp+0x18]
    if (esi != 0) {
        const uint32_t p = h2::callCdecl<uint32_t>(0x005A0E90, ebp, 0x5Cu);
        if (p != 0) ebp = p + 1u;
        esi = h2::rd<uint32_t>(ptr(esi), 0x60);
        while (esi != 0) {
            const uint32_t eax = h2::rd<uint32_t>(ptr(esi), 0x54);
            uint32_t ecx = flagsOf(eax);
            bool skip = false;
            if (ecx & 0x100000u) {
                ecx = flagsOf(eax);                                      // the original reads the flags a second time
                if ((ecx & 0x100000u) == 0) skip = true;
                else if (h2::rd<uint32_t>(ptr(esi), 0x30) & 0x802u) skip = true;
            }
            if (!skip && eax != 0) {
                uint32_t n = h2::rd<uint32_t>(ptr(eax), 4);
                if (n == 0) n = kNoName;
                typedef uint32_t(__fastcall * Cmp)(const char*, const char*);
                const uint32_t r = reinterpret_cast<Cmp>(h2::resolveCall(0x005B2020))(cstr(n), cstr(ebp));
                if (r == 0) return h2::rd<uint32_t>(ptr(esi), 0x54);
            }
            esi = h2::rd<uint32_t>(ptr(esi), 0x60);
        }
        return 0u;
    }

    // ---- no start link: path / leaf search among this's children
    const uint32_t len = strlenScas(cstr(ebp));
    if (len > 5u) {
        const volatile uint8_t* si = reinterpret_cast<const volatile uint8_t*>(static_cast<uintptr_t>(ebp));
        uint32_t di = 0x00685170u;                                       // "ROOT\" (a string literal MSVC placed in .data: read through the global accessor)
        bool zf = true;
        for (uint32_t k = 5; k != 0;) {                                  // repe cmpsb, ECX = 5
            const uint8_t a = *si++;
            const uint8_t b = h2::g<uint8_t>(di++);
            --k;
            zf = (a == b);
            if (!zf) break;
        }
        if (zf) ebp += 5u;
    }
    const uint32_t p = h2::callCdecl<uint32_t>(0x005A0ED0, ebp, 0x5Cu);
    if (p != 0) {
        uint32_t ebx = h2::rd<uint32_t>(self, 0x50);
        const uint32_t nm0 = ebp;                                        // [esp+0x14]
        const uint32_t clen = p - nm0;
        if (h2::callThis<uint32_t>(0x00429240, ptr(ebx)) == 0) return 0u;
        for (;;) {
            const uint32_t payload = h2::rd<uint32_t>(ptr(ebx), 0x54);
            if ((h2::rd<uint32_t>(ptr(payload), 0x30) & 0x802u) == 0) {
                const uint32_t edx = h2::rd<uint32_t>(ptr(payload), 4);
                const uint32_t edi = edx != 0 ? edx : kNoName;
                if (strlenScas(cstr(edi)) == clen) {
                    const uint32_t nm = edx != 0 ? edx : kNoName;
                    if (h2::callCdecl<uint32_t>(0x00619100, nm, nm0, clen) == 0) {
                        const uint32_t pvt = h2::rd<uint32_t>(ptr(payload), 0);
                        const uint32_t r = ZGROUP_vf144_CallEax2(h2::rd<uint32_t>(ptr(pvt), 0x240), payload, p + 1u, pvt, p + 1u, 0u);
                        if (r != 0) return r;
                    }
                }
            }
            ebx = h2::rd<uint32_t>(ptr(ebx), 0x60);
            if (h2::callThis<uint32_t>(0x00429240, ptr(ebx)) == 0) return 0u;
        }
    }
    uint32_t link = h2::rd<uint32_t>(self, 0x50);
    while (link != 0) {
        const uint32_t eax = h2::rd<uint32_t>(ptr(link), 0x54);
        const uint32_t ecx = flagsOf(eax);
        bool skip = false;
        if ((ecx & 0x100000u) != 0 && (h2::rd<uint32_t>(ptr(eax), 0x30) & 0x802u) != 0) skip = true;
        if (!skip && eax != 0) {
            uint32_t n = h2::rd<uint32_t>(ptr(eax), 4);
            if (n == 0) n = kNoName;
            typedef uint32_t(__fastcall * Cmp)(const char*, const char*);
            const uint32_t r = reinterpret_cast<Cmp>(h2::resolveCall(0x005B2020))(cstr(n), cstr(ebp));
            if (r == 0) return h2::rd<uint32_t>(ptr(link), 0x54);
        }
        link = h2::rd<uint32_t>(ptr(link), 0x60);
    }
    return 0u;
}

} // namespace h2::impl
