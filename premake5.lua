newoption {
	trigger	= "no-irrlicht-vendored-deps",
	description = "Don't use vendored zlib, bzip2, libpng and libjpeg"
}

project "Irrlicht"
	kind "StaticLib"
	cppdialect "C++17"
	includedirs "include"
	filter { "system:windows" }
		links "imm32"
	filter { "system:haiku" }
		links "SDL3"
	filter {}
	dofile("defines.lua")
	exceptionhandling "Off"
	rtti "Off"
	files { "source/Irrlicht/**.cpp", "source/Irrlicht/**.c", "source/Irrlicht/**.cxx", "source/Irrlicht/**.hpp", "source/Irrlicht/**.h" }
	if _OPTIONS["no-irrlicht-vendored-deps"] then
		defines {
			"NO_IRR_USE_NON_SYSTEM_ZLIB_",
			"NO_IRR_USE_NON_SYSTEM_BZLIB_",
			"NO_IRR_USE_NON_SYSTEM_LIB_PNG_",
			"NO_IRR_USE_NON_SYSTEM_JPEG_LIB_"
		}
		excludes { "source/Irrlicht/bzip2/**", "source/Irrlicht/jpeglib/**", "source/Irrlicht/libpng/**", "source/Irrlicht/zlib/**"  }
	end
	warnings "Default"

	filter "options:no-direct3d"
		defines "NO_IRR_COMPILE_WITH_DIRECT3D_9_"

	if os.istarget("windows") and not _OPTIONS["no-direct3d"] then
		filter "options:not no-direct3d"
			defines "IRR_COMPILE_WITH_DX9_DEV_PACK"
			local dxSdkDir = os.getenv("DXSDK_DIR")
			if dxSdkDir then
				includedirs(dxSdkDir.."/Include")
			end
	end
