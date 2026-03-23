
// Morse translator terminalDlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "Morse translator terminal.h"
#include "Morse translator terminalDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CMorsetranslatorterminalDlg dialog


CMorsetranslatorterminalDlg::CMorsetranslatorterminalDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MORSETRANSLATORTERMINAL_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	pErrorbox = NULL;
}

void CMorsetranslatorterminalDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT1, input_box);
	DDX_Control(pDX, IDC_COMBO1, Device_list);
}

BEGIN_MESSAGE_MAP(CMorsetranslatorterminalDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON1, &CMorsetranslatorterminalDlg::OnSend)
	ON_CBN_SELCHANGE(IDC_COMBO1, &CMorsetranslatorterminalDlg::OnCbnSelchangeCombo1)
	ON_BN_CLICKED(IDC_BUTTON2, &CMorsetranslatorterminalDlg::OnReset)
END_MESSAGE_MAP()


// CMorsetranslatorterminalDlg message handlers

BOOL CMorsetranslatorterminalDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here
	std::vector<CString> device_list;
	CFont ErrorFont;
	ErrorFont.CreateFont(200, 0, 900, 900, FW_DONTCARE, FALSE, FALSE, TRUE, 
		ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, _T(""));
	pErrorbox = new CDialog(IDD_ERRORBOX, NULL);
	pErrorbox->OnSetFont(&ErrorFont);
	if (DoingBthStuff.GetDeviceList(&device_list) == CXN_SUCCESS) {

		for (int i = 0; i < device_list.size(); i++) {
			Device_list.AddString(device_list[i]);
		}
	}
	else {
		pErrorbox ->DoModal();
	}

	return TRUE;  // return TRUE  unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CMorsetranslatorterminalDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CMorsetranslatorterminalDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}



void CMorsetranslatorterminalDlg::OnSend()
{
	// TODO: Add your control notification handler code here
	CString test;
	Necessary_conversions Convert;
	input_box.GetWindowText(test);
	test += "#";
	if (DoingBthStuff.Sendover(Convert.convertion(test)) != 0) {
		//display modal dialog
		pErrorbox->DoModal();
		return;
	}
}


CMorsetranslatorterminalDlg::~CMorsetranslatorterminalDlg()
{
	delete pErrorbox;
	DoingBthStuff.Disconnect();
}


void CMorsetranslatorterminalDlg::OnCbnSelchangeCombo1()
{
	// TODO: Add your control notification handler code here
	int Index = Device_list.GetCurSel();
	CString item_text;
	Device_list.GetLBText(Index, item_text);
	if (DoingBthStuff.Connect(item_text) != 0) {
		//display modal dialog
		pErrorbox->DoModal();
		return;
	}
}



void CMorsetranslatorterminalDlg::OnReset()
{
	// TODO: Dodaj tutaj swój kod procedury obs³ugi powiadamiania kontrolki
	Necessary_conversions Convert;
	std::string resetMsg = "does not work yet";
	if (DoingBthStuff.Sendover(resetMsg) != 0) {
		//display modal dialog
		pErrorbox->DoModal();
		return;
	}
}
