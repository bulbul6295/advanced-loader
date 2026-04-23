#include "Xen.h"
#include "../../Shared/Util/Utils.h"
#include "../../Shared/Encryption/encrypt.h"
#include <vector>
bool xen_process()
{
	std::vector<std::wstring> szProcesses = {
		encrypt(L"xenservice.exe"),  
	};

	WORD iLength = (WORD)szProcesses.size();
	for (int i = 0; i < iLength; i++)
	{
		if (GetProcessIdFromName(szProcesses[i].c_str())) 
			return true;
	}
	return false;
}

