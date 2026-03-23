// Message_input.cpp : implementation file
//

#include "pch.h"
#include "Morse translator terminal.h"
#include "Message_input.h"
#include "afxdialogex.h"


// Message_input dialog

IMPLEMENT_DYNAMIC(Message_input, CDialogEx)

Message_input::Message_input(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MORSETRANSLATORTERMINAL_DIALOG, pParent)
{

}

Message_input::~Message_input()
{
}

void Message_input::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(Message_input, CDialogEx)
END_MESSAGE_MAP()


// Message_input message handlers
