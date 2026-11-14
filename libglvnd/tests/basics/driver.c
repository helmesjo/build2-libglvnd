#include <stddef.h>

#include <EGL/egl.h>
#include <GL/gl.h>

#include <glvnd/libeglabi.h>
#include <glvnd/GLdispatchABI.h>

#undef NDEBUG
#include <assert.h>

int main ()
{
  /* EGL (no vendor library gets loaded for this).
   */
  assert (eglGetError () == EGL_SUCCESS);

  /* OpenGL (without a current context the entrypoints dispatch to the no-op
   * stubs).
   */
  assert (glGetString (GL_VERSION) == NULL);

  return 0;
}
