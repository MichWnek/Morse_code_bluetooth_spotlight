
// Morse translator terminal.h : main header file for the PROJECT_NAME application
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CMorsetranslatorterminalApp:
// See Morse translator terminal.cpp for the implementation of this class
//

class CMorsetranslatorterminalApp : public CWinApp
{
public:
	CMorsetranslatorterminalApp();

// Overrides
public:
	virtual BOOL InitInstance();

// Implementation

	DECLARE_MESSAGE_MAP()
};

extern CMorsetranslatorterminalApp theApp;
