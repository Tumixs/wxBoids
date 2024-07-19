/* CUSTOM HEADER_ONLY LIBRARY TO SET_UP wxWIDGET FOR OpenGL CORE PROFILE */
#ifndef CANVAS_H
#define CANVAS_H

#include <glad/glad.h>
#include <wx/wxprec.h>
#ifndef WX_PRECOM
#include <wx/wx.h>
#endif
#include <wx/glcanvas.h>
#include "simulation.h"

#define LOG_FRAME_RATE

/*!
 * @brief Class for OpenGL frame
*/
class Canvas : public wxGLCanvas
{
	wxStopWatch sw;
	Simulation* Boid = NULL;
	wxTimer simulationtimer;
	void on_timer_call(wxTimerEvent& evt);
public:
	/*!
	 * @brief Ctor.
	 * @param parent parent window
	 * @param dispAttrs display setting for the drawing canvas to be created
	*/
	Canvas(wxFrame* parent, wxGLAttributes& dispAttrs);
	~Canvas();


	/*!
	 * @brief initialize canvas for rendering
	*/
	void init();

	/*!
	 * @brief Perfoms the OpenGL drawing when a paint event is registered.
	 * @param evt paint event
	*/
	void render(wxPaintEvent& evt);

	/*!
	 * @brief Size event handler
	 * @param evt Event.
	*/
	void on_size(wxSizeEvent& evt);

	void process_input(wxKeyEvent& evt);

private:
	/*!
	 * @brief Gets pointer to OpenGL functions on the device.
	 * @param name
	 * @return
	*/
	static void* get_any_gl_func_address(const char* name);
	wxGLContext* gl_context; 
	wxFrame* parent;
	
};


inline void Canvas::on_timer_call(wxTimerEvent& evt)
{
	//if (Boid != NULL)
	// Canvas::Boid->render();
	Refresh(false);
}

inline Canvas::Canvas(wxFrame* parent, wxGLAttributes& dispAttrs)
	:wxGLCanvas(parent, dispAttrs), parent(parent), simulationtimer(this)
{
	init();
}

Canvas::~Canvas()
{
}

/*!
 * @brief Initialize the canvas for subsequent GL operations
*/
inline void Canvas::init()
{

	gl_context = NULL;
	wxGLContextAttrs ctxAttrs;
	ctxAttrs.CoreProfile().OGLVersion(3, 3).PlatformDefaults().EndList();
	gl_context = new wxGLContext(this, NULL, &ctxAttrs);
	bool accept = gl_context->IsOK();
	if (accept)
	{
		wxLogMessage("OpenGL core version 3.3 set succesfully");
		this->SetCurrent(*gl_context);
	}
	else
	{
		wxLogError("Failed to set OpenGL core version 3.3, will now exit");
		gl_context = NULL;
	}

	// Load all OpenGL functions using the custom loader function
	if (!gladLoadGLLoader((GLADloadproc)get_any_gl_func_address)) {
		wxLogError("Failed to initialize GLAD");
		return;
	}
	// OpenGL configuration
	// --------------------
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glViewport(0, 0, parent->GetSize().x * GetContentScaleFactor(), parent->GetSize().y * GetContentScaleFactor()); //TODO: get size hint from wxWigdet
	Connect(this->GetId(), wxEVT_PAINT, wxPaintEventHandler(Canvas::render));
	Connect(wxEVT_SIZE, wxSizeEventHandler(Canvas::on_size));
	Connect(wxEVT_TIMER, wxTimerEventHandler(Canvas::on_timer_call));
	Connect(wxEVT_KEY_DOWN, wxKeyEventHandler(Canvas::process_input));
}
float lastframe{};
float deltatime{};
bool first = true;
float framerate{};
float before;
float after;
bool elasped = false;

int frm{};
inline void Canvas::render(wxPaintEvent& evt)
{
	//NOTE::from debug seen that simulation does not start until second loop
	// On fisrt loop simulation object `Boid` is uncreated
	// during onsize event Boid is created, then simulation runs on second loop
	// stabilized on third loop
	sw.Pause();
	float currentframe = sw.Time();
	if (!first)
		deltatime = currentframe - lastframe;
	else
		first = false;
	
	// measure framerate
	{
		float runtime = 0.0f;
		float after = sw.Time();
		if (!first)
			runtime = after - before;
		else
			before = sw.Time();
		if (runtime >= 1000)
		{
			#ifdef LOG_FRAME_RATE
			wxLogMessage("frame rate: %d, runtime: %f, FPS: %f", frm, runtime, frm/runtime);
			#endif
			frm = 0;
			elasped = false;
		}
		// reset `before` after 1sec
		if (runtime >= 1000)
			before = sw.Time();
	
	}
	lastframe = currentframe;
	sw.Resume();
	if (!IsShown())
		return;
	wxPaintDC(this);

	if (Boid != NULL)
	{
		//Boid->processInput(int keyCode);
		Boid->render();
		Boid->update(deltatime);
		//wxLogMessage("dt: %f", deltatime);

		//Boid->render();
		frm += 1;
	}
	glFlush();
	SwapBuffers();

}

inline void Canvas::on_size(wxSizeEvent& evt)
{
	evt.Skip();
	// Simulation is actually setup here first.
	if (Boid == NULL)
	{
		Boid = new Simulation(this->GetSize().x, this->GetSize().y);
		Boid->init();
		simulationtimer.Start(15);
		PostSizeEvent();
	}
	// If this window is not fully initialized, dismiss this event
	if (!IsShownOnScreen())
		return;
	//BUgg
	//Boid->width = static_cast<int>(GetSize().x * GetContentScaleFactor());
	//Boid->height = static_cast<int>(GetSize().y * GetContentScaleFactor());
	//wxLogMessage("New height on size: %d", Boid->height);
	glViewport(0, 0, GetSize().x * GetContentScaleFactor(), GetSize().y * GetContentScaleFactor());
	Refresh(false); // Probably cutt by timer's refresh()
}

inline void Canvas::process_input(wxKeyEvent& evt)
{
	if (evt.GetKeyCode() == WXK_SPACE)
	{
	
		if (Boid->state == SimulationState::SIMULATION_ACTIVE)
		{
			wxLogMessage("SPACEBAR::PAUSE_MODE ON");
			Boid->state = SimulationState::SIMULATION_PAUSE;
			wxLog::Suspend();
		}
		else
		{
			wxLogMessage("SPACEBAR::PAUSE_MODE OFF");
			Boid->state = SimulationState::SIMULATION_ACTIVE;
			wxLog::Resume();
		}
	}
	if (evt.GetKeyCode() == WXK_ESCAPE)
		parent->Close(true);
	evt.Skip();
}


inline void* Canvas::get_any_gl_func_address(const char* name)
{
	{
		void* p = (void*)wglGetProcAddress(name);
		if (p == 0 ||
			(p == (void*)0x1) || (p == (void*)0x2) || (p == (void*)0x3) ||
			(p == (void*)-1))
		{
			HMODULE module = LoadLibraryA("opengl32.dll");
			//if (module != 0) // Added personally
			p = (void*)GetProcAddress(module, name);
		}
		return p;
	}

}

#endif
