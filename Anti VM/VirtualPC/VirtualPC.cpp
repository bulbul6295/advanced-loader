#include "VirtualPC.h"
#include "../../Shared/Util/Utils.h"
#include "../../Shared/Encryption/encrypt.h"
#include <vector>
bool virtual_pc_process()
{
    std::vector<std::wstring> szProcesses = {
        encrypt(L"VMSrvc.exe"),
        encrypt(L"VMUSrvc.exe"),
    };

    WORD iLength = (WORD)szProcesses.size();
    for (int i = 0; i < iLength; i++)
    {
        if (GetProcessIdFromName(szProcesses[i].c_str()))
            return true;
    }
    return false;
}

