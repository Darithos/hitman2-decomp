// ZGROUP vtable slot 169 -- 0x00440FC0 -- find a child by (backslash separated) path: walk this->0x50 / next 0x60 and match the first path component against each child's name.
//
//   uint32_t __thiscall ZGROUP_vf169(ZGROUP* this, const char* path, uint32_t mask);        // RET 8; EAX = see below
//
// p = strchr(path, '\\') [0x005A0ED0, __cdecl]; if (!p) p = path + strlen(path);  len = p - path;
// for (node = this->0x50; 0x00429240(node) /* __thiscall, no args: node valid */; node = node->0x60) {
//     child = node->0x54;
//     if (child->0x30 & mask) {
//         name = child->0x4 ?: "<NONAME>" (0x00684A94);
//         if (strlen(name) == len && 0x00619100(name, path, len) == 0) {            // __cdecl, 3 args (a strncmp-like compare)
//             if (*p == 0) return child;
//             return child.vf144(p + 1, 0);                                         // vtable +0x240, __thiscall, 2 stack args (RET 8), EAX = 0 at the call
//         }
//     }
// }
// return 0;                                                                         // EAX = the result (0) of the failing 0x00429240 call
// Callee-EAX: 0x00429240 writes the whole EAX on every path (xor eax,eax / mov eax,1). vf144 is a method of unknown classes and the original calls it with EAX = 0 (the result of the
// compare, tested for zero just before): the call goes through a naked thunk that preloads EAX = 0 (the lab mock sometimes returns its entry EAX unchanged).
// Globals: only the ADDRESS 0x00684A94 ("<NONAME>").
// Verified in the function lab (tests/lab/ZGROUP_vf169.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall virtual method with TWO stack args (RET 8) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZGROUP_vf169_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZGROUP_vf169(void* self, void* /*edx*/, const char* path, uint32_t mask) {
    const char* p = h2::callCdecl<const char*>(0x005A0ED0, path, 0x5Cu);
    if (!p) {
        p = path;
        while (*p) ++p;
    }
    const uint32_t len = static_cast<uint32_t>(p - path);
    void* node = h2::rdp(self, 0x50);
    uint32_t r = h2::callThis<uint32_t>(0x00429240, node);
    if (r == 0) return r;
    for (;;) {
        void* const child = h2::rdp(node, 0x54);
        if (h2::rd<uint32_t>(child, 0x30) & mask) {
            const char* name = static_cast<const char*>(h2::rdp(child, 4));
            if (!name) name = static_cast<const char*>(h2::gaddr(0x00684A94));
            uint32_t n = 0;
            while (name[n]) ++n;
            if (n == len) {
                const uint32_t cmp = h2::callCdecl<uint32_t>(0x00619100, name, path, len);
                if (cmp == 0) {
                    if (*p == 0) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(child));
                    const uint32_t vt = h2::rd<uint32_t>(child, 0);
                    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x240);
                    return ZGROUP_vf169_CallEax2(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(child)), 0u,
                                                 static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p + 1)), 0u);
                }
            }
        }
        node = h2::rdp(node, 0x60);
        r = h2::callThis<uint32_t>(0x00429240, node);
        if (r == 0) return r;
    }
}

} // namespace h2::impl
