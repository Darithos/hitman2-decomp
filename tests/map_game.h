// Shared by the function lab (fnlab.dll) and the hook self-test (hooktest.dll): copy the pristine exe's headers and sections over the
// address range that fnlab_host reserved (see fnlab_host.cpp). The exe's imports stay unresolved and nothing in it is executed.
#pragma once
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

inline bool MapGame(const char* path) {
    FILE* f = fopen(path, "rb");
    if (!f) { puts("cannot open exe"); return false; }
    fseek(f, 0, SEEK_END); const long fsize = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t* file = (uint8_t*)malloc(fsize);
    if (fread(file, 1, fsize, f) != (size_t)fsize) { puts("read failed"); return false; }
    fclose(f);
    auto dos = (IMAGE_DOS_HEADER*)file;
    auto nt = (IMAGE_NT_HEADERS32*)(file + dos->e_lfanew);
    uint8_t* base = (uint8_t*)(uintptr_t)nt->OptionalHeader.ImageBase;
    MEMORY_BASIC_INFORMATION mbi{};
    VirtualQuery(base, &mbi, sizeof mbi);
    DWORD old;
    if (!VirtualProtect(base, nt->OptionalHeader.SizeOfImage, PAGE_EXECUTE_READWRITE, &old)) {
        printf("VirtualProtect on the stub range failed (%lu): is fnlab_host linked at 00400000 with a 0x2D8000 .lab section?\n", GetLastError());
        return false;
    }
    puts("lab: protect ok, zeroing");
    memset(base, 0, nt->OptionalHeader.SizeOfImage);
    puts("lab: zeroed");
    memcpy(base, file, nt->OptionalHeader.SizeOfHeaders);
    auto sec = IMAGE_FIRST_SECTION(nt);
    for (int i = 0; i < nt->FileHeader.NumberOfSections; ++i)
        memcpy(base + sec[i].VirtualAddress, file + sec[i].PointerToRawData, sec[i].SizeOfRawData);
    const unsigned long imageSize = (unsigned long)nt->OptionalHeader.SizeOfImage;
    free(file);                                   // `nt` points into `file`: do not touch it after this
    printf("game image copied over %p, %lu bytes (nothing executed)\n", (void*)base, imageSize);
    return true;
}
