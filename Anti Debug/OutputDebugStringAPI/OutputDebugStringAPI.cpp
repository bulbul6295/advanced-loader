#include "OutputDebugStringAPI.h"
#include "../../Shared/Util/VersionHelpers.h"
#include <windows.h>
#include <string>
#include "../../Shared/Encryption/encrypt.h"

BOOL OutputDebugStringAPI()
{
    BOOL IsDbgPresent = FALSE;
    DWORD Val = 0x29A;

    if (IsWindowsXPOr2k())
    {
        SetLastError(Val);

        std::string encryptedString = encrypt("random");
        OutputDebugStringA(encryptedString.c_str());

        if (GetLastError() == Val)
            IsDbgPresent = TRUE;
    }

    return IsDbgPresent;
}
