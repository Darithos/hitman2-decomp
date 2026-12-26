// ZHITMAN2 vtable slot 369 -- 0x0051EAF0 -- pick the action / animation code (a dword field of `this`) for the situation the player's targeted objects are in; sets *out = 1 for some of them.
//
//   uint32_t __thiscall ZHITMAN2_vf369(ZHITMAN2* this, uint32_t* out);        // RET 4; EAX = a dword read from this + 0x....(see below) or 0
//
// `this` fields: +0x440 flags (bit 0x1000 / 0x800 tested), +0x1154 / +0x1128 bytes, result dwords at +0xE30 +0xE00 +0xE04 +0xDFC +0xDF8 +0xE18 +0xE48 +0xF88 +0xE88 +0xE70 +0xEA0 +0xF0C +0xF10 +0xF70.
//   if (this[0x440] & 0x1000) return this[0xF70];
//   a = this->vf309();  b = this->vf308();                                     // slots 0x4D4 / 0x4D0 (single target each), thiscall, no args: object pointers (esi = a, edi = b)
//   if (this[0x440] & 0x800) {                                                 // flags RE-READ after the two calls
//       if (a && a->vf115(0x1007D2) [AL])  { *out = 1; return this[0xE30]; }   // slot 0x1CC, ONE arg
//       return 0;
//   }
//   if (a) { name = a->vf177()->+4 or "<NONAME>";                              // slot 0x2C4: returns an object whose +4 is a name pointer
//       strcmpi(name, "CrateGrocery") == 0 -> return this[0xE00];
//       first 6 bytes of name == "Pizza\0" (repe cmpsb vs 0x0068E110)  -> return this[0xE04];
//       strcmpi "BowlSushi" -> this[0xDFC];  "DrinkingGlassChampagne" / "DrinkingGlassWater" / "Sausages" -> this[0xDF8];  "CloseCombatChloroform" -> this[0xE18]; }
//   if (b) { if (this[0x1154] && strcmpi(b->vf177()->+4 or "<NONAME>", "Suitcase") == 0) { *out = 1; return this[0xE48]; }
//            if (b->vf115(0x1007D2) [AL]) { o = b->vf177(); if (o->vf185() == 2 && !this->vf239(0xB) [AL]) { *out = 1; return this[0xF88]; } } }
//   s = this->vf311();  if (!s) return 0;                                      // slot 0x4DC
//   code = s->vf203()->vf196();                                                // slots 0x32C then 0x310 on the returned object (EAX = ECX = the object at the second call)
//   code 0,1 -> this->vf310() ? this[0xE88] : this[0xE70];   code 2..6 -> this[0xEA0];   code 9 -> if (!this[0x1128]) 0 else
//        0x005B2020(ECX = (s->vf203()->+4 or "<NONAME>"), EDX = "*Poison*" 0x00687DDC) == 0 ? this[0xF0C] : this[0xF10];   code 7, 8, > 9 -> 0   (jump table: byte table 0x0051EDE0, targets 0x0051EDD0)
//
// EAX AT THE RET: a full write on every path (`mov eax,[ebx+disp]` or `xor eax,eax`); no callee EAX is returned. BUT the original TESTS results of virtual calls whose targets can return without writing
// EAX (tools/audit_callee_eax.py leaky(): slot 177: 403FE0, 404C80, 4BD180, 4BEEB0; slot 185: six targets; slot 239: 4709E0; slot 203: 403FE0, 475790, 5D6090; slot 196: 4799D0): AL tests, `cmp eax,2/9`
// and pointer uses then act on the EAX the original had at the call, so those calls go through naked thunks that load ECX, EAX and EDX exactly like the original (EAX at each call: flags #4; ((last EAX & ~0xFF) |
// this[0x1154]) #6 [last EAX = flags when a == 0, else the last strcmpi result]; the vtable pointer for #7, #9, #10, #12; the object pointer for #8 and #11). Slots 115, 308, 309, 310, 311 have a single
// target that writes EAX on every path (plain calls). The libc / 0x005B2020 results are only tested and those callees write EAX on every path.
// `*out = 1` is stored BEFORE the final `mov eax,[this+disp]` load (an `out` aliasing the result field is therefore observed as 1). The dead byte load `mov al,[this+0x440]` in the Suitcase path is not reproduced.
// Registers the lab cannot see: EDI/ESI/EBX/EBP hold values across all calls (callee-saved); ECX/EDX are always reloaded; EDX is only an input where the original set it (documented per thunk).
// Unchecked by the lab: the real callees (mocked), the real classes behind the leaky slots, EDX contents at the calls where the original has none (undefined/garbage).
// Verified in the function lab (tests/lab/ZHITMAN2_vf369.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; call fn   (virtual, no stack args, may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf369_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        call dword ptr [esp + 4]
        ret  16
    }
}
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; push a1 ; call fn   (virtual, ONE stack arg, RET 4)
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf369_Call1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        push dword ptr [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
inline uint32_t u32p(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline const void* ptr(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }
inline uint32_t vtOf(uint32_t obj) { return h2::rd<uint32_t>(ptr(obj), 0); }
inline uint32_t slotFn(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(ptr(vt), 4u * slot); }
constexpr uint32_t kNoName = 0x00684A94u;

inline uint32_t Strcmpi(uint32_t a, uint32_t b) { return h2::callCdecl<uint32_t>(0x00619070, ptr(a), ptr(b)); }
} // namespace

uint32_t __fastcall ZHITMAN2_vf369(void* self, void* /*edx*/, uint32_t* out) {
    const uint32_t me = u32p(self);
    if (h2::rd<uint32_t>(self, 0x440) & 0x1000u) return h2::rd<uint32_t>(self, 0xF70);
    const uint32_t esi = h2::vcall<uint32_t>(self, 309);
    const uint32_t edi = h2::vcall<uint32_t>(self, 308);
    const uint32_t flags = h2::rd<uint32_t>(self, 0x440);                       // EAX from here to the first call
    if (flags & 0x800u) {
        if (esi == 0) return 0u;
        const uint32_t r = h2::vcall<uint32_t>(ptr(esi), 115, 0x1007D2u);
        if ((r & 0xFFu) == 0) return 0u;
        *out = 1u;
        return h2::rd<uint32_t>(self, 0xE30);
    }
    uint32_t eaxTrack = flags;                                                  // the EAX the original holds at 0x51EC5C
    if (esi != 0) {
        const uint32_t vt = vtOf(esi);
        const uint32_t o = ZHITMAN2_vf369_Call0(slotFn(vt, 177), esi, flags, vt);          // #4: EAX = flags, EDX = vtable
        uint32_t ebp = h2::rd<uint32_t>(ptr(o), 4);
        if (ebp == 0) ebp = kNoName;
        if (Strcmpi(ebp, 0x0068F81Cu) == 0) return h2::rd<uint32_t>(self, 0xE00);
        {   // repe cmpsb, ECX = 6: bytes of the name against "Pizza\0" at 0x0068E110
            const volatile uint8_t* si = reinterpret_cast<const volatile uint8_t*>(static_cast<uintptr_t>(ebp));
            const volatile uint8_t* di = reinterpret_cast<const volatile uint8_t*>(static_cast<uintptr_t>(0x0068E110));
            bool zf = true;
            for (uint32_t k = 6; k != 0;) {
                const uint8_t a = *si++;
                const uint8_t b = *di++;
                --k;
                zf = (a == b);
                if (!zf) break;
            }
            if (zf) return h2::rd<uint32_t>(self, 0xE04);
        }
        if (Strcmpi(ebp, 0x0068F920u) == 0) return h2::rd<uint32_t>(self, 0xDFC);
        if (Strcmpi(ebp, 0x0068F76Cu) == 0 || Strcmpi(ebp, 0x0068F758u) == 0 || Strcmpi(ebp, 0x0068F74Cu) == 0) return h2::rd<uint32_t>(self, 0xDF8);
        const uint32_t d = Strcmpi(ebp, 0x0068CAFCu);
        if (d == 0) return h2::rd<uint32_t>(self, 0xE18);
        eaxTrack = d;                                                           // nonzero strcmpi result = EAX at 0x51EC50
    }
    if (edi != 0) {
        const uint32_t b = h2::rd<uint8_t>(self, 0x1154);
        if (b != 0) {
            const uint32_t vt = vtOf(edi);
            const uint32_t o = ZHITMAN2_vf369_Call0(slotFn(vt, 177), edi, (eaxTrack & 0xFFFFFF00u) | b, vt);   // #6: EAX = (previous EAX with AL = this[0x1154]), EDX = vtable
            uint32_t nm = h2::rd<uint32_t>(ptr(o), 4);
            if (nm == 0) nm = kNoName;
            if (Strcmpi(nm, 0x0068F5BCu) == 0) {
                *out = 1u;
                return h2::rd<uint32_t>(self, 0xE48);
            }
        }
        const uint32_t r115 = h2::vcall<uint32_t>(ptr(edi), 115, 0x1007D2u);
        if ((r115 & 0xFFu) != 0) {
            const uint32_t vt = vtOf(edi);
            const uint32_t o = ZHITMAN2_vf369_Call0(slotFn(vt, 177), edi, vt, 0u);                      // #7: EAX = vtable
            const uint32_t vto = vtOf(o);
            const uint32_t r185 = ZHITMAN2_vf369_Call0(slotFn(vto, 185), o, o, vto);                    // #8: EAX = ECX = o, EDX = vtable of o
            if (r185 == 2u) {
                const uint32_t vts = vtOf(me);
                const uint32_t r239 = ZHITMAN2_vf369_Call1(slotFn(vts, 239), me, vts, 0u, 0xBu);       // #9: EAX = vtable of this, ONE arg
                if ((r239 & 0xFFu) == 0) {
                    *out = 1u;
                    return h2::rd<uint32_t>(self, 0xF88);
                }
            }
        }
    }
    const uint32_t s = h2::vcall<uint32_t>(self, 311);
    if (s == 0) return 0u;
    const uint32_t vts = vtOf(s);
    const uint32_t t1 = ZHITMAN2_vf369_Call0(slotFn(vts, 203), s, vts, 0u);                             // #10: EAX = vtable of s
    const uint32_t vtt = vtOf(t1);
    const uint32_t code = ZHITMAN2_vf369_Call0(slotFn(vtt, 196), t1, t1, vtt);                          // #11: EAX = ECX = t1, EDX = vtable of t1
    if (code > 9u) return 0u;
    static const uint8_t kMap[10] = {0, 0, 1, 1, 1, 1, 1, 3, 3, 2};          // byte table at 0x0051EDE0: 0 = 0x51ED41, 1 = 0x51ED6B, 2 = 0x51ED79, 3 = 0x51EDC5 (return 0)
    switch (kMap[code]) {
        case 0:
            if (h2::vcall<uint32_t>(self, 310) != 0) return h2::rd<uint32_t>(self, 0xE88);
            return h2::rd<uint32_t>(self, 0xE70);
        case 1:
            return h2::rd<uint32_t>(self, 0xEA0);
        case 2: {
            if (h2::rd<uint8_t>(self, 0x1128) == 0) return 0u;
            const uint32_t vt2 = vtOf(s);
            const uint32_t o = ZHITMAN2_vf369_Call0(slotFn(vt2, 203), s, vt2, 0u);                      // #12: EAX = vtable of s
            uint32_t nm = h2::rd<uint32_t>(ptr(o), 4);
            if (nm == 0) nm = kNoName;
            typedef uint32_t(__fastcall * Cmp)(const char*, const char*);
            const uint32_t r = reinterpret_cast<Cmp>(h2::resolveCall(0x005B2020))(reinterpret_cast<const char*>(static_cast<uintptr_t>(nm)), reinterpret_cast<const char*>(0x00687DDC));
            if (r == 0) return h2::rd<uint32_t>(self, 0xF0C);
            return h2::rd<uint32_t>(self, 0xF10);
        }
        default:
            return 0u;
    }
}

} // namespace h2::impl
