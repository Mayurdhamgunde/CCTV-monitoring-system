#pragma once
#include "afxcmn.h"

// CProduceSafe 对话框

class CProduceSafe : public CDialog
{
	DECLARE_DYNAMIC(CProduceSafe)

public:
	CProduceSafe(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CProduceSafe();

// 对话框数据
	enum { IDD = IDD_VCA_PRODUCE_SAFE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
     virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
public:
    afx_msg void OnBnClickedButton1();
    INT32 m_dwSubID;
    afx_msg void OnBnClickedButton2();

    //UINT m_udwAlarmType;
    ULONGLONG tAlarmTime;
    UINT m_udwSeq;
    CString m_strDeviceID;
    CString m_strRelatedID;
    CString m_strSourceName;
    CString m_strAlarmType;
};
