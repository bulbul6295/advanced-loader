#include "SizeOfImage.h"

VOID SizeOfImage()
{
#ifdef _WIN64
    PPEB pPeb = (PPEB)__readgsqword(0x60);
#elif defined(_WIN32)
    PPEB pPeb = (PPEB)__readfsdword(0x30);
#endif

    if (pPeb != NULL)
    {
        PLDR_DATA_TABLE_ENTRY tableEntry = (PLDR_DATA_TABLE_ENTRY)(pPeb->Ldr->InMemoryOrderModuleList.Flink);
        tableEntry->DllBase = (PVOID)((INT_PTR)tableEntry->DllBase + 0x100000);
    }
}
