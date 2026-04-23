#include "NtYieldExecution.h"

#include <Windows.h>
#include <string>
#include "../../Shared/Encryption/encrypt.h"

BOOL NtYieldExecutionAPI()
{
    typedef NTSTATUS(WINAPI* pNtYieldExecution)();

    pNtYieldExecution NtYieldExecution = NULL;

    HMODULE hNtdll;
    INT iDebugged = 0;

    std::string encryptedLibName = encrypt("ntdll.dll");
    hNtdll = LoadLibraryA(encryptedLibName.c_str());

    if (hNtdll == NULL)
        return FALSE;

    std::string encryptedProcName = encrypt("NtYieldExecution");
    NtYieldExecution = (pNtYieldExecution)GetProcAddress(hNtdll, encryptedProcName.c_str());
    if (NtYieldExecution == NULL)
        return FALSE;

    for (int i = 0; i < 0x20; i++)
    {
        Sleep(0xf);
        if (NtYieldExecution() != STATUS_NO_YIELD_PERFORMED)
            iDebugged++;
    }

    return iDebugged > 3;
}
