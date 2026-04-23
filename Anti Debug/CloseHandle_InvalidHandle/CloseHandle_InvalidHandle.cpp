#include <Windows.h>
#include <tchar.h>
#include "../../Shared/Encryption/encrypt.h"
#include <string>

BOOL CallNtCloseWithInvalidHandle(const char* libName, const char* procName)
{
    typedef NTSTATUS(WINAPI* pNtClose)(HANDLE);
    pNtClose NtClose_ = NULL;

    HMODULE hNtdll = LoadLibraryA(libName);
    if (hNtdll == NULL)
        return FALSE;

    NtClose_ = (pNtClose)GetProcAddress(hNtdll, procName);
    if (NtClose_ == NULL)
        return FALSE;

    __try {
        NtClose_((HANDLE)(ULONG_PTR)0x99999999);
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {
        return TRUE;
    }

    return FALSE;
}

BOOL NtClose_InvalideHandle()
{
    std::string encryptedLibName = encrypt("ntdll.dll");
    std::string encryptedProcName = encrypt("NtClose");

    const char* libName = encryptedLibName.c_str();
    const char* procName = encryptedProcName.c_str();

    return CallNtCloseWithInvalidHandle(libName, procName);
}

BOOL CloseHandle_InvalideHandle()
{
	__try {
		CloseHandle((HANDLE)(ULONG_PTR)0x99999999);
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return TRUE;
	}

	if (NtClose_InvalideHandle())
		return TRUE;
	else
		return FALSE;
}
