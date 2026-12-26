// CIngameMap_End -- 0x0053F2D0 -- ingamemap.cpp, CIngameMap::End(): clears the dwords this+0x266 / +0x26A; unless the engine's flag 0x0041CBC0(E) (AL; E = [sys+0x98]) is set it
// marks the two map geoms 0x00424330(E, this[+0x96]) / 0x00424330(E, this[+0x9A]) with flag 0x400 at +0x30, calls 0x0053F7F0(this) and 0x00542100(this), shows the geom
// 0x00424330(E, this[+0x9E]) (its vf48(1), slot 48 = [vtbl+0xC0], RET 4), sets the floats this+0x2DA / +0x2DE = 1.0f and calls 0x0053F420(this); when the flag is set it calls the
// null handler [0x006A8C88] (INT3 when it is null; execution continues after it). Then G = 0x00422270(E) (E+0x1C4B), G.vf34("...", &ref) (slot 34 = [vtbl+0x88], RET 8, string
// 0x00691C80, ref zeroed first), this[+0x1AE] = 0x00424330(E, ref), and this[+0x1AE]->vf30(&M, &v) with a frame matrix M set to identity by 0x005C2BE0(&M) and v = (0, 0, 0)
// (slot 30 = [vtbl+0x78], RET 8).
//
//   uint32_t __thiscall CIngameMap_End(void* this);   // plain RET, no stack arguments (sub esp,0x34 frame)
//   EAX: the EAX of the last call vf30 (callee-EAX: entered through a naked preload thunk with EAX = &M, the original's last `lea eax,[esp+0x18]`).
// The null handler is entered through a naked thunk with EAX = the handler and ECX = E, as in the original (`call eax` right after the 0x0041CBC0 call left ECX = E).
// Frame locals sized from the original: ref 4 bytes, v 12 bytes, M 0x24 bytes (the frame room from [esp+0x14] to the saved ESI). Slots 48 / 34 / 30: receivers unknown (no
// vtable stored here), assumed to pop as pushed. 0x00424330 is __thiscall RET 4; 0x0041CBC0, 0x00422270, 0x0053F7F0, 0x00542100, 0x0053F420 and 0x005C2BE0 have no stack
// argument. Globals: g_pSysInterface 0x006A8C64 (re-read before each use, as the original), the null handler 0x006A8C88 (read once).
// Verified in the function lab (tests/lab/CIngameMap_End.cpp). Not hooked into the game. Size 331.
#include <cstdint>
#include <intrin.h>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// __stdcall(h, ecx): calls the handler h with EAX = h and ECX loaded (no stack argument).
__declspec(naked) void __stdcall CIngameMap_End_Handler(uint32_t /*h*/, const void* /*ecx*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        mov  ecx, dword ptr [esp + 8]
        call eax
        ret  8
    }
}
// __stdcall(obj, m, v): obj->vf30(m, v) entered with EAX = m (the original's second lea eax,[esp+0x18]); returns its EAX.
__declspec(naked) uint32_t __stdcall CIngameMap_End_V30(const void* /*obj*/, void* /*m*/, void* /*v*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        push dword ptr [esp + 12]
        mov  eax, dword ptr [esp + 12]
        push eax
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0x78]
        ret  12
    }
}
void* CIngameMap_End_Eng() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
} // namespace

uint32_t __fastcall CIngameMap_End(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x266, 0u);
    h2::wr<uint32_t>(self, 0x26A, 0u);
    void* const e0 = CIngameMap_End_Eng();
    if (static_cast<uint8_t>(h2::callThis<uint32_t>(0x0041CBC0, e0)) == 0) {
        const uint32_t g96 = h2::rd<uint32_t>(self, 0x96);
        void* a = h2::callThis<void*>(0x00424330, CIngameMap_End_Eng(), g96);
        h2::wr<uint32_t>(a, 0x30, h2::rd<uint32_t>(a, 0x30) | 0x400u);
        const uint32_t g9a = h2::rd<uint32_t>(self, 0x9A);
        void* b = h2::callThis<void*>(0x00424330, CIngameMap_End_Eng(), g9a);
        h2::wr<uint32_t>(b, 0x30, h2::rd<uint32_t>(b, 0x30) | 0x400u);
        h2::callThis<uint32_t>(0x0053F7F0, self);
        h2::callThis<uint32_t>(0x00542100, self);
        const uint32_t g9e = h2::rd<uint32_t>(self, 0x9E);
        void* d = h2::callThis<void*>(0x00424330, CIngameMap_End_Eng(), g9e);
        h2::vcall<uint32_t>(d, 48, 1u);
        h2::wr<uint32_t>(self, 0x2DA, 0x3F800000u);
        h2::wr<uint32_t>(self, 0x2DE, 0x3F800000u);
        h2::callThis<uint32_t>(0x0053F420, self);
    } else {
        const uint32_t h = h2::g<uint32_t>(0x006A8C88);
        if (h != 0) CIngameMap_End_Handler(h, e0);                    // ECX = E as the 0x0041CBC0 call left it
        else __debugbreak();
    }
    void* g = h2::callThis<void*>(0x00422270, CIngameMap_End_Eng());
    uint32_t ref = 0;
    h2::vcall<uint32_t>(g, 34, h2::gaddr(0x00691C80), &ref);
    const uint32_t r = ref;
    void* o = h2::callThis<void*>(0x00424330, CIngameMap_End_Eng(), r);
    h2::wr<uint32_t>(self, 0x1AE, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o)));
    uint32_t v[3] = {0u, 0u, 0u};
    alignas(4) uint8_t m[0x24];
    h2::callThis<uint32_t>(0x005C2BE0, m);
    return CIngameMap_End_V30(h2::rdp(self, 0x1AE), m, v);
}

} // namespace h2::impl
