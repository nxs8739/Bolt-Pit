# GameCube runtime source

Both client builds use the same subset of [libogc2 at 8b8113b4fc173cfe751d8f9c13ab91081abf2ae8](https://github.com/extremscorner/libogc2/tree/8b8113b4fc173cfe751d8f9c13ab91081abf2ae8). The commit ID comes from the ZIP archive comment. The input archive’s SHA-256 is `454571181cc81c202d9118cb4ae9da44cba5f72844bedb7826f5657d5e3cf58d`.

The 272 files under [libogc2](libogc2/) are unmodified upstream files from `include`, `libc`, `libogc`, `lwip`, the top-level Makefile and the libogc2 and RTEMS license files. The subset supports the two GameCube libraries used by Bolt Pit. Other upstream targets may require additional files from the full repository.

The [build script](../../build-clients.sh) copies these sources to a temporary directory, generates the version header from the archive identifier and replaces the Git version lookup in that temporary Makefile. It builds `libogc.a` and `libbba.a` for Cube. This adaptation works with a ZIP extraction and does not depend on a parent Git checkout.

Michael Wiedenbauer, Dave Murphy, Extrems’ Corner.org and the other upstream authors retain their copyrights. Keep all source headers, the [libogc2 notice](libogc2/libogc2_license.txt), [RTEMS notice](libogc2/rtems_license.txt), [lwIP notice](libogc2/lwip/COPYING) and the [other notices](../../LICENSING.md). The optional TinySMB header carries its own LGPL 2.1 or later notice. Its implementation is not linked. The [LGPL text](../../LICENSES/LGPL-2.1.txt) is included.
