#include "main.h"

IMPLEMENT_APP(App)

bool App::OnInit()
{
	/// Change main window name here
	TopWindow* topwin = new TopWindow("Win");
	topwin->Show(true);

	return true;
}