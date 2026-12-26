// FUN_00419a90 -- 0x00419A90 -- a virtual method of the Win32 system interface (sysinterfacewintel.cpp; census r1225, no Ghidra function; referenced only as a slot of the table at
// 0x0063BEC0 (dword 0x0063C018), no direct caller): it rewrites the game's settings file. Unless the "already saved" byte this+0x5F is set, it takes the file name string
// this+0x1794 (0x005B3060, its c_str) and, when that begins with '@', works on the name after the '@' through the file system object fs = [0x006A8C60] (vtable 0x0063BA40):
//   if (!fs->vf13(name, 0)) return AL 0 ;                         exists        (+0x34 = 0x0040F140, RET 8; writes only AL: called through a preload thunk, EAX = fs's vtable)
//   size = fs->vf12(name, 0) ; buf = 0x004DFA10(size + 1) ;      size          (+0x30, RET 8), allocator (__cdecl)
//   fs->vf23(name, buf, size, 0, 0) ; buf[size] = 0 ;             read          (+0x5C, RET 0x14)
//   h = fs->vf5(name) ;                                           open (write)  (+0x14, RET 4)
//   dev = this+0x170C ; dev->vf159(&l68 = 0) ; dev->vf161(7, &l24 = 0)   (+0x27C / +0x284; receiver unknown: see the pop evidence below; their outputs are never read)
//   five texts in the frame: "%dx%d" (this+0x64, this+0x68), "%d" this+0x74, this+0x8C, this+0x90, this+0x94 (sprintf 0x005A1407, __cdecl)
//   a key table of packed 9-byte records {byte written, char* key, char* value} in the frame: Window (written = this+0x57, value 0), Resolution, DrawDll (value =
//   [[this+0x18A0]+4]), ColorDepth, ShadowDetail, TextureResolution, terminated by a null key;
//   then every line of the old text (strchr 0x005A0ED0 for '\n', else '\r', else the end) is compared with each key (_strnicmp 0x00619100 over the key's length): a line that
//   matches no key is written back unchanged (fs->vf14(h, line, len), +0x38, RET 0xC); the first unwritten matching key replaces it with "%s %s\r\n" (key, value) or "%s\r\n"
//   (no value) and is marked written; a line whose matching keys are all written already is dropped. Then every key not yet written is appended the same way;
//   fs->vf7(h) (+0x1C, close) and 0x004029D0(buf) (free, __cdecl; called through a preload thunk with EAX = buf as the original has it). Returns AL 1.
//
//   uint32_t __thiscall FUN_00419a90(void* this);      // plain RET, no stack argument (reads ECX first: `mov esi,ecx`)
//   EAX AT THE RET: only AL is written (`mov al,1` / `xor al,al`); bits 8..31 = the caller's EAX (this+0x5F set), the c_str pointer (no '@'), vf13's EAX (file missing) or the
//   free call's EAX (done). Second parameter `entryEax`.
//
// Pop counts: fs slots from the stored vtable 0x0063BA40 of the only class stored in 0x006A8C60 (FUN_0040eaf0; see src/engine/CConfigReader_Read.cpp): slot 5 RET 4, 7 `jmp
// [IAT 0x0063B1A4]` (one argument), 12 RET 8, 13 RET 8, 14 RET 0xC, 23 RET 0x14; the frame agrees at every site. dev's slots 159 / 161 (receiver unknown, this+0x170C): frame
// evidence only: after slot 159 `lea eax,[esp+0x24]` / `mov [esp+0x28],ebx` (one push later) name the same dword, so it popped its 1 argument; after slot 161 the byte stored at
// [esp+0x1B] with 2 pushes outstanding is read back as [esp+0x53] with 0x40 bytes outstanding, so it popped its 2 arguments.
// The frame is mirrored by `f` at the original's offsets (from ESP after `push edi`): the 12- and 16-byte text buffers at 0x70 / 0x7C / 0x88 / 0x94 / 0xA4, the key table at
// 0x28, the 0x100-byte line buffer at 0xB0, the two out dwords at 0x24 / 0x68, so a long "%dx%d" overflows into the next buffer exactly as in the original. strlen is inline
// (`repne scasb`) in the original. Verified in tests/lab/FUN_00419a90.cpp.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
uint32_t FUN_00419a90_freeTgt;
// fs->vf13(name, flag) entered with EAX = fs's vtable pointer (the original: `mov eax,[ecx] ; push ; push ; call [eax+0x34]`); returns the callee's full EAX.
__declspec(naked) uint32_t __stdcall FUN_00419a90_Exists(void* /*fs*/, const void* /*name*/, uint32_t /*flag*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        mov  eax, dword ptr [ecx]
        call dword ptr [eax + 0x34]
        ret  12
    }
}
// 0x004029D0(buf) (__cdecl) entered with EAX = buf (the original: `mov eax,[esp+0x1C] ; push eax ; call`); returns the callee's full EAX.
__declspec(naked) uint32_t __stdcall FUN_00419a90_Free(void* /*buf*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        push eax
        call dword ptr [FUN_00419a90_freeTgt]
        add  esp, 4
        ret  4
    }
}
inline uint32_t Sprintf_19a90(void* dst, uintptr_t fmt, uint32_t a) { return h2::callCdecl<uint32_t>(0x005A1407, dst, h2::gaddr(fmt), a); }
inline uint32_t Sprintf_19a90(void* dst, uintptr_t fmt, uint32_t a, uint32_t b) { return h2::callCdecl<uint32_t>(0x005A1407, dst, h2::gaddr(fmt), a, b); }
} // namespace

uint32_t __fastcall FUN_00419a90(uint8_t* self, uint32_t entryEax) {
    if (h2::rd<uint8_t>(self, 0x5F) != 0) return (entryEax & 0xFFFFFF00u) | 1u;
    const uint32_t path = h2::callThis<uint32_t>(0x005B3060, self + 0x1794);
    if (*reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(path)) != '@') return path & 0xFFFFFF00u;
    const char* const name = reinterpret_cast<const char*>(static_cast<uintptr_t>(path)) + 1;

    const uint32_t ex = FUN_00419a90_Exists(h2::gp(0x006A8C60), name, 0);
    if ((uint8_t)ex == 0) return ex & 0xFFFFFF00u;
    const uint32_t size = h2::vcall<uint32_t>(h2::gp(0x006A8C60), 12, name, 0u);
    uint8_t* const buf = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::callCdecl<uint32_t>(0x004DFA10, size + 1)));
    h2::vcall<uint32_t>(h2::gp(0x006A8C60), 23, name, buf, size, 0u, 0u);
    *reinterpret_cast<volatile uint8_t*>(reinterpret_cast<uintptr_t>(buf) + size) = 0;   // also when the allocator returned 0: the original stores to [size]
    const uint32_t h = h2::vcall<uint32_t>(h2::gp(0x006A8C60), 5, name);

    uint8_t f[0x1B0];                                 // the original's frame, offsets from ESP after `push edi`
    void* const dev = h2::rdp(self, 0x170C);
    h2::wr<uint32_t>(f, 0x68, 0);
    h2::vcall<uint32_t>(dev, 159, f + 0x68);
    h2::wr<uint32_t>(f, 0x24, 0);
    h2::vcall<uint32_t>(dev, 161, 7u, f + 0x24);
    const uint8_t windowWritten = h2::rd<uint8_t>(self, 0x57);
    Sprintf_19a90(f + 0x94, 0x00684438, h2::rd<uint32_t>(self, 0x64), h2::rd<uint32_t>(self, 0x68));   // "%dx%d"
    Sprintf_19a90(f + 0x88, 0x00684434, h2::rd<uint32_t>(self, 0x74));                                // "%d"
    Sprintf_19a90(f + 0x7C, 0x00684434, h2::rd<uint32_t>(self, 0x8C));
    Sprintf_19a90(f + 0x70, 0x00684434, h2::rd<uint32_t>(self, 0x90));
    Sprintf_19a90(f + 0xA4, 0x00684434, h2::rd<uint32_t>(self, 0x94));

    // key table: 7 packed records {written, key, value} at f+0x28, stride 9
    struct Key { uint8_t written; uintptr_t key, value; };
    const Key init[7] = {
        {windowWritten, 0x0068421C, 0},                                                         // "Window"
        {0, 0x006842F0, (uintptr_t)(f + 0x94)},                                                 // "Resolution"
        {0, 0x00684390, h2::rd<uint32_t>(h2::rdp(self, 0x18A0), 4)},                            // "DrawDll"
        {0, 0x006843C8, (uintptr_t)(f + 0x88)},                                                 // "ColorDepth"
        {0, 0x006842BC, (uintptr_t)(f + 0x7C)},                                                 // "ShadowDetail"
        {0, 0x00684278, (uintptr_t)(f + 0x70)},                                                 // "TextureResolution"
        {0, 0, 0},
    };
    for (int i = 0; i < 7; ++i) {
        h2::wr<uint8_t>(f, 0x28 + 9 * i, init[i].written);
        h2::wr<uint32_t>(f, 0x29 + 9 * i, (uint32_t)init[i].key);
        h2::wr<uint32_t>(f, 0x2D + 9 * i, (uint32_t)init[i].value);
    }
    uint8_t* const line = f + 0xB0;                   // the output line buffer (0x100 bytes)
    auto emit = [&](uint8_t* rec) {                   // "%s %s\r\n" / "%s\r\n" for one key record, then fs->vf14(h, line, len)
        const uint32_t key = h2::rd<uint32_t>(rec, 1), value = h2::rd<uint32_t>(rec, 5);
        const uint32_t n = value ? Sprintf_19a90(line, 0x00680EF0, key, value) : Sprintf_19a90(line, 0x00680EE8, key);
        h2::vcall<uint32_t>(h2::gp(0x006A8C60), 14, h, line, n);
    };

    if (buf != nullptr) {
        const char* cur = reinterpret_cast<const char*>(buf);
        while (*cur != 0) {
            const char* next = reinterpret_cast<const char*>(static_cast<uintptr_t>(h2::callCdecl<uint32_t>(0x005A0ED0, cur, 10)));
            if (next == nullptr) next = reinterpret_cast<const char*>(static_cast<uintptr_t>(h2::callCdecl<uint32_t>(0x005A0ED0, cur, 13)));
            if (next != nullptr) ++next;
            else next = cur + std::strlen(cur);
            bool matched = false;
            uint8_t* rec = nullptr;
            if (h2::rd<uint32_t>(f, 0x29) != 0) {
                for (uint32_t i = 0; h2::rd<uint32_t>(f, 0x29 + 9 * i) != 0; ++i) {
                    const char* key = reinterpret_cast<const char*>(static_cast<uintptr_t>(h2::rd<uint32_t>(f, 0x29 + 9 * i)));
                    if (h2::callCdecl<int>(0x00619100, cur, key, (uint32_t)std::strlen(key)) == 0) {
                        matched = true;
                        if (h2::rd<uint8_t>(f, 0x28 + 9 * i) == 0) { rec = f + 0x28 + 9 * i; break; }
                    }
                }
            }
            if (rec != nullptr) {
                h2::wr<uint8_t>(rec, 0, 1);
                emit(rec);
            } else if (!matched) {
                h2::vcall<uint32_t>(h2::gp(0x006A8C60), 14, h, cur, (uint32_t)(next - cur));
            }
            cur = next;
        }
    }
    if (h2::rd<uint32_t>(f, 0x29) != 0) {
        for (uint8_t* rec = f + 0x28; h2::rd<uint32_t>(rec, 1) != 0; rec += 9) {
            if (h2::rd<uint8_t>(rec, 0) != 0) continue;
            h2::wr<uint8_t>(rec, 0, 1);
            emit(rec);
        }
    }
    h2::vcall<uint32_t>(h2::gp(0x006A8C60), 7, h);
    FUN_00419a90_freeTgt = (uint32_t)h2::resolveCall(0x004029D0);
    return (FUN_00419a90_Free(buf) & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
