#include "topwindow.h"
#include "canvas.h"

#define WIN_WIDTH 800
#define WIN_HEIGHT 600

TopWindow::TopWindow(const wxString& title)
	:wxFrame(NULL, wxID_ANY, title, wxPoint(-1, -1), wxSize(WIN_WIDTH, WIN_HEIGHT))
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
	// parent panel
	wxPanel* pPanel = new wxPanel(this);
	wxBoxSizer* pPanel_sizer = new wxBoxSizer(wxVERTICAL);
	pPanel->SetSizer(pPanel_sizer);
	parent_sizer->Add(pPanel, 1, wxEXPAND | wxALL, 5);
	// Create OpenGL Canvas
	wxGLAttributes dispAttrs;
	dispAttrs.PlatformDefaults().RGBA().DoubleBuffer().Depth(16).EndList();
	Canvas* canvas = new Canvas(this, dispAttrs);
	// Other window settings
	parent_sizer->Add(canvas, 4, wxEXPAND | wxALL, 5);
	this->Center();
	//this->SetMinSize(wxSize(800, 600));

	// Create control pane
	wxButton* button1 = new wxButton(pPanel, wxID_STOP, "STOP");
	pPanel_sizer->Add(button1, 0, wxALL, 5);
	wxSlider* alignmentFactor = new wxSlider(pPanel, -1, 0.1f, 0.0f, 5.0f,wxDefaultPosition, wxDefaultSize, wxSL_LABELS | wxSL_VALUE_LABEL);
	pPanel_sizer->Add(alignmentFactor, 0, wxALL, 5);
	
	//TODO:: Remove the timer
	// Simulation refresh rate (ms)
	//canvas->simulationtimer.Start(15);
	
	// Keyboard events
	//Connect(wxEVT_KEY_DOWN, wxKeyEventHandler(TopWindow::processEvents));
}

/*!
 * @brief Event Handler for file menu item `log`
 * @param evt: Command Menu Selection Event.
*/
void TopWindow::showLog(wxCommandEvent& WXUNUSED(evt))
{
	this->logwin->Show(true);
}

void TopWindow::processEvents(wxKeyEvent& evt)
{
	//if (evt.GetKeyCode() == WXK_ESCAPE)
	//	this->Close(true);
	//evt.Skip();
}
