#ifndef CANVAS_H
#define CANVAS_H

#include <glad/glad.h>
#include <wx/wxprec.h>
#ifndef WX_PRECOM
#include <wx/wx.h>
#endif
#include <wx/glcanvas.h>

/*!
 * @brief Class for OpenGL frame
*/
class Canvas : public wxGLCanvas
{
public:
	//Canvas(); // No defaults
	Canvas(wxFrame* parent, wxGLAttributes& dispAttrs);
	~Canvas();

	void init();
	void render(wxPaintEvent& evt);

private:
	static void* get_any_gl_func_address(const char* name);
    wxGLContext* gl_context;
    wxFrame* parent;
};


inline Canvas::Canvas(wxFrame* parent, wxGLAttributes& dispAttrs)
    :wxGLCanvas(parent, dispAttrs), parent(parent)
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
        std::cout << "Failed to initialize GLAD" << std::endl;
        return;
    }
    glViewport(0, 0, parent->GetSize().x * GetContentScaleFactor(), parent->GetSize().y * GetContentScaleFactor()); //TODO: get size hint from wxWigdet
    Connect(this->GetId(), wxEVT_PAINT, wxPaintEventHandler(Canvas::render));
}

inline void Canvas::render(wxPaintEvent& evt)
{
    if (!IsShown())
        return;
    glViewport(0, 0, parent->GetSize().x * GetContentScaleFactor(), parent->GetSize().y * GetContentScaleFactor());
    wxPaintDC(this);

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glFlush();
    SwapBuffers();
}

/*!
 * @brief Gets pointer to OpenGL functions on the device.
 * @param name 
 * @return 
*/
inline void* Canvas::get_any_gl_func_address(const char* name)
{
    {
        void* p = (void*)wglGetProcAddress(name);
        if (p == 0 ||
            (p == (void*)0x1) || (p == (void*)0x2) || (p == (void*)0x3) ||
            (p == (void*)-1))
        {
            HMODULE module = LoadLibraryA("opengl32.dll");
            p = (void*)GetProcAddress(module, name);
        }
        return p;
    }

}

#endif
