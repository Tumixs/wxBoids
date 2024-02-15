#ifndef MAIN_H
#define MAIN_H

#include <wx/wxprec.h>
#ifndef WX_PRECOM
#include <wx/wx.h>
#endif
#include "topwindow.h"

class App : public wxApp
{
public:
	virtual bool OnInit();
};

#endif