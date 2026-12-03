#pragma once

#include <exdisp.h>
#include <shlobj.h>
#include <shlwapi.h>
#pragma comment(lib, "shlwapi.lib")

class COMManager
{
	DECLARE_SINGLE(COMManager);
public:
	void Init();
	void Release();
private:

};

