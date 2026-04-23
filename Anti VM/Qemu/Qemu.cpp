#include "Qemu.h"
#include "../../Shared/Util/Utils.h"
#include "../../Shared/Encryption/encrypt.h"
#include <vector>
#include <array>

bool qemu_reg_key_value()
{
    std::vector<std::array<std::wstring, 3>> szEntries = {
        { encrypt(L"HARDWARE\\DEVICEMAP\\Scsi\\Scsi Port 0\\Scsi Bus 0\\Target Id 0\\Logical Unit Id 0"), encrypt(L"Identifier"), encrypt(L"QEMU") },
        { encrypt(L"HARDWARE\\Description\\System"), encrypt(L"SystemBiosVersion"), encrypt(L"QEMU") },
    };

    WORD dwLength = (WORD)szEntries.size();


#ifdef UNICODE
#define TCHAR_CAST(x) (const_cast<TCHAR*>(x.c_str()))
#else
#define TCHAR_CAST(x) (const_cast<TCHAR*>(x.c_str()))
#endif

    for (int i = 0; i < dwLength; i++)
    {
        if (Is_RegKeyValueExists(HKEY_LOCAL_MACHINE, const_cast<TCHAR*>(szEntries[i][0].c_str()), const_cast<TCHAR*>(szEntries[i][1].c_str()), const_cast<TCHAR*>(szEntries[i][2].c_str())))
            return true;
    }
    return false;
}
