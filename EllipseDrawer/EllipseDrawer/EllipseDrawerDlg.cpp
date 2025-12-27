// EllipseDrawerDlg.cpp: файл реализации
//

#include "pch.h"
#include "framework.h"
#include "EllipseDrawer.h"
#include "EllipseDrawerDlg.h"
#include "afxdialogex.h"
#include "afxtempl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

	// Данные диалогового окна
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	// Реализация
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


BEGIN_MESSAGE_MAP(CEllipseDrawerDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_COLOR_BTN, &CEllipseDrawerDlg::OnBnClickedColorBtn)
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_BN_CLICKED(IDC_BUTTON_CLEAR, &CEllipseDrawerDlg::OnBnClickedButtonClear)
END_MESSAGE_MAP()

CEllipseDrawerDlg::CEllipseDrawerDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_ELLIPSEDRAWER_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_currentColor = RGB(0, 0, 255);
	m_isDrawing = FALSE;
	m_checkOverlap = TRUE;
	m_minEllipseSize = 10;
	m_startPoint = CPoint(0, 0);
	m_oldPoint = CPoint(0, 0);
}

// 
// DoDataExchange ТОЛЬКО ДЛЯ CEllipseDrawerDlg
// 
void CEllipseDrawerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BOOL CEllipseDrawerDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Добавляем пункт "О программе" в системное меню
	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	SetWindowText("Рисовалка эллипсов - вариант 9");
	return TRUE;
}

void CEllipseDrawerDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 
// UpdateStats
// 
void CEllipseDrawerDlg::UpdateStats()
{
	int count = m_ellipses.GetCount();
	double totalArea = 0.0;

	for (int i = 0; i < count; i++)
	{
		totalArea += m_ellipses[i].area;
	}

	CString str;
	str.Format("Эллипсов: %d, Площадь: %.2f", count, totalArea);
	SetWindowText(str);
}

void CEllipseDrawerDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this);

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CPaintDC dc(this);

		// Рисуем все эллипсы
		for (int i = 0; i < m_ellipses.GetCount(); i++)
		{
			CBrush brush(m_ellipses[i].color);
			CPen pen(PS_SOLID, 1, RGB(0, 0, 0));

			CBrush* pOldBrush = dc.SelectObject(&brush);
			CPen* pOldPen = dc.SelectObject(&pen);

			dc.Ellipse(m_ellipses[i].rect);

			dc.SelectObject(pOldBrush);
			dc.SelectObject(pOldPen);
		}
	}
}

HCURSOR CEllipseDrawerDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CEllipseDrawerDlg::OnBnClickedColorBtn()
{
	CColorDialog dlg(m_currentColor);
	if (dlg.DoModal() == IDOK)
	{
		m_currentColor = dlg.GetColor();
	}
}

void CEllipseDrawerDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (m_isDrawing) return;

	m_startPoint = point;
	m_oldPoint = point;
	m_isDrawing = TRUE;
	SetCapture();

	CDialogEx::OnLButtonDown(nFlags, point);
}

void CEllipseDrawerDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	if (m_isDrawing)
	{
		CClientDC dc(this);
		dc.SetROP2(R2_NOT);

		dc.Rectangle(m_startPoint.x, m_startPoint.y, m_oldPoint.x, m_oldPoint.y);
		dc.Rectangle(m_startPoint.x, m_startPoint.y, point.x, point.y);

		m_oldPoint = point;
	}

	CDialogEx::OnMouseMove(nFlags, point);
}

void CEllipseDrawerDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_isDrawing)
	{
		m_isDrawing = FALSE;
		ReleaseCapture();

		CRect newRect(m_startPoint, point);
		newRect.NormalizeRect();

		if (newRect.Width() > m_minEllipseSize && newRect.Height() > m_minEllipseSize)
		{
			BOOL intersects = FALSE;
			if (m_checkOverlap)
			{
				for (int i = 0; i < m_ellipses.GetCount(); i++)
				{
					CRect intersect;
					if (intersect.IntersectRect(newRect, m_ellipses[i].rect))
					{
						intersects = TRUE;
						MessageBox("Эллипсы пересекаются!", "Ошибка", MB_OK);
						break;
					}
				}
			}

			if (!intersects)
			{
				EllipseData ed;
				ed.rect = newRect;
				ed.color = m_currentColor;
				ed.area = 3.14159 * newRect.Width() * newRect.Height() / 4.0;

				m_ellipses.Add(ed);
				UpdateStats();
				Invalidate();
			}
		}
	}

	CDialogEx::OnLButtonUp(nFlags, point);
}

void CEllipseDrawerDlg::OnBnClickedButtonClear()
{
	if (m_ellipses.GetCount() == 0)
	{
		MessageBox("Нет эллипсов для удаления!", "Информация", MB_OK);
		return;
	}

	if (MessageBox("Удалить все эллипсы?", "Подтверждение",
		MB_YESNO | MB_ICONQUESTION) == IDYES)
	{
		m_ellipses.RemoveAll();
		UpdateStats();
		Invalidate();
		MessageBox("Все эллипсы удалены!", "Успех", MB_OK);
	}
}