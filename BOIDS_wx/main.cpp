/* Application start */
#include "main.h"

IMPLEMENT_APP(App)

bool App::OnInit()
{
	TopWindow* topwin = new TopWindow("Boids");
	topwin->Show(true);

	return true;
}