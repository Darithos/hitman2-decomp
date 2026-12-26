// ZLNKOBJ vtable slot 145 -- 0x0047F6F0 -- build "<file part of path, minus strlen(ext) chars>" + word global 0x0068785C ("_") + name in a 256-byte stack buffer and,
// when `obj` is non-null, hand it to obj->vf144(buf, 0). `this` is not used (ECX is overwritten by the first REPNE SCASB).
//
//   uint32_t __thiscall ZLNKOBJ_vf145(ZLNKOBJ* this, const char* path, const char* name, ZObj* obj);   // RET 0xC
//
// Steps (the original's string ops, byte for byte):
//   len = strlen(path); i = len; while (path[i] != '\\') --i;   // scan BACKWARDS from the terminating NUL (no lower bound: path must contain a backslash)
//   strcpy(buf, path + i + 1);
//   buf[strlen(buf) - strlen((char*)0x00684AF0)] = 0;            // 0x00684AF0 = ".anm" in .data: strip the extension
//   *(uint16_t*)(buf + strlen(buf)) = *(uint16_t*)0x0068785C;   // the word "_\0" (two bytes are written)
//   memcpy(buf + strlen(buf), name, strlen(name) + 1);
//   return obj ? obj->vf144(buf, 0) : 0;                        // `call [eax+0x240]`, two stack args (RET 8 of the callee)
//
// EAX AT THE RET: obj == 0 -> 0 (`xor eax,eax`). Otherwise the vf144 result; at the call the original's EAX is obj's vtable pointer (`mov eax,[ecx]; call [eax+0x240]`), and
// the callee is any class's slot 144 (obj is an argument), so a callee path that does not write EAX hands back the vtable pointer: the call goes through a naked thunk
// that does exactly `mov eax,[ecx]; push 0; push buf; call [eax+0x240]`.
// The buffer is 0x100 bytes as in the original's frame (`sub esp,0x100`).
// Verified in the function lab (tests/lab/ZLNKOBJ_vf145.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// obj->vf144(buf, 0) with EAX = obj's vtable pointer at the call, exactly as the original.
__declspec(naked) uint32_t __fastcall VCall144Eax(void* /*obj*/, const char* /*buf*/) {
    __asm {
        mov  eax, [ecx]
        push 0
        push edx
        call dword ptr [eax + 240h]
        ret
    }
}
} // namespace

uint32_t __fastcall ZLNKOBJ_vf145(void* /*self*/, void* /*edx*/, const char* path, const char* name, void* obj) {
    char buf[0x100];
    uint32_t len = 0;
    while (path[len] != 0) ++len;
    uint32_t i = len;
    while (path[i] != '\\') --i;
    const char* src = path + i + 1;
    uint32_t k = 0;
    for (;;) {
        const char ch = src[k];
        buf[k] = ch;
        ++k;
        if (ch == 0) break;
    }
    uint32_t extLen = 0;
    while (h2::g<uint8_t>(0x00684AF0 + extLen) != 0) ++extLen;
    uint32_t bufLen = 0;
    while (buf[bufLen] != 0) ++bufLen;
    buf[bufLen - extLen] = 0;
    bufLen = 0;
    while (buf[bufLen] != 0) ++bufLen;
    const uint16_t w = h2::g<uint16_t>(0x0068785C);
    buf[bufLen] = static_cast<char>(w & 0xFF);
    buf[bufLen + 1] = static_cast<char>(w >> 8);
    uint32_t nameLen = 0;
    while (name[nameLen] != 0) ++nameLen;
    bufLen = 0;
    while (buf[bufLen] != 0) ++bufLen;
    for (uint32_t j = 0; j <= nameLen; ++j) buf[bufLen + j] = name[j];
    if (obj == nullptr) return 0u;
    return VCall144Eax(obj, buf);
}

} // namespace h2::impl
