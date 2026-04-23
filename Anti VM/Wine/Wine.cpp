#include "Wine.h"
#include "../../Shared/Util/Utils.h"
#include "../../Shared/Encryption/encrypt.h"
#include <vector>
BOOL wine_exports()
{
    HMODULE hKernel32;

    hKernel32 = GetModuleHandle(encrypt(L"kernel32.dll").c_str());
    if (hKernel32 == NULL) {
		//GetModuleHandle error
        return FALSE;
    }

    if (GetProcAddress(hKernel32, "wine_get_unix_file_name") == NULL)
        return FALSE;
    else
        return TRUE;
}


bool wine_reg_keys()
{
	std::vector<std::wstring> szKeys = {
		encrypt(L"SOFTWARE\\Wine")  
	};

	WORD dwlength = (WORD)szKeys.size();

	for (int i = 0; i < dwlength; i++)
	{
		if (Is_RegKeyExists(HKEY_CURRENT_USER, const_cast<TCHAR*>(szKeys[i].c_str())))  
			return true;
	}
	return false;
}

