
// Morse translator terminalDlg.h : header file
//

#pragma once

#include "Do_Bth_Stuff.h"

// CMorsetranslatorterminalDlg dialog
class CMorsetranslatorterminalDlg : public CDialogEx
{
// Construction
public:
	CMorsetranslatorterminalDlg(CWnd* pParent = nullptr);	// standard constructor

// Dialog Data

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MORSETRANSLATORTERMINAL_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	CDo_Bth_Stuff DoingBthStuff;
	CDialog* pErrorbox;

	afx_msg void OnSend();
	
	~CMorsetranslatorterminalDlg();
	CEdit input_box;
	afx_msg void OnCbnSelchangeCombo1();
	CComboBox Device_list;
	afx_msg void OnReset();
};
