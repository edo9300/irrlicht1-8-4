zlib_sources = files(
	'adler32.c',
	'compress.c',
	'crc32.c',
	'deflate.c',
	'inffast.c',
	'inflate.c',
	'inftrees.c',
	'trees.c',
	'uncompr.c',
	'zutil.c',
)
zlib_includes = [include_directories('.')]

zlib_dep = declare_dependency(sources: zlib_sources, include_directories: zlib_includes)
