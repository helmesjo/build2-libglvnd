#include <stddef.h>

#include <GL/gl.h>
#include <GL/glx.h>

#undef NDEBUG
#include <assert.h>

int main ()
{
  /* Without a current context the entrypoints dispatch to the no-op stubs.
   */
  assert (glGetString (GL_VERSION) == NULL);

  /* libGL forwards the GLX functions to libGLX.
   */
  assert (glXGetCurrentContext () == NULL);

  return 0;
}
