#include <stddef.h>

#include <EGL/egl.h>
#include <GL/glx.h>

#undef NDEBUG
#include <assert.h>

int main ()
{
  /* No context is current without making one current on a display.
   */
  assert (glXGetCurrentContext () == NULL);

  /* libGLX and libEGL share the one libGLdispatch, so both return its
   * glGetString entrypoint.
   */
  void (*glx) (void) = glXGetProcAddress ((const GLubyte*) "glGetString");
  void (*egl) (void) = eglGetProcAddress ("glGetString");

  assert (glx != NULL && glx == egl);

  return 0;
}
