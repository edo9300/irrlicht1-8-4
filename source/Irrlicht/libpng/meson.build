png_sources = files(
	'png.c',
	'pngerror.c',
	'pngget.c',
	'pngmem.c',
	'pngpread.c',
	'pngread.c',
	'pngrio.c',
	'pngrtran.c',
	'pngrutil.c',
	'pngset.c',
	'pngtrans.c',
	'pngwio.c',
	'pngwrite.c',
	'pngwtran.c',
	'pngwutil.c',
)

png_defines = [
	'-D_PNG_THREAD_UNSAFE_OK',
	'-DPNG_NO_MMX_CODE',
	'-DPNG_NO_MNG_FEATURES',
	'-DPNG_ARM_NEON_OPT=0',
]

png_dep = declare_dependency(compile_args: png_defines, sources: png_sources)
