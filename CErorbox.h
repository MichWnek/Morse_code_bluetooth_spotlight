#pragma once


// CErorbox dialog

class CErorbox : public CDialogEx
{
	DECLARE_DYNAMIC(CErorbox)

public:
	CErorbox(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CErorbox();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ERRORBOX };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	
};
