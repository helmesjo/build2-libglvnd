#include <stddef.h>
#include <string.h>

#include <EGL/egl.h>

#undef NDEBUG
#include <assert.h>

int main ()
{
  /* Without a display libEGL answers EGL_VERSION itself.
   */
  assert (strcmp (eglQueryString (EGL_NO_DISPLAY, EGL_VERSION),
                  "1.5 libglvnd") == 0);

  /* The client extensions come from the vendor libraries, which libEGL looks
   * up on the first query (and finds none, see the testscript).
   */
  assert (strcmp (eglQueryString (EGL_NO_DISPLAY, EGL_EXTENSIONS), "") == 0);

  /* Errors are recorded per thread and reset by eglGetError().
   */
  assert (eglGetError () == EGL_SUCCESS);
  assert (eglQueryString (EGL_NO_DISPLAY, EGL_VENDOR) == NULL);
  assert (eglGetError () == EGL_BAD_DISPLAY);
  assert (eglGetError () == EGL_SUCCESS);

  /* The OpenGL functions come from libGLdispatch.
   */
  assert (eglGetProcAddress ("glGetString") != NULL);

  return 0;
}
