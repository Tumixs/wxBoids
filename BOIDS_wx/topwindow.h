#ifndef TOP_WIN
#define TOP_WIN

//#include <string>
#include <wx/wxprec.h>
#ifndef WX_PRECOM
#include <wx/wx.h>
#endif

class TopWindow : public wxFrame
{
public:
	TopWindow(const wxString& title);

	/// Window elements e.g menus, panels, toolbars, dialogs
	wxMenuBar* menubar;
	wxMenu* file;
	wxMenu* edit;
	wxMenu* help;
	wxLogWindow* logwin;

	/// window functions e.g event handlers
	void showLog(wxCommandEvent& evt);
	void processEvents(wxKeyEvent& evt);
};

#endif