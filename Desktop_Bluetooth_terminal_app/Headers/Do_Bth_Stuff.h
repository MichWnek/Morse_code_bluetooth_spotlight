// This file contains code derived from Microsoft Sample Code.
// Original license terms and copyright notice are preserved in 
// THIRD-PARTY-NOTICES.txt at the root of this repository.
#pragma once
// {B62C4E8D-62CC-404b-BBBF-BF3E3BBB1374}
//DEFINE_GUID(g_guidServiceClass, 0xb62c4e8d, 0x62cc, 0x404b, 0xbb, 0xbf, 0xbf, 0x3e, 0x3b, 0xbb, 0x13, 0x74);
DEFINE_GUID(g_guidServiceClass, 0x00001101, 0x0000, 0x1000, 0x80, 0x00, 0x00, 0x80, 0x5F, 0x9B, 0x34, 0xFB);

//#define CXN_TEST_DATA_STRING              (L"~!@#$%^&*()-_=+?<>1234567890abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ")
//#define CXN_TRANSFER_DATA_LENGTH          (sizeof(CXN_TEST_DATA_STRING))


#define CXN_BDADDR_STR_LEN                17   // 6 two-digit hex values plus 5 colons
#define CXN_MAX_INQUIRY_RETRY             3
#define CXN_DELAY_NEXT_INQUIRY            15
#define CXN_SUCCESS                       0
#define CXN_ERROR                         1
#define CXN_DEFAULT_LISTEN_BACKLOG        4
#include "Necessary_conversions.h"

class CDo_Bth_Stuff
{
private:
	wchar_t g_szRemoteName[BTH_MAX_NAME_SIZE + 1]; //= { 0 };  // 1 extra for trailing NULL character
	wchar_t g_szRemoteAddr[CXN_BDADDR_STR_LEN + 1]; //= { 0 }; // 1 extra for trailing NULL character
	int  g_ulMaxCxnCycles; //= 1;

	ULONG ulRetCode; //= CXN_SUCCESS;
	int iCxnCount; //= 0;
	SOCKET LocalSocket; //= INVALID_SOCKET;
	SOCKADDR_BTH SockAddrBthServer;
	

	ULONG NameToBthAddr(_In_ const LPWSTR pszRemoteName, _Out_ PSOCKADDR_BTH pRemoteBthAddr);
	ULONG RunClientMode(_In_ SOCKADDR_BTH ululRemoteBthAddr, _In_ int iMaxCxnCycles = 1);
	Necessary_conversions Convert;
	bool Connected;
public:
	CDo_Bth_Stuff();
	int GetDeviceList(std::vector<CString>*);
	int _cdecl Connect(CString device_name);
	int _cdecl Sendover(std::string totranslate);
	int Disconnect();
	~CDo_Bth_Stuff();
};

