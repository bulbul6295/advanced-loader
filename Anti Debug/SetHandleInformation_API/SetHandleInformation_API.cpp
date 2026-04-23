#include "SetHandleInformation_API.h"
#include "../../Shared/Encryption/encrypt.h"

BOOL CloseProtectedHandle(HANDLE hMutex)
{
    __try {
        CloseHandle(hMutex);
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {
        return TRUE;
    }

    return FALSE;
}

BOOL SetHandleInformation_ProtectedHandle()
{
    HANDLE hMutex;

    std::string encryptedMutexName = encrypt("xhBwPrEVd1ky55Ld");
    std::wstring wEncryptedMutexName = stringToWstring(encryptedMutexName);

    hMutex = CreateMutexW(NULL, FALSE, wEncryptedMutexName.c_str());

    if (hMutex == NULL)
    {
        return FALSE;
    }

    if (!SetHandleInformation(hMutex, HANDLE_FLAG_PROTECT_FROM_CLOSE, HANDLE_FLAG_PROTECT_FROM_CLOSE))
    {
        CloseHandle(hMutex);
        return FALSE;
    }

    return CloseProtectedHandle(hMutex);
}


