#!/bin/sh
# Builds GCC 4.4.2's C compiler for arm-eabi (toolchain/gcc442/cc1.exe), which build.py needs for Tremor.
# The release used devkitARM r27, which has this GCC, but no copy of r27 could be found.
# usage, from Git Bash:  sh scripts/build_gcc442.sh FOLDER      FOLDER holds the three .tar.bz2 of README.md; r26 and w64devkit must be unpacked
# It takes about 15 minutes, most of it configure. GCC itself is compiled without optimisation, on purpose.
set -e
[ -d "$1" ] || { echo "usage: sh scripts/build_gcc442.sh FOLDER-WITH-THE-DOWNLOADS"; exit 1; }
abs() { (cd "$1" && (pwd -W 2>/dev/null || pwd)); }
D=$(abs "$1"); R=$(abs "$(dirname "$0")/.."); T=$(abs "${EDPJOY_TOOLCHAIN:-$R/toolchain}"); W=${GCC442_WORK:-$R/build/gcc442}; OUT=$T/gcc442
mkdir -p "$W/src" "$W/b/gmp" "$W/b/mpfr" "$W/b/gcc" "$W/lib" "$OUT"
for f in gmp-4.3.2 mpfr-2.4.2 gcc-core-4.4.2; do tar --force-local -xjf "$D/$f.tar.bz2" -C "$W/src"; done
# the Windows headers define sys_errlist and sys_nerr as macros: use libiberty's own table
sed -i 's|^#include "config.h"$|&\n#undef HAVE_SYS_ERRLIST|; s|^#define sys_nerr sys_nerr__$|#undef sys_nerr\n#undef sys_errlist\n&|' "$W/src/gcc-4.4.2/libiberty/strerror.c"
cat > "$W/inner.sh" <<EOS
set -e
export PATH="$T/w64devkit/bin;$T/r26/devkitARM/bin" LC_ALL=C PATH_SEPARATOR=';' ac_executable_extensions=.exe
export CONFIG_SHELL=$T/w64devkit/bin/sh.exe SHELL=$T/w64devkit/bin/sh.exe
cd $W/b/gmp
sh $W/src/gmp-4.3.2/configure --build=i686-pc-mingw32 --host=none-pc-mingw32 --prefix=$W/lib --disable-shared --enable-static CC="gcc -std=gnu89" CC_FOR_BUILD="gcc -std=gnu89" AR=ar NM=nm RANLIB=ranlib CFLAGS="-O2 -w"
make -j4 SUBDIRS="mpn mpz mpq mpf printf scanf"; make install SUBDIRS="mpn mpz mpq mpf printf scanf" MAKEINFO=true
cd $W/b/mpfr
sh $W/src/mpfr-2.4.2/configure --build=i686-pc-mingw32 --host=i686-pc-mingw32 --prefix=$W/lib --with-gmp=$W/lib --disable-shared --enable-static CC="gcc -std=gnu89" CFLAGS="-O2 -w"
make -j4; make install MAKEINFO=true
cd $W/b/gcc
sh $W/src/gcc-4.4.2/configure --build=i686-pc-mingw32 --host=i686-pc-mingw32 --target=arm-eabi --enable-languages=c --with-cpu=arm7tdmi --enable-interwork --enable-multilib --with-gcc --with-gnu-ld --with-gnu-as --disable-dependency-tracking --disable-shared --disable-threads --disable-win32-registry --disable-nls --disable-debug --disable-libmudflap --disable-libssp --disable-libgomp --disable-bootstrap --with-newlib --prefix=$W/inst --with-gmp=$W/lib --with-mpfr=$W/lib --disable-werror CC="gcc -std=gnu89" CFLAGS="-O2 -w -fpermissive -fcommon"
make -j4 all-libiberty all-libcpp all-libdecnumber all-intl configure-gcc
mkdir -p build-i686-pc-mingw32/libiberty; cp libiberty/libiberty.a libiberty/config.h build-i686-pc-mingw32/libiberty/   # host = build machine
cd gcc; make -j4 cc1.exe
EOS
"$T/w64devkit/bin/ash.exe" "$W/inner.sh" > "$W/build.log" 2>&1 || { tail -20 "$W/build.log"; exit 1; }
cp "$W/b/gcc/gcc/cc1.exe" "$OUT/cc1.exe"; echo ok
