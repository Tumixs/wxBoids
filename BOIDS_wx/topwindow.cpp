#include "topwindow.h"
#include "canvas.h"


TopWindow::TopWindow(const wxString& title)
	:wxFrame(NULL, wxID_ANY, title)
{
	// Install Image Handlers
	wxImage::AddHandler(new wxPNGHandler);

	// Icon
	SetIcon(wxIcon("C:/Users/T-Enigma/source/repos/BOIDS/resources/boids.png", wxBITMAP_TYPE_PNG));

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
	// Create OpenGL Canvas
	wxGLAttributes dispAttrs;
	dispAttrs.PlatformDefaults().RGBA().DoubleBuffer().Depth(16).EndList();
	Canvas* canvas = new Canvas(this, dispAttrs);

	// Other window settings
	parent_sizer->Add(canvas, 1, wxEXPAND | wxALL, 5);
	this->Center();
	//this->SetMinSize(wxSize(800, 600));

}

/*!
 * @brief Event Handler for file menu item `log`
 * @param evt: Command Menu Selection Event.
*/
void TopWindow::showLog(wxCommandEvent& WXUNUSED(evt))
{
	this->logwin->Show(true);
}