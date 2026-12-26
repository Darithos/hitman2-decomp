// FUN_0048c8c0 -- 0x0048C8C0 -- load/init method of an event object of checkinside.cpp (vtable 0x0064BB28, stored by its constructor at 0x0048CFCB; this function is its slot 32):
// reads its settings from a reader object, registers two messages, converts a reference to a pointer via g_pSysMem, looks up the main camera and finally decides whether to
// run the owner's virtual 113 and its own virtual 19.
//
//   uint32_t __thiscall FUN_0048c8c0(void* this, uint32_t unused, void* rdr);    // RET 8; the first stack argument is never read
//
//   [this+0x72] = rdr->0x005C1430(); [this+0x76] = rdr->0x005C1430(); [this+0x7A] = rdr->0x005C1430();      // __thiscall, no stack args (RET)
//   [this+0x7E] = rdr->0x005C1330(); [this+0x82] = rdr->0x005C1330();
//   word [this+0x86] = rdr->0x005C1530(); word [this+0x88] = rdr->0x005C1530();
//   byte [this+0x8A] = rdr->0x005C1330() != 0; byte [this+0x8B] = (...) != 0; byte [this+0x8C] = (...) != 0;
//   word [this+0x93] = 0x004206E0(engine, 0x006881B4 "MSG_GETINVENTORYLIST", 0, 0x006881CC "..checkinside.cpp", 0x1C);   // RegisterZMsg (RET 16), EAX at the call = the sys pointer
//   if ([this+0x76] == 0) {
//       o = [[engine]+0xAD8]->vf144(0x006864E0 "TrackLinkObjects", 0);      // slot 0x240/4, 2 args; EAX at the call = that object's vtable pointer
//       h = 0;
//       if (o) {                                                            // ConvPtr(o) inlined, g = [0x006A8C58] (g_pSysMem, vtable 0x0063C158)
//           if (g->vf7(o) == 0) {                                           // slot 0x1C, RET 4
//               g = [0x006A8C58] (RE-READ);
//               if (g->8 != 0 && g->0xC <= o && o < g->0x10) h = g->8(o);   // `mov ecx,edi ; call eax`: EAX = the function pointer, no stack arg
//               else { if ([o-4] == 0) g->vf41(o); h = [o-4]; }             // slot 0xA4, RET 4, result ignored
//           }
//       }
//       [this+0x76] = h;
//   }
//   byte [this+0x95] = 1;
//   scom = engine->0x00422270();   loc[0] = 0;   scom->vf34(0x006862B0 "MainCamera", &loc[0]);   [this+0x8D] = loc[0];      // GetSceneCom; slot 0x88/4, 2 args
//   word [this+0x91] = 0x004206E0(engine, 0x0068814C "MainCameraControl_GetFollowGeom", 0, 0x006881CC, 0x24);        // EAX at the call = the sys pointer
//   if (byte [this+0x8A]) [this+0x6E]->vf48(1);                            // slot 0xC0/4, 1 arg
//   r1 = 0x0040D7D0([this+0x72]);  b = byte [this+0x8B];                   // __thiscall, writes all of EAX on both paths
//   if (r1 == 0 && b == 0) { [this+0x6E]->vf113(&loc[4], 1); 0x005B28D0(&loc[4]); return this->vf19(); }   // EAX at the vf19 call = this's vtable pointer
//   if (r1 != 0 && b == 0) return r1 & 0xFFFFFF00;                          // `mov al,[esi+0x8B]` over the call result, AL = 0
//   r2 = 0x0040D7D0([this+0x8D]);
//   if (r2 != 0) return r2;
//   return this->vf19();                                                   // EAX at the call = r2 = 0
//
// Callee-EAX: slot 19 of vtable 0x0064BB28 is 0x0042C790 (`or [ecx+8],1 ; ret`: never writes EAX) and a subclass may override it, so both vf19 calls go through a naked thunk that
// enters with the original's EAX; their result is the function's EAX. The two RegisterZMsg calls (0x004206E0 can leave AX unwritten) enter with EAX = the sys pointer like the
// original, the vf144 call with EAX = the receiver's vtable pointer and the `call eax` with EAX = the function pointer (their results reach memory).
// Stack: loc is the original's whole 0x84-byte frame (rule R2): vf113 writes a by-value result at loc+4 that 0x005B28D0 then destroys.
// Arity: every callee's pop count is fixed by the original's later [esp+n] accesses (vf144 2, vf7 1, vf41 1, `call eax` 0, vf34 2, vf48 1, vf113 2, direct callees per their RET).
// Receivers: [[engine]+0xAD8] (slot 144), the scene com (slot 34) and the owner [this+0x6E] (slots 48, 113) are loaded pointers of unknown class (receiver unknown slot 144 / 34 /
// 48 / 113); g_pSysMem slots 7 and 41 pop 4 each (vtable 0x0063C158). Globals: 0x006A8C64 (pointer, read 3 or 4 times), 0x006A8C58 (pointer, read twice on the full ConvPtr path).
// Callers: none direct (vtable 0x0064BB28 slot 32 only). Verified in the function lab (tests/lab/FUN_0048c8c0.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t F48C_U(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* F48C_P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }

// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; push d,c,b,a ; call edx    (__thiscall callee with 4 stack args)
__declspec(naked) uint32_t __stdcall F48C_CallEax4(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*d*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        call edx
        ret  28
    }
}
// mov ecx,obj ; mov eax,[ecx] ; push b ; push a ; call [eax+0x240]
__declspec(naked) uint32_t __stdcall F48C_CallSlot144(const void* /*obj*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        call dword ptr [eax + 0x240]
        ret  12
    }
}
// mov eax,fn ; mov ecx,arg ; call eax
__declspec(naked) uint32_t __stdcall F48C_CallFn(uint32_t /*fn*/, uint32_t /*ecx*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        call eax
        ret  8
    }
}
// mov ecx,self ; mov edx,[ecx] ; mov eax,eaxIn ; call [edx+0x4C]
__declspec(naked) uint32_t __stdcall F48C_CallSlot19(const void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0x4C]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_0048c8c0(void* self, void* /*edx*/, uint32_t /*unused*/, void* rdr) {
    h2::wr<uint32_t>(self, 0x72, h2::callThis<uint32_t>(0x005C1430, rdr));
    h2::wr<uint32_t>(self, 0x76, h2::callThis<uint32_t>(0x005C1430, rdr));
    h2::wr<uint32_t>(self, 0x7A, h2::callThis<uint32_t>(0x005C1430, rdr));
    h2::wr<uint32_t>(self, 0x7E, h2::callThis<uint32_t>(0x005C1330, rdr));
    h2::wr<uint32_t>(self, 0x82, h2::callThis<uint32_t>(0x005C1330, rdr));
    h2::wr<uint16_t>(self, 0x86, static_cast<uint16_t>(h2::callThis<uint32_t>(0x005C1530, rdr)));
    h2::wr<uint16_t>(self, 0x88, static_cast<uint16_t>(h2::callThis<uint32_t>(0x005C1530, rdr)));
    h2::wr<uint8_t>(self, 0x8A, h2::callThis<uint32_t>(0x005C1330, rdr) != 0u ? 1 : 0);
    h2::wr<uint8_t>(self, 0x8B, h2::callThis<uint32_t>(0x005C1330, rdr) != 0u ? 1 : 0);
    h2::wr<uint8_t>(self, 0x8C, h2::callThis<uint32_t>(0x005C1330, rdr) != 0u ? 1 : 0);

    const uintptr_t regMsg = h2::resolveCall(0x004206E0);
    void* sys = h2::gp(0x006A8C64);
    h2::wr<uint16_t>(self, 0x93, static_cast<uint16_t>(F48C_CallEax4(regMsg, h2::rdp(sys, 0x98), F48C_U(sys), 0x006881B4u, 0u, 0x006881CCu, 0x1Cu)));

    if (h2::rd<uint32_t>(self, 0x76) == 0u) {
        const void* const reg = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8);
        const uint32_t o = F48C_CallSlot144(reg, 0x006864E0u, 0u);
        uint32_t h = 0u;
        if (o != 0u) {
            if (h2::vcall<uint32_t>(h2::gp(0x006A8C58), 7, o) == 0u) {
                void* const g = h2::gp(0x006A8C58);
                const uint32_t fn = h2::rd<uint32_t>(g, 0x8);
                if (fn != 0u && h2::rd<uint32_t>(g, 0xC) <= o && o < h2::rd<uint32_t>(g, 0x10)) {
                    h = F48C_CallFn(fn, o);
                } else {
                    if (h2::rd<uint32_t>(F48C_P(o), static_cast<uintptr_t>(-4)) == 0u) h2::vcall<uint32_t>(g, 41, o);
                    h = h2::rd<uint32_t>(F48C_P(o), static_cast<uintptr_t>(-4));
                }
            }
        }
        h2::wr<uint32_t>(self, 0x76, h);
    }
    h2::wr<uint8_t>(self, 0x95, 1);

    alignas(4) uint8_t loc[0x84];                                       // the original's 0x84-byte frame (R2)
    void* const scom = h2::callThis<void*>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
    h2::wr<uint32_t>(loc, 0, 0u);
    h2::vcall<uint32_t>(scom, 34, 0x006862B0u, F48C_U(loc));
    h2::wr<uint32_t>(self, 0x8D, h2::rd<uint32_t>(loc, 0));

    sys = h2::gp(0x006A8C64);
    h2::wr<uint16_t>(self, 0x91, static_cast<uint16_t>(F48C_CallEax4(regMsg, h2::rdp(sys, 0x98), F48C_U(sys), 0x0068814Cu, 0u, 0x006881CCu, 0x24u)));

    if (h2::rd<uint8_t>(self, 0x8A) != 0) h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 48, 1u);

    const uint32_t r1 = h2::callThis<uint32_t>(0x0040D7D0, h2::rdp(self, 0x72));
    const uint8_t b = h2::rd<uint8_t>(self, 0x8B);
    if (r1 == 0u) {
        if (b == 0) {
            h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 113, F48C_U(loc + 4), 1u);
            h2::callThis<uint32_t>(0x005B28D0, loc + 4);
            return F48C_CallSlot19(self, h2::rd<uint32_t>(self, 0));
        }
    } else if (b == 0) {
        return r1 & 0xFFFFFF00u;                                         // AL = the zero flag byte
    }
    const uint32_t r2 = h2::callThis<uint32_t>(0x0040D7D0, h2::rdp(self, 0x8D));
    if (r2 != 0u) return r2;
    return F48C_CallSlot19(self, r2);
}

} // namespace h2::impl
