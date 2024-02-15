#include "topwindow.h"
#include "canvas.h"


TopWindow::TopWindow(const wxString& title)
	:wxFrame(NULL, wxID_ANY, title)
{

	wxImage::AddHandler(new wxPNGHandler);

	// Icon
	SetIcon(wxIcon("C:/Users/T-Enigma/source/repos/MyFirstGui/images/t-logo.png", wxBITMAP_TYPE_PNG));

	// Menus
	file = new wxMenu;
	edit = new wxMenu;
	help = new wxMenu;

	menubar = new wxMenuBar;
	menubar->Append(file, "&File");
	file->Append(wxID_HIGHEST + 10, "Log", "Show the log window");
	Connect(wxID_HIGHEST + 10, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(TopWindow::showLog));
	menubar->Append(edit, "&Edit");
	menubar->Append(help, "&Help");
	this->SetMenuBar(menubar);
	// logging
	logwin = new wxLogWindow(this, std::string("Log"), false, false);
	wxLog::SetActiveTarget(logwin);

	// Layout
	wxBoxSizer *parent_sizer = new wxBoxSizer(wxHORIZONTAL);
	this->SetSizer(parent_sizer);
	// create canvas
	wxGLAttributes dispAttrs;
	dispAttrs.PlatformDefaults().RGBA().DoubleBuffer().Depth(16).EndList();
	Canvas* canvas = new Canvas(this, dispAttrs);

	parent_sizer->Add(canvas, 1, wxEXPAND | wxALL, 5);

	this->Center();
	//this->SetMinSize(wxSize(800, 600));

}

void TopWindow::showLog(wxCommandEvent& WXUNUSED(evt))
{
	this->logwin->Show(true);
}