
// EllipseDrawer.h: главный файл заголовка для приложения PROJECT_NAME
//

#pragma once

#ifndef __AFXWIN_H__
	#error "включить pch.h до включения этого файла в PCH"
#endif

#include "resource.h"		// основные символы


// CEllipseDrawerApp:
// Сведения о реализации этого класса: EllipseDrawer.cpp
//

class CEllipseDrawerApp : public CWinApp
{
public:
	CEllipseDrawerApp();

// Переопределение
public:
	virtual BOOL InitInstance();

// Реализация

	DECLARE_MESSAGE_MAP()
};

extern CEllipseDrawerApp theApp;
