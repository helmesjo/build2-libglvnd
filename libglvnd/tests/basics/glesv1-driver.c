#include <stddef.h>

#include <GLES/gl.h>

#undef NDEBUG
#include <assert.h>

int main ()
{
  /* Without a current context the entrypoints dispatch to the no-op stubs.
   */
  assert (glGetString (GL_VERSION) == NULL);

  return 0;
}
