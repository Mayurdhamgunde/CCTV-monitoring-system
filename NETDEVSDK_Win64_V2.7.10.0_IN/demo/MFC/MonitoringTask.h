#pragma once
#include "afxcmn.h"
#include "PersonMonitor.h"
#include "VehicleMonitor.h"


// CMonitoringTask 对话框

class CMonitoringTask : public CDialog
{
	DECLARE_DYNAMIC(CMonitoringTask)

public:
	CMonitoringTask(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CMonitoringTask();

// 对话框数据
	enum { IDD = IDD_MONITORING_TASK };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()

private:
	void InitCtrl();

    VOID FindPersonMonitor();
    VOID DeletePersonMonitor();

    VOID FindVehicleMonitor();
    VOID DeleteVehicleMonitor();

    std::vector<NETDEV_MONITION_INFO_S> m_oMotitorVector;

public:
	void SetType(INT32 nType);

public:
	CListCtrl m_oMonitoringTaskList;
	INT32 m_nType; //0:表示人脸，1：表示车牌
	CPersonMonitor m_oDlgPersonMonitor;
	CVehicleMonitor m_oDlgVehicleMonitor;

	afx_msg void OnBnClickedBtnAddMonitoringTask();
    afx_msg void OnBnClickedBtnGetMonitoringTask();
    afx_msg void OnBnClickedBtnDelMonitoringTask();
    afx_msg void OnBnClickedBtnModifyMonitoringTask();
};
