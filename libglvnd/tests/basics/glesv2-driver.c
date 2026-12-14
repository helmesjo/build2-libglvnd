#include <stddef.h>

#include <GLES3/gl3.h>

#undef NDEBUG
#include <assert.h>

int main ()
{
  /* Without a current context the entrypoints (OpenGL ES 2.0 and 3.x) dispatch
   * to the no-op stubs.
   */
  assert (glGetString (GL_VERSION) == NULL);
  assert (glGetStringi (GL_EXTENSIONS, 0) == NULL);

  return 0;
}
