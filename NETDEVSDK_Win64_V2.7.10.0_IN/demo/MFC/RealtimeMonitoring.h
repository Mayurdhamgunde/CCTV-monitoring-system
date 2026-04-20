#pragma once
#include "afxwin.h"
#include "PictureShow.h"
#include "afxmt.h"

// CRealtimeMonitoring 对话框

class CRealtimeMonitoring : public CDialog
{
	DECLARE_DYNAMIC(CRealtimeMonitoring)

public:
	CRealtimeMonitoring(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CRealtimeMonitoring();

// 对话框数据
	enum { IDD = IDD_REALTIME_MONITORING };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()

public:
	void SetType(INT32 nType);

private:
	void InitCtrl();

private:
	INT32 m_nMathSubID;
	INT32 m_nRecogizeSubID;

public:
	INT32 m_nType; //0:表示人脸，1：表示车牌
	CPictureShow m_oMatchPic;
	CPictureShow m_oRecogizePic;
	CString m_strMathInfo;
	CString m_strRecogizeInfo;

    CMutex m_structAlarmMutex;

public:
	afx_msg void OnBnClickedBtnPersonMatchStart();
	afx_msg void OnBnClickedBtnPersonMatchStop();
	afx_msg void OnBnClickedBtnPersonRecognizeStart();
	afx_msg void OnBnClickedBtnPersonRecognizeStop();
};
