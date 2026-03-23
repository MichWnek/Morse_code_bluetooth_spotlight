#include "pch.h"
#include "Necessary_conversions.h"

CString Necessary_conversions::convertion(int from)
{
    CString NewString;
    NewString.Format(_T("%d"), from);
    return NewString;
}

CString Necessary_conversions::convertion(std::string from)
{
    CString NewString(from.c_str());
    return NewString;
}

std::string Necessary_conversions::convertion(CString from)
{
    std::string NewString = CT2A(from);
    return NewString;
}
