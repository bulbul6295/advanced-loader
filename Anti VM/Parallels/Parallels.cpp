#include "Parallels.h"
#include "../../Shared/Util/Utils.h"
#include "../../Shared/Encryption/encrypt.h"
#include <vector>

bool parallels_process()
{
    std::vector<std::wstring> szProcesses = {
        encrypt(L"prl_cc.exe"),
        encrypt(L"prl_tools.exe"),
    };

    WORD iLength = (WORD)szProcesses.size();
    for (int i = 0; i < iLength; i++)
    {
        if (GetProcessIdFromName(szProcesses[i].c_str())) 
            return true;
    }
    return false;
}

