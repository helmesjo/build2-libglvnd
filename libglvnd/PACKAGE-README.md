# libglvnd - Vendor-neutral OpenGL, OpenGL ES, EGL, and GLX dispatch C library

This is a `build2` package for the
[`libglvnd`](https://gitlab.freedesktop.org/glvnd/libglvnd) C library. It
provides a vendor-neutral dispatch layer for arbitrating OpenGL API calls
between multiple vendors. It allows multiple drivers from different vendors to
coexist on the same filesystem, and determines which vendor to dispatch each
API call to at runtime. Both GLX and EGL are supported, in any combination
with OpenGL and OpenGL ES.

Note that the vendor libraries (such as Mesa or the NVIDIA driver) must still
be installed on the target system. They are loaded at runtime and cannot be
packaged here.

Only Linux is supported. Upstream does not support Windows and macOS, and
`build2` only implements the Linux variant of the platform-specific library
versions that give the libraries their upstream names and SONAMEs (see
[build2#49](https://github.com/build2/build2/issues/49)).


## Usage

To start using `libglvnd` in your project, add the following `depends`
value to your `manifest`, adjusting the version constraint as appropriate:

```
depends: libglvnd ^1.7.1
```

A dependent that also targets other platforms should make the dependency
conditional, for example, in a C++ project:

```
depends: libglvnd ^1.7.1 ? ($cxx.target.class == 'linux')
```

Then import the libraries you need in your `buildfile`, for example:

```
import libs = libglvnd%lib{EGL}
import libs += libglvnd%lib{OpenGL}
```


## Importable targets

This package provides the following importable targets:

```
lib{OpenGL}
lib{GLESv1_CM}
lib{GLESv2}
lib{EGL}
lib{GLX}
lib{GL}
lib{GLdispatch}
```

`lib{OpenGL}`, `lib{GLESv1_CM}`, and `lib{GLESv2}` provide the OpenGL, OpenGL
ES 1.x, and OpenGL ES 2.x/3.x entrypoints, `lib{EGL}` and `lib{GLX}` the EGL
and GLX window system APIs, and `lib{GL}` the legacy combination of OpenGL
and GLX. `lib{GLdispatch}` is the dispatch library that the vendor libraries
use (see `<glvnd/GLdispatchABI.h>`, `<glvnd/libeglabi.h>`, and
`<glvnd/libglxabi.h>`). `lib{GLX}` and `lib{GL}` are only available with the
GLX platform enabled (see below).

All the libraries are shared and, on Linux, use the upstream names and SONAMEs
(for example, `libGL.so.1`). The OpenGL, OpenGL ES, and EGL headers come from
the `libopengl-registry` and `libegl-registry` dependencies, except for
`<GL/gl.h>` and `<GL/glx.h>`, which this package provides. `lib{EGL}` looks
for the vendor library JSON files in `/etc/glvnd/egl_vendor.d/` and
`/usr/share/glvnd/egl_vendor.d/`, where the distributions' vendor libraries
install them (see upstream's `README.md` for the environment variables that
override this).


## Configuration variables

This package provides the following configuration variables:

```
[bool] config.libglvnd.x11 ?= false
[bool] config.libglvnd.glx ?= [null]
```

`config.libglvnd.x11` enables support for the X11 window system: the EGL X11
platform and, unless `config.libglvnd.glx` is `false`, the GLX platform
(`lib{GLX}` and `lib{GL}`). Both require the X11 development libraries and
headers (`libX11`, `libXext`, and `xorgproto`) to be installed on the system.
