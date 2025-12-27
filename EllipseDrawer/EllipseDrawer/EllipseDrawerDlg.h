#pragma once
#include "afxdialogex.h"
#include <afxtempl.h>

struct EllipseData
{
    CRect rect;
    COLORREF color;
    double area;

    EllipseData()
    {
        rect.SetRectEmpty();
        color = RGB(0, 0, 255);
        area = 0.0;
    }
};

class CEllipseDrawerDlg : public CDialogEx
{
public:
    CEllipseDrawerDlg(CWnd* pParent = nullptr);

    enum { IDD = IDD_ELLIPSEDRAWER_DIALOG };

    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();

    DECLARE_MESSAGE_MAP()

public:
    // ПЕРЕМЕННЫЕ
    CArray<EllipseData, EllipseData&> m_ellipses;
    COLORREF m_currentColor;
    CPoint m_startPoint, m_oldPoint;
    BOOL m_isDrawing;
    BOOL m_checkOverlap;
    int m_minEllipseSize;

    // МЕТОДЫ
    void UpdateStats();

    // ОБРАБОТЧИКИ
    afx_msg void OnPaint();
    afx_msg HCURSOR OnQueryDragIcon();
    afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
    afx_msg void OnBnClickedColorBtn();
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnBnClickedButtonClear();  // ← ДОЛЖЕН БЫТЬ!

protected:
    HICON m_hIcon;
};