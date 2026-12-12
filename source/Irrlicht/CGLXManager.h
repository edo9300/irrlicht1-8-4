// Copyright (C) 2013 Christian Stehno
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in Irrlicht.h

#ifndef __C_GLX_MANAGER_H_INCLUDED__
#define __C_GLX_MANAGER_H_INCLUDED__

#include "IrrCompileConfig.h"

#ifdef _IRR_COMPILE_WITH_GLX_MANAGER_

#include "SIrrCreationParameters.h"
#include "SExposedVideoData.h"
#include "IContextManager.h"
#include <X11/Xlib.h>
#include <X11/Xutil.h>

#if defined(_IRR_OPENGL_USE_EXTPOINTER_)
#define GL_GLEXT_LEGACY 1
#define GLX_GLXEXT_LEGACY 1
#else
#define GL_GLEXT_PROTOTYPES 1
#define GLX_GLXEXT_PROTOTYPES 1
#endif
#include <GL/gl.h>
#include <GL/glx.h>
#if defined(_IRR_OPENGL_USE_EXTPOINTER_)
#include "glext.h"
#undef GLX_ARB_get_proc_address // avoid problems with local glxext.h
#include "glxext.h"
#endif

// we can't include glx.h here, because gl.h has incompatible types with ogl es headers and it
// cause redefinition errors, thats why we use ugly trick with void* types and casts.

namespace irr
{
namespace video
{
	// GLX manager.
	class CGLXManager : public IContextManager
	{
	public:
		//! Constructor.
		CGLXManager(const SIrrlichtCreationParameters& params, const SExposedVideoData& videodata, int screennr);

		//! Destructor
		~CGLXManager();

		// Initialize
		virtual bool initialize(const SIrrlichtCreationParameters& params, const SExposedVideoData& data) _IRR_OVERRIDE_;

		// Terminate
		virtual void terminate() _IRR_OVERRIDE_;

		// Create surface.
		virtual bool generateSurface() _IRR_OVERRIDE_;

		// Destroy surface.
		virtual void destroySurface() _IRR_OVERRIDE_;

		// Create context.
		virtual bool generateContext() _IRR_OVERRIDE_;

		// Destroy context.
		virtual void destroyContext() _IRR_OVERRIDE_;

		//! Get current context
		virtual const SExposedVideoData& getContext() const _IRR_OVERRIDE_;

		//! Change render context, disable old and activate new defined by videoData
		virtual bool activateContext(const SExposedVideoData& videoData, bool restorePrimaryOnZero) _IRR_OVERRIDE_;

		// Swap buffers.
		virtual bool swapBuffers() _IRR_OVERRIDE_;

		// Generic vsync setting method for several extensions
		virtual void swapInterval(int interval) _IRR_OVERRIDE_;

		// Context dependent getProcAddress or equivalent function
		virtual void* loadFunction(const char* function_name) _IRR_OVERRIDE_;

		XVisualInfo* getVisual() const {return VisualInfo;} // return XVisualInfo

	private:
		SIrrlichtCreationParameters Params;
		SExposedVideoData PrimaryContext;
		SExposedVideoData CurrentContext;
		XVisualInfo* VisualInfo;
		void* glxFBConfig; // GLXFBConfig
		XID GlxWin; // GLXWindow

		int major;
		int minor;

		void getGlxExtensions();

		enum EGLXExtensions
		{
			IRR_GLX_ARB_get_proc_address,

			IRR_GLX_EXT_swap_control,
			IRR_GLX_MESA_swap_control,
			IRR_GLX_SGI_swap_control,

			IRR_GLX_ARB_create_context,
			IRR_GLX_ARB_create_context_profile,

			IRR_GLX_EXT_create_context_es_profile,
			IRR_GLX_EXT_create_context_es2_profile,

			IRR_GLX_Extensions_Count
		};

		const char* getExtensionString(size_t index) const
		{
			static const char* const GLXExtensionStrings[IRR_GLX_Extensions_Count] =
				{
					"GLX_ARB_get_proc_address",
					"GLX_EXT_swap_control",
					"GLX_MESA_swap_control",
					"GLX_SGI_swap_control",
					"GLX_ARB_create_context",
					"GLX_ARB_create_context_profile",
					"GLX_EXT_create_context_es_profile",
					"GLX_EXT_create_context_es2_profile",
			};

			return GLXExtensionStrings[index];
		}
		bool ExtensionAvailable[IRR_GLX_Extensions_Count];

#if defined(_IRR_OPENGL_USE_EXTPOINTER_)
		PFNGLXSWAPINTERVALEXTPROC pGlxSwapIntervalEXT;
		PFNGLXSWAPINTERVALSGIPROC pGlxSwapIntervalSGI;
		PFNGLXSWAPINTERVALMESAPROC pGlxSwapIntervalMESA;
		PFNGLXCREATECONTEXTATTRIBSARBPROC pglXCreateContextAttribsARB;
#endif
		typedef void (*__GLXextFuncPtr)(void);
		using pglXGetProcAddress_t = __GLXextFuncPtr (*)(const char *procName);
		pglXGetProcAddress_t pglXGetProcAddress;
#ifdef _IRR_X11_DYNAMIC_LOAD_
		void* LibGL;
		void* LibGLX;
#define GLX_FUNC(name, ret_type, ...) ret_type(* p##name)(__VA_ARGS__);
#include "CGLXFunctions.inl"
#else
#define GLX_FUNC(name, ret_type, ...) ret_type(* p##name)(__VA_ARGS__) = &name;
#include "CGLXFunctions.inl"
#endif
	};
#undef GLX_FUNC
}
}

#endif

#endif

