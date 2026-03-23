// This file contains code derived from Microsoft Sample Code.
// Original license terms and copyright notice are preserved in 
// THIRD-PARTY-NOTICES.txt at the root of this repository.
#include "pch.h"
#include "Do_Bth_Stuff.h"

int _cdecl CDo_Bth_Stuff::Connect(CString device_name)
{
	SOCKADDR_BTH RemoteBthAddr = { 0 };

	


    if ((CXN_SUCCESS == ulRetCode)&&(Connected == FALSE)) {

        //
        // Note, this app "prefers" the name if provided, but it is app-specific
        // Other applications may provide more generic treatment.
        //
        if (L'\0' == g_szRemoteName[0]) {
            //
            // Get address from the name of the remote device and run the application
            // in client mode
            //
            ulRetCode = NameToBthAddr(CT2W(device_name), &RemoteBthAddr);
            if (CXN_SUCCESS != ulRetCode) {
                OutputDebugString((CString)"-FATAL- | Unable to get address of the remote radio having name %s\n");
                OutputDebugString(g_szRemoteName);
            }

            if (CXN_SUCCESS == ulRetCode) {
                ulRetCode = RunClientMode(RemoteBthAddr, g_ulMaxCxnCycles);
                if (ulRetCode != CXN_SUCCESS) {
                    return 1;
                }
                else {
                    Connected = TRUE;
                }
            }

        }
        else if (L'\0' != g_szRemoteAddr[0]) {

            //
            // Get address from formated address-string of the remote device and
            // run the application in client mode
            //
            int iAddrLen = sizeof(RemoteBthAddr);
            ulRetCode = WSAStringToAddressW(g_szRemoteAddr,
                AF_BTH,
                NULL,
                (LPSOCKADDR)&RemoteBthAddr,
                &iAddrLen);
            if (CXN_SUCCESS != ulRetCode) {
                OutputDebugString((CString)"-FATAL- | Unable to get address of the remote radio having formated address-string %s\n");
                OutputDebugString(g_szRemoteAddr);
                return 1;
            }

            if (CXN_SUCCESS == ulRetCode) {
                ulRetCode = RunClientMode(RemoteBthAddr, g_ulMaxCxnCycles);
                Connected = TRUE;
            }

        }
    }
    else {
        return 1;
    }

    return(int)ulRetCode;
}

ULONG CDo_Bth_Stuff::NameToBthAddr(_In_ const LPWSTR pszRemoteName, _Out_ PSOCKADDR_BTH pRemoteBtAddr)
{
    INT             iResult = CXN_SUCCESS;
    BOOL            bContinueLookup = FALSE, bRemoteDeviceFound = FALSE;
    ULONG           ulFlags = 0, ulPQSSize = sizeof(WSAQUERYSET);
    HANDLE          hLookup = NULL;
    PWSAQUERYSET    pWSAQuerySet = NULL;



    ZeroMemory(pRemoteBtAddr, sizeof(*pRemoteBtAddr));

    pWSAQuerySet = (PWSAQUERYSET)HeapAlloc(GetProcessHeap(),
        HEAP_ZERO_MEMORY,
        ulPQSSize);
    if (NULL == pWSAQuerySet) {
        iResult = STATUS_NO_MEMORY;
        wprintf(L"!ERROR! | Unable to allocate memory for WSAQUERYSET\n");
    }

    //
    // Search for the device with the correct name
    //
    if (CXN_SUCCESS == iResult) {

        for (INT iRetryCount = 0;
            !bRemoteDeviceFound && (iRetryCount < CXN_MAX_INQUIRY_RETRY);
            iRetryCount++) {
            //
            // WSALookupService is used for both service search and device inquiry
            // LUP_CONTAINERS is the flag which signals that we're doing a device inquiry.
            //
            ulFlags = LUP_CONTAINERS;

            //
            // Friendly device name (if available) will be returned in lpszServiceInstanceName
            //
            ulFlags |= LUP_RETURN_NAME;

            //
            // BTH_ADDR will be returned in lpcsaBuffer member of WSAQUERYSET
            //
            ulFlags |= LUP_RETURN_ADDR;

            if (0 == iRetryCount) {
                wprintf(L"*INFO* | Inquiring device from cache...\n");
            }
            else {
                //
                // Flush the device cache for all inquiries, except for the first inquiry
                //
                // By setting LUP_FLUSHCACHE flag, we're asking the lookup service to do
                // a fresh lookup instead of pulling the information from device cache.
                //
                ulFlags |= LUP_FLUSHCACHE;

                //
                // Pause for some time before all the inquiries after the first inquiry
                //
                // Remote Name requests will arrive after device inquiry has
                // completed.  Without a window to receive IN_RANGE notifications,
                // we don't have a direct mechanism to determine when remote
                // name requests have completed.
                //
                wprintf(L"*INFO* | Unable to find device.  Waiting for %d seconds before re-inquiry...\n", CXN_DELAY_NEXT_INQUIRY);
                Sleep(CXN_DELAY_NEXT_INQUIRY * 1000);

                wprintf(L"*INFO* | Inquiring device ...\n");
            }

            //
            // Start the lookup service
            //
            iResult = CXN_SUCCESS;
            hLookup = 0;
            bContinueLookup = FALSE;
            ZeroMemory(pWSAQuerySet, ulPQSSize);
            pWSAQuerySet->dwNameSpace = NS_BTH;
            pWSAQuerySet->dwSize = sizeof(WSAQUERYSET);
            iResult = WSALookupServiceBegin(pWSAQuerySet, ulFlags, &hLookup);

            //
            // Even if we have an error, we want to continue until we
            // reach the CXN_MAX_INQUIRY_RETRY
            //
            if ((NO_ERROR == iResult) && (NULL != hLookup)) {
                bContinueLookup = TRUE;
            }
            else if (0 < iRetryCount) {
                wprintf(L"=CRITICAL= | WSALookupServiceBegin() failed with error code %d, WSAGetLastError = %d\n", iResult, WSAGetLastError());
                break;
            }

            while (bContinueLookup) {
                //
                // Get information about next bluetooth device
                //
                // Note you may pass the same WSAQUERYSET from LookupBegin
                // as long as you don't need to modify any of the pointer
                // members of the structure, etc.
                //
                // ZeroMemory(pWSAQuerySet, ulPQSSize);
                // pWSAQuerySet->dwNameSpace = NS_BTH;
                // pWSAQuerySet->dwSize = sizeof(WSAQUERYSET);
                if (NO_ERROR == WSALookupServiceNext(hLookup,
                    ulFlags,
                    &ulPQSSize,
                    pWSAQuerySet)) {

                    //
                    // Compare the name to see if this is the device we are looking for.
                    //
                    if ((pWSAQuerySet->lpszServiceInstanceName != NULL) &&
                        (CXN_SUCCESS == _wcsicmp(pWSAQuerySet->lpszServiceInstanceName, pszRemoteName))) {
                        //
                        // Found a remote bluetooth device with matching name.
                        // Get the address of the device and exit the lookup.
                        //
                        CopyMemory(pRemoteBtAddr,
                            (PSOCKADDR_BTH)pWSAQuerySet->lpcsaBuffer->RemoteAddr.lpSockaddr,
                            sizeof(*pRemoteBtAddr));
                        bRemoteDeviceFound = TRUE;
                        bContinueLookup = FALSE;
                    }
                }
                else {
                    iResult = WSAGetLastError();
                    if (WSA_E_NO_MORE == iResult) { //No more data
                        //
                        // No more devices found.  Exit the lookup.
                        //
                        bContinueLookup = FALSE;
                    }
                    else if (WSAEFAULT == iResult) {
                        //
                        // The buffer for QUERYSET was insufficient.
                        // In such case 3rd parameter "ulPQSSize" of function "WSALookupServiceNext()" receives
                        // the required size.  So we can use this parameter to reallocate memory for QUERYSET.
                        //
                        HeapFree(GetProcessHeap(), 0, pWSAQuerySet);
                        pWSAQuerySet = (PWSAQUERYSET)HeapAlloc(GetProcessHeap(),
                            HEAP_ZERO_MEMORY,
                            ulPQSSize);
                        if (NULL == pWSAQuerySet) {
                            wprintf(L"!ERROR! | Unable to allocate memory for WSAQERYSET\n");
                            iResult = STATUS_NO_MEMORY;
                            bContinueLookup = FALSE;
                        }
                    }
                    else {
                        wprintf(L"=CRITICAL= | WSALookupServiceNext() failed with error code %d\n", iResult);
                        bContinueLookup = FALSE;
                    }
                }
            }

            //
            // End the lookup service
            //
            WSALookupServiceEnd(hLookup);

            if (STATUS_NO_MEMORY == iResult) {
                break;
            }
        }
    }

    if (NULL != pWSAQuerySet) {
        HeapFree(GetProcessHeap(), 0, pWSAQuerySet);
        pWSAQuerySet = NULL;
    }

    if (bRemoteDeviceFound) {
        iResult = CXN_SUCCESS;
    }
    else {
        iResult = CXN_ERROR;
    }

    return iResult;
}

 int CDo_Bth_Stuff::GetDeviceList(std::vector<CString>* device_list)
{
    PWSAQUERYSET SearchFilters = NULL;
    ULONG Flags = 0, Size = sizeof(WSAQUERYSET);
    HANDLE hlookup = NULL;
    BOOL ContinueLookup = FALSE;
    INT Result = CXN_SUCCESS;
    BOOL Allgood = FALSE;
    ULONG       ulRetCode = CXN_SUCCESS;
    WSADATA     WSAData = { 0 };

    if (CXN_SUCCESS == ulRetCode) {
        ulRetCode = WSAStartup(MAKEWORD(2, 2), &WSAData);
        if (CXN_SUCCESS != ulRetCode) {
            OutputDebugString((CString)"-FATAL- | Unable to initialize Winsock version 2.2\n");
            return 1;
        }
    }
    
    SearchFilters = (PWSAQUERYSET)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, Size);

    if (NULL == SearchFilters) {
        wprintf(L"!ERROR! | Unable to allocate memory for WSAQUERYSET\n");
        return 1;
    }

    for (INT RetryCount = 0; !Allgood&&(RetryCount < CXN_MAX_INQUIRY_RETRY);
        RetryCount++) {

        Flags = LUP_CONTAINERS;
        Flags |= LUP_RETURN_NAME;
        Flags |= LUP_RETURN_ADDR;

        if (0 == RetryCount) {
            wprintf(L"*INFO* | Inquiring device from cache...\n");
        }
        else {
            Flags |= LUP_FLUSHCACHE;

            wprintf(L"*INFO* | Unable to find device.  Waiting for %d seconds before re-inquiry...\n", CXN_DELAY_NEXT_INQUIRY);
            Sleep(CXN_DELAY_NEXT_INQUIRY * 1000);

            wprintf(L"*INFO* | Inquiring device ...\n");
        }
        
        hlookup = 0;
        ZeroMemory(SearchFilters, Size);
        ContinueLookup = TRUE;
        SearchFilters->dwNameSpace = NS_BTH;
        SearchFilters->dwSize = Size;

        Result = WSALookupServiceBegin(SearchFilters, Flags, &hlookup);
        Result = WSAGetLastError();

        if (Result != 0) {
            OutputDebugString(_T("WSALookupServiceBegin failed"));
            return 1;
        }
        

        while (ContinueLookup) {
            if (NO_ERROR == WSALookupServiceNext(hlookup, Flags, &Size, SearchFilters)) {
                device_list->push_back(SearchFilters->lpszServiceInstanceName);
                Allgood = TRUE;
            }
            else {
                Result = WSAGetLastError();
                if (WSA_E_NO_MORE == Result) { //No more data
                        //
                        // No more devices found.  Exit the lookup.
                        //
                    ContinueLookup = FALSE;
                }
                else if (WSAEFAULT == Result) {
                    //
                    // The buffer for QUERYSET was insufficient.
                    // In such case 3rd parameter "ulPQSSize" of function "WSALookupServiceNext()" receives
                    // the required size.  So we can use this parameter to reallocate memory for QUERYSET.
                    //
                    HeapFree(GetProcessHeap(), 0, SearchFilters);
                    SearchFilters = (PWSAQUERYSET)HeapAlloc(GetProcessHeap(),
                        HEAP_ZERO_MEMORY,
                        Size);
                    if (NULL == SearchFilters) {
                        OutputDebugString(L"!ERROR! | Unable to allocate memory for WSAQERYSET\n");
                        Result = STATUS_NO_MEMORY;
                        ContinueLookup = FALSE;
                    }
                }
                else {
                    OutputDebugString(L"=CRITICAL= | WSALookupServiceNext() failed with error code %d\n");
                    ContinueLookup = FALSE;
                }

            }
        }
        WSALookupServiceEnd(hlookup);

        if (STATUS_NO_MEMORY == Result) {
            break;
        }

        if (NULL != SearchFilters) {
            HeapFree(GetProcessHeap(), 0, SearchFilters);
            SearchFilters = NULL;
        }

        if (Allgood) {
            Result = CXN_SUCCESS;
        }
        else {
            Result = CXN_ERROR;
        }
    }
    return Result;
}

ULONG CDo_Bth_Stuff::RunClientMode(_In_ SOCKADDR_BTH RemoteAddr, _In_ int iMaxCxnCycles)
{
    SockAddrBthServer = RemoteAddr;

    if (CXN_SUCCESS == ulRetCode) {
        //
        // Setting address family to AF_BTH indicates winsock2 to use Bluetooth sockets
        // Port should be set to 0 if ServiceClassId is spesified.
        //
        SockAddrBthServer.addressFamily = AF_BTH;
        SockAddrBthServer.serviceClassId = g_guidServiceClass;
        SockAddrBthServer.port = 0;
    }

    if (CXN_SUCCESS == ulRetCode) {
        //
        // Run the connection/data-transfer for user specified number of cycles
        //
        for (iCxnCount = 0;
            (0 == ulRetCode) && (iCxnCount < iMaxCxnCycles || iMaxCxnCycles == 0);
            iCxnCount++) {

            OutputDebugString((CString)"\n");

            //
            // Open a bluetooth socket using RFCOMM protocol
            //
            LocalSocket = socket(AF_BTH, SOCK_STREAM, BTHPROTO_RFCOMM);
            if (INVALID_SOCKET == LocalSocket) {
                OutputDebugString((CString)"=CRITICAL= | socket() call failed. WSAGetLastError = [%d]\n");
                OutputDebugString(Convert.convertion(WSAGetLastError()));
                ulRetCode = CXN_ERROR;
                return 1;
            }

            //bind(LocalSocket,(SOCKADDR*)&SockAddrBthServer,sizeof(SockAddrBthServer));
            //
            // Connect the socket (pSocket) to a given remote socket represented by address (pServerAddr)
            //
            if (SOCKET_ERROR == connect(LocalSocket,
                (SOCKADDR*)&SockAddrBthServer,
                sizeof(SOCKADDR_BTH))) {
                OutputDebugString((CString)"=CRITICAL= | connect() call failed. WSAGetLastError = [%d]");// zwraca system error 122!!!!
                int err = WSAGetLastError();
                OutputDebugString(Convert.convertion(WSAGetLastError()));
                ulRetCode = CXN_ERROR;
                return 1;
            }
        }
    }
	return 0;
}



int CDo_Bth_Stuff::Disconnect()
{
    //
    // Close the socket
    //
    if (SOCKET_ERROR == closesocket(LocalSocket)) {
        OutputDebugString((CString)"=CRITICAL= | closesocket() call failed w/socket = [0x%I64X]. WSAGetLastError=[%d]\n");
        //OutputDebugString((LPCWSTR)LocalSocket);
        OutputDebugString(Convert.convertion(WSAGetLastError()));
        ulRetCode = CXN_ERROR;
        return 0;
    }
    else {
        Connected = FALSE;
    }

    LocalSocket = INVALID_SOCKET;
    return 1;
}

CDo_Bth_Stuff::CDo_Bth_Stuff()
{
    g_szRemoteName[BTH_MAX_NAME_SIZE ] = { 0 };  // 1 extra for trailing NULL character
    g_szRemoteAddr[CXN_BDADDR_STR_LEN] = { 0 }; // 1 extra for trailing NULL character
    g_ulMaxCxnCycles = 1;

    ulRetCode = CXN_SUCCESS;
    iCxnCount = 0;
    LocalSocket = INVALID_SOCKET;
    ulRetCode = CXN_SUCCESS;
    Connected = FALSE;
}

int CDo_Bth_Stuff::Sendover(std::string totranslate)
{
    //
    // send() call indicates winsock2 to send the given data
    // of a specified length over a given connection.
    //
    if (Connected == TRUE) {
        OutputDebugString((CString)"*INFO* | Sending following data string:");
        OutputDebugString(Convert.convertion(totranslate));
        OutputDebugString((CString)"size:");
        OutputDebugString(Convert.convertion(totranslate.size()));
        OutputDebugString((CString)"\n");
        if (SOCKET_ERROR == send(LocalSocket,
            totranslate.c_str(), totranslate.size(), 0)) {
            OutputDebugString((CString)"=CRITICAL= | send() call failed w/socket = [0x%I64X], szData = [%p], dataLen = [%I64u]. WSAGetLastError=[%d]\n");
            //OutputDebugString((LPCWSTR)LocalSocket);
            OutputDebugString(Convert.convertion(totranslate));
            OutputDebugString(Convert.convertion(WSAGetLastError()));
            ulRetCode = CXN_ERROR;
            return 1;
        }
    }
    else {
        return 1;
    }
    
    return 0;
}


CDo_Bth_Stuff::~CDo_Bth_Stuff()
{
}
