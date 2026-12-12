// Copyright (C) 2013 Christian Stehno
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in Irrlicht.h

#include "CGLXManager.h"

#ifdef _IRR_COMPILE_WITH_GLX_MANAGER_

#include "IrrFunctionCast.h"
#include "os.h"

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

#include "LibX11Loader.h"
#ifdef _IRR_X11_DYNAMIC_LOAD_
#include <dlfcn.h>
#define CALL_GLX_FUNC(name,...) ((decltype(&name))(p##name))(__VA_ARGS__)
#else
#define CALL_GLX_FUNC(name,...) name(__VA_ARGS__)
#endif

namespace irr
{
namespace video
{

CGLXManager::CGLXManager(const SIrrlichtCreationParameters& params, const SExposedVideoData& videodata, int screennr)
	: Params(params), PrimaryContext(videodata), VisualInfo(0), glxFBConfig(0), GlxWin(0), major(0), minor(0)
#if defined(_IRR_OPENGL_USE_EXTPOINTER_)
	,pGlxSwapIntervalSGI(0)
	,pGlxSwapIntervalEXT(0)
	,pGlxSwapIntervalMESA(0)
	,pglXCreateContextAttribsARB(0)
#endif // _IRR_OPENGL_USE_EXTPOINTER_
	,pglXGetProcAddress(0)
#ifdef _IRR_X11_DYNAMIC_LOAD_
	,LibGL(0)
	,LibGLX(0)
#endif
{
	#ifdef _DEBUG
	setDebugName("CGLXManager");
	#endif

#ifdef _IRR_X11_DYNAMIC_LOAD_
	LibGLX = dlopen("libGLX.so", RTLD_LAZY);
	if(!LibGLX)
		LibGLX = dlopen("libGLX.so.0", RTLD_LAZY);
	if(!LibGLX) {
		os::Printer::log("Failed to load libGLX.so", ELL_ERROR);
		return;
	}
#define GLX_FUNC(name, ret_type, ...) p##name = function_cast<ret_type(*)(__VA_ARGS__)>(dlsym(LibGLX, #name)); if(!p##name) { dlclose(LibGLX); LibGLX=0; return; }
#include "CGLXFunctions.inl"
#undef GLX_FUNC
#endif

	CurrentContext.OpenGLLinux.X11Display=PrimaryContext.OpenGLLinux.X11Display;

	int dummy1, dummy2;
	Display* display = (Display*)PrimaryContext.OpenGLLinux.X11Display;
	const bool isAvailableGLX = pglXQueryExtension(display,&dummy1,&dummy2);

	if (isAvailableGLX && pglXQueryVersion(display, &major, &minor))
	{
		getGlxExtensions();

		if(Params.DriverType == irr::video::E_DRIVER_TYPE::EDT_OGLES1 && !ExtensionAvailable[IRR_GLX_EXT_create_context_es_profile]) {
			//os::Printer::log("Missing extensions to create Open GLES-1 rendering context via GLX.", ELL_WARNING);
			return;
		}

		if(Params.DriverType == irr::video::E_DRIVER_TYPE::EDT_OGLES2 &&
			!ExtensionAvailable[IRR_GLX_EXT_create_context_es_profile] && !ExtensionAvailable[IRR_GLX_EXT_create_context_es2_profile]) {
			os::Printer::log("Missing extensions to create Open GLES-2 rendering context via GLX.", ELL_WARNING);
			return;
		}

#if defined(GLX_VERSION_1_3)
		typedef GLXFBConfig * ( * PFNGLXCHOOSEFBCONFIGPROC) (Display *dpy, int screen, const int *attrib_list, int *nelements);

#ifdef _IRR_OPENGL_USE_EXTPOINTER_
		PFNGLXCHOOSEFBCONFIGPROC glxChooseFBConfig = (PFNGLXCHOOSEFBCONFIGPROC)loadFunction("glXChooseFBConfig");
#else
		PFNGLXCHOOSEFBCONFIGPROC glxChooseFBConfig=glXChooseFBConfig;
#endif
		if (major==1 && minor>2 && glxChooseFBConfig)
		{
			os::Printer::log("GLX >= 1.3", ELL_DEBUG);
			// attribute array for the draw buffer
			int visualAttrBuffer[] =
			{
				GLX_RENDER_TYPE, GLX_RGBA_BIT,
				GLX_RED_SIZE, 4,
				GLX_GREEN_SIZE, 4,
				GLX_BLUE_SIZE, 4,
				GLX_ALPHA_SIZE, Params.WithAlphaChannel?1:0,
				GLX_DEPTH_SIZE, Params.ZBufferBits, //10,11
				GLX_DOUBLEBUFFER, Params.Doublebuffer?True:False,
				GLX_STENCIL_SIZE, Params.Stencilbuffer?1:0,
#if defined(GLX_VERSION_1_4) && defined(GLX_SAMPLE_BUFFERS) // we need to check the extension string!
				GLX_SAMPLE_BUFFERS, 1,
				GLX_SAMPLES, Params.AntiAlias, // 18,19
#elif defined(GLX_ARB_multisample)
				GLX_SAMPLE_BUFFERS_ARB, 1,
				GLX_SAMPLES_ARB, Params.AntiAlias, // 18,19
#elif defined(GLX_SGIS_multisample)
				GLX_SAMPLE_BUFFERS_SGIS, 1,
				GLX_SAMPLES_SGIS, Params.AntiAlias, // 18,19
#endif
//#ifdef GL_ARB_framebuffer_sRGB
//					GLX_FRAMEBUFFER_SRGB_CAPABLE_ARB, Params.HandleSRGB,
//#elif defined(GL_EXT_framebuffer_sRGB)
//					GLX_FRAMEBUFFER_SRGB_CAPABLE_EXT, Params.HandleSRGB,
//#endif
				GLX_STEREO, Params.Stereobuffer?True:False,
				None
			};

			GLXFBConfig *configList=0;
			int nitems=0;
			if (Params.AntiAlias<2)
			{
				visualAttrBuffer[17] = 0;
				visualAttrBuffer[19] = 0;
			}
			// first round with unchanged values
			{
				configList=glxChooseFBConfig(display, screennr, visualAttrBuffer,&nitems);
				if (!configList && Params.AntiAlias)
				{
					while (!configList && (visualAttrBuffer[19]>1))
					{
						visualAttrBuffer[19] -= 1;
						configList=glxChooseFBConfig(display, screennr, visualAttrBuffer,&nitems);
					}
					if (!configList)
					{
						visualAttrBuffer[17] = 0;
						visualAttrBuffer[19] = 0;
						configList=glxChooseFBConfig(display, screennr, visualAttrBuffer,&nitems);
						if (configList)
						{
							os::Printer::log("No FSAA available.", ELL_WARNING);
							Params.AntiAlias=0;
						}
						else
						{
							//reenable multisampling
							visualAttrBuffer[17] = 1;
							visualAttrBuffer[19] = Params.AntiAlias;
						}
					}
				}
			}
			// Next try with flipped stencil buffer value
			// If the first round was with stencil flag it's now without
			// Other way round also makes sense because some configs
			// only have depth buffer combined with stencil buffer
			if (!configList)
			{
				if (Params.Stencilbuffer)
					os::Printer::log("No stencilbuffer available, disabling stencil shadows.", ELL_WARNING);
				Params.Stencilbuffer = !Params.Stencilbuffer;
				visualAttrBuffer[15]=Params.Stencilbuffer?1:0;

				configList=glxChooseFBConfig(display, screennr, visualAttrBuffer,&nitems);
				if (!configList && Params.AntiAlias)
				{
					while (!configList && (visualAttrBuffer[19]>1))
					{
						visualAttrBuffer[19] -= 1;
						configList=glxChooseFBConfig(display, screennr, visualAttrBuffer,&nitems);
					}
					if (!configList)
					{
						visualAttrBuffer[17] = 0;
						visualAttrBuffer[19] = 0;
						configList=glxChooseFBConfig(display, screennr, visualAttrBuffer,&nitems);
						if (configList)
						{
							os::Printer::log("No FSAA available.", ELL_WARNING);
							Params.AntiAlias=0;
						}
						else
						{
							//reenable multisampling
							visualAttrBuffer[17] = 1;
							visualAttrBuffer[19] = Params.AntiAlias;
						}
					}
				}
			}
			// Next try without double buffer
			if (!configList && Params.Doublebuffer)
			{
				os::Printer::log("No doublebuffering available.", ELL_WARNING);
				Params.Doublebuffer=false;
				visualAttrBuffer[13] = GLX_DONT_CARE;
				Params.Stencilbuffer = false;
				visualAttrBuffer[15]=0;
				configList=glxChooseFBConfig(display, screennr, visualAttrBuffer,&nitems);
				if (!configList && Params.AntiAlias)
				{
					while (!configList && (visualAttrBuffer[19]>1))
					{
						visualAttrBuffer[19] -= 1;
						configList=glxChooseFBConfig(display, screennr, visualAttrBuffer,&nitems);
					}
					if (!configList)
					{
						visualAttrBuffer[17] = 0;
						visualAttrBuffer[19] = 0;
						configList=glxChooseFBConfig(display, screennr, visualAttrBuffer,&nitems);
						if (configList)
						{
							os::Printer::log("No FSAA available.", ELL_WARNING);
							Params.AntiAlias=0;
						}
						else
						{
							//reenable multisampling
							visualAttrBuffer[17] = 1;
							visualAttrBuffer[19] = Params.AntiAlias;
						}
					}
				}
			}
			if (configList)
			{
				glxFBConfig=configList[0];
				X11Loader::XFree(configList);
#ifdef _IRR_OPENGL_USE_EXTPOINTER_
				typedef XVisualInfo * ( * PFNGLXGETVISUALFROMFBCONFIGPROC) (Display *dpy, GLXFBConfig config);
				PFNGLXGETVISUALFROMFBCONFIGPROC glxGetVisualFromFBConfig= (PFNGLXGETVISUALFROMFBCONFIGPROC)loadFunction("glXGetVisualFromFBConfig");
				if (glxGetVisualFromFBConfig)
					VisualInfo = glxGetVisualFromFBConfig(display,(GLXFBConfig)glxFBConfig);
#else
					VisualInfo = glXGetVisualFromFBConfig(display,(GLXFBConfig)glxFBConfig);
#endif
			}
		}
		else
#endif
		{
			if(Params.DriverType != irr::video::E_DRIVER_TYPE::EDT_OPENGL) {
				os::Printer::log("Missing extensions to create GLES rendering context via GLX.", ELL_WARNING);
				return;
			}
			// attribute array for the draw buffer
			int visualAttrBuffer[] =
			{
				GLX_RGBA, GLX_USE_GL,
				GLX_RED_SIZE, 4,
				GLX_GREEN_SIZE, 4,
				GLX_BLUE_SIZE, 4,
				GLX_ALPHA_SIZE, Params.WithAlphaChannel?1:0,
				GLX_DEPTH_SIZE, Params.ZBufferBits,
				GLX_STENCIL_SIZE, Params.Stencilbuffer?1:0, // 12,13
				// The following attributes have no flags, but are
				// either present or not. As a no-op we use
				// GLX_USE_GL, which is silently ignored by glXChooseVisual
				Params.Doublebuffer?GLX_DOUBLEBUFFER:GLX_USE_GL, // 14
				Params.Stereobuffer?GLX_STEREO:GLX_USE_GL, // 15
//#ifdef GL_ARB_framebuffer_sRGB
//					Params.HandleSRGB?GLX_FRAMEBUFFER_SRGB_CAPABLE_ARB:GLX_USE_GL,
//#elif defined(GL_EXT_framebuffer_sRGB)
//					Params.HandleSRGB?GLX_FRAMEBUFFER_SRGB_CAPABLE_EXT:GLX_USE_GL,
//#endif
				None
			};

			VisualInfo = pglXChooseVisual(display, screennr, visualAttrBuffer);
			if (!VisualInfo)
			{
				if (Params.Stencilbuffer)
					os::Printer::log("No stencilbuffer available, disabling.", ELL_WARNING);
				Params.Stencilbuffer = !Params.Stencilbuffer;
				visualAttrBuffer[13]=Params.Stencilbuffer?1:0;

				VisualInfo = pglXChooseVisual(display, screennr, visualAttrBuffer);
				if (!VisualInfo && Params.Doublebuffer)
				{
					os::Printer::log("No doublebuffering available.", ELL_WARNING);
					Params.Doublebuffer=false;
					visualAttrBuffer[14] = GLX_USE_GL;
					VisualInfo = pglXChooseVisual(display, screennr, visualAttrBuffer);
				}
			}
		}
	}
	else
		os::Printer::log("No GLX support available. OpenGL driver will not work.", ELL_WARNING);
}

CGLXManager::~CGLXManager()
{
#ifdef _IRR_X11_DYNAMIC_LOAD_
	if(LibGLX)
		dlclose(LibGLX);
	if(LibGL)
		dlclose(LibGL);
#endif
}

bool CGLXManager::initialize(const SIrrlichtCreationParameters& params, const SExposedVideoData& videodata)
{
#ifdef _IRR_X11_DYNAMIC_LOAD_
	if(LibGLX == 0)
		return false;
#endif
	// store params
	Params=params;

	// set display
	CurrentContext.OpenGLLinux.X11Display=videodata.OpenGLLinux.X11Display;

	// now get new window
	CurrentContext.OpenGLLinux.X11Window=videodata.OpenGLLinux.X11Window;
	if (!PrimaryContext.OpenGLLinux.X11Window)
	{
		PrimaryContext.OpenGLLinux.X11Window=CurrentContext.OpenGLLinux.X11Window;
	}

	return true;
}

void CGLXManager::terminate()
{
	memset(&CurrentContext, 0, sizeof(CurrentContext));
}

bool CGLXManager::generateSurface()
{
	if (glxFBConfig)
	{
		GlxWin = pglXCreateWindow((Display*)CurrentContext.OpenGLLinux.X11Display,(GLXFBConfig)glxFBConfig,CurrentContext.OpenGLLinux.X11Window,NULL);
		if (!GlxWin)
		{
			os::Printer::log("Could not create GLX window.", ELL_WARNING);
			return false;
		}

		CurrentContext.OpenGLLinux.X11Window=GlxWin;
	}
	return true;
}

void CGLXManager::destroySurface()
{
	if (GlxWin)
		pglXDestroyWindow((Display*)CurrentContext.OpenGLLinux.X11Display, GlxWin);
}

bool CGLXManager::generateContext()
{
	GLXContext context;

	if(pglXCreateContextAttribsARB && glxFBConfig) {
		const int* iAttribs;
		// with 3.0 all available profiles should be usable, higher versions impose restrictions
		// we need at least 1.1
		const int openGLAttribs[] =
		{
			GLX_RENDER_TYPE, GLX_RGBA_TYPE,
			GLX_CONTEXT_MAJOR_VERSION_ARB, 1,
			GLX_CONTEXT_MINOR_VERSION_ARB, 1,
			//		GLX_CONTEXT_FLAGS_ARB, GLX_CONTEXT_DEBUG_BIT_ARB,	// enable to get a debug context (depends on driver if that does anything)
			0
		};
		const int openGLES1Attribs[] =
		{
			GLX_RENDER_TYPE, GLX_RGBA_TYPE,
			GLX_CONTEXT_MAJOR_VERSION_ARB, 1,
			GLX_CONTEXT_MINOR_VERSION_ARB, 1,
			GLX_CONTEXT_PROFILE_MASK_ARB, GLX_CONTEXT_ES_PROFILE_BIT_EXT,
			0
		};
		const int openGLES2Attribs[] =
		{
			GLX_RENDER_TYPE, GLX_RGBA_TYPE,
			GLX_CONTEXT_MAJOR_VERSION_ARB, 2,
			GLX_CONTEXT_MINOR_VERSION_ARB, 0,
			GLX_CONTEXT_PROFILE_MASK_ARB, GLX_CONTEXT_ES_PROFILE_BIT_EXT,
			0
		};
		switch(Params.DriverType) {
		case irr::video::E_DRIVER_TYPE::EDT_OPENGL:
		{
			iAttribs = openGLAttribs;
			break;
		}
		case irr::video::E_DRIVER_TYPE::EDT_OGLES1:
		{
			iAttribs = openGLES1Attribs;
			break;
		}
		case irr::video::E_DRIVER_TYPE::EDT_OGLES2:
		{
			iAttribs = openGLES2Attribs;
			break;
		}
		default:
			os::Printer::log("Invalid driver type.", ELL_ERROR);
			return false;
		}

		context = pglXCreateContextAttribsARB((Display*)CurrentContext.OpenGLLinux.X11Display, (GLXFBConfig)glxFBConfig, NULL, True, iAttribs);
		if (!context)
		{
			os::Printer::log("Could not create GLX rendering context.", ELL_WARNING);
			return false;
		}
	}
	else if (glxFBConfig)
	{
		if(Params.DriverType != irr::video::E_DRIVER_TYPE::EDT_OPENGL)
		{
			os::Printer::log("Missing extensions to create GLES rendering context via GLX.", ELL_WARNING);
			return false;
		}
		if (GlxWin)
		{
			// create glx context
			context = pglXCreateNewContext((Display*)CurrentContext.OpenGLLinux.X11Display, (GLXFBConfig)glxFBConfig, GLX_RGBA_TYPE, NULL, True);
			if (!context)
			{
				os::Printer::log("Could not create GLX rendering context.", ELL_WARNING);
				return false;
			}
		}
		else
		{
			os::Printer::log("GLX window was not properly created.", ELL_WARNING);
			return false;
		}
	}
	else
	{
		context = pglXCreateContext((Display*)CurrentContext.OpenGLLinux.X11Display, VisualInfo, NULL, True);
		if (!context)
		{
			os::Printer::log("Could not create GLX rendering context.", ELL_WARNING);
			return false;
		}
	}
	CurrentContext.OpenGLLinux.X11Context=context;
	return true;
}

const SExposedVideoData& CGLXManager::getContext() const
{
	return CurrentContext;
}

bool CGLXManager::activateContext(const SExposedVideoData& videoData, bool restorePrimaryOnZero)
{
	//TODO: handle restorePrimaryOnZero

	if (videoData.OpenGLLinux.X11Window)
	{
		if (videoData.OpenGLLinux.X11Display && videoData.OpenGLLinux.X11Context)
		{
			if (!pglXMakeCurrent((Display*)videoData.OpenGLLinux.X11Display, videoData.OpenGLLinux.X11Window, (GLXContext)videoData.OpenGLLinux.X11Context))
			{
				os::Printer::log("Context activation failed.");
				return false;
			}
			else
			{
				CurrentContext.OpenGLLinux.X11Window = videoData.OpenGLLinux.X11Window;
				CurrentContext.OpenGLLinux.X11Display = videoData.OpenGLLinux.X11Display;
			}
		}
		else
		{
			// in case we only got a window ID, try with the existing values for display and context
			if (!pglXMakeCurrent((Display*)PrimaryContext.OpenGLLinux.X11Display, videoData.OpenGLLinux.X11Window, (GLXContext)PrimaryContext.OpenGLLinux.X11Context))
			{
				os::Printer::log("Context activation failed.");
				return false;
			}
			else
			{
				CurrentContext.OpenGLLinux.X11Window = videoData.OpenGLLinux.X11Window;
				CurrentContext.OpenGLLinux.X11Display = PrimaryContext.OpenGLLinux.X11Display;
			}
		}
	}
	else if (!restorePrimaryOnZero && !videoData.OpenGLLinux.X11Window && !videoData.OpenGLLinux.X11Display)
	{
		if (!pglXMakeCurrent((Display*)PrimaryContext.OpenGLLinux.X11Display, None, NULL))
		{
			os::Printer::log("Render Context reset failed.");
			return false;
		}
		CurrentContext.OpenGLLinux.X11Window = 0;
		CurrentContext.OpenGLLinux.X11Display = 0;
	}
	// set back to main context
	else if (CurrentContext.OpenGLLinux.X11Display != PrimaryContext.OpenGLLinux.X11Display)
	{
		if (!pglXMakeCurrent((Display*)PrimaryContext.OpenGLLinux.X11Display, PrimaryContext.OpenGLLinux.X11Window, (GLXContext)PrimaryContext.OpenGLLinux.X11Context))
		{
			os::Printer::log("Context activation failed.");
			return false;
		}
		else
		{
			CurrentContext = PrimaryContext;
		}
	}
	return true;
}

void CGLXManager::destroyContext()
{
	if (CurrentContext.OpenGLLinux.X11Context)
	{
		if (GlxWin)
		{
			if (!pglXMakeContextCurrent((Display*)CurrentContext.OpenGLLinux.X11Display, None, None, NULL))
				os::Printer::log("Could not release glx context.", ELL_WARNING);
		}
		else
		{
			if (!pglXMakeCurrent((Display*)CurrentContext.OpenGLLinux.X11Display, None, NULL))
				os::Printer::log("Could not release glx context.", ELL_WARNING);
		}
		pglXDestroyContext((Display*)CurrentContext.OpenGLLinux.X11Display, (GLXContext)CurrentContext.OpenGLLinux.X11Context);
	}
}

bool CGLXManager::swapBuffers()
{
	pglXSwapBuffers((Display*)CurrentContext.OpenGLLinux.X11Display, CurrentContext.OpenGLLinux.X11Window);
	return true;
}

void CGLXManager::swapInterval(int interval)
{
	if(pGlxSwapIntervalEXT) {
		Display *dpy = (Display*)CurrentContext.OpenGLLinux.X11Display;
		GLXDrawable drawable = CurrentContext.OpenGLLinux.X11Window;
		pGlxSwapIntervalEXT(dpy, drawable, interval);
	} else if (pGlxSwapIntervalMESA) {
		pGlxSwapIntervalMESA(interval);
	} else if (pGlxSwapIntervalSGI) {
		pGlxSwapIntervalSGI(interval);
	}
}

void* CGLXManager::loadFunction(const char* function_name)
{
	void* ret = nullptr;
	if(pglXGetProcAddress)
		ret = (void*)(function_cast<__GLXextFuncPtr(*)(const GLubyte*)>(pglXGetProcAddress))((const GLubyte*)function_name);
#ifdef _IRR_X11_DYNAMIC_LOAD_
	if(!ret && LibGLX)
		ret = dlsym(LibGLX, function_name);
	if(!ret && LibGL)
		ret = dlsym(LibGL, function_name);
#endif
	return ret;
}

void CGLXManager::getGlxExtensions() {
	auto display = (Display*)PrimaryContext.OpenGLLinux.X11Display;
	core::stringc extensions = pglXQueryExtensionsString(display, DefaultScreen(display));

	const u32 size = extensions.size() + 1;
	c8* str = new c8[size];
	strncpy(str, extensions.c_str(), extensions.size());
	str[extensions.size()] = ' ';
	c8* p = str;

	for (u32 i=0; i<size; ++i)
	{
		if (str[i] == ' ')
		{
			str[i] = 0;
			if (*p)
				for (size_t j=0; j<IRR_GLX_Extensions_Count; ++j)
				{
					if (!strcmp(getExtensionString(j), p))
					{
						ExtensionAvailable[j] = true;
						break;
					}
				}

			p = p + strlen(p) + 1;
		}
	}

	delete[] str;

	// Accessing the correct function is quite complex
	// All libraries should support the ARB version, however
	// since GLX 1.4 the non-ARB version is the official one
	// So we have to check the runtime environment and
	// choose the proper symbol
#ifdef _IRR_X11_DYNAMIC_LOAD_
#define LOAD(name) loadFunction(#name)
#else
#define LOAD(name) name
#endif
#if defined(GLX_VERSION_1_4)
	if((major > 1) || (minor > 3))
		pglXGetProcAddress = function_cast<pglXGetProcAddress_t>(LOAD(glXGetProcAddress));
	else
#endif // workaround
		if(ExtensionAvailable[IRR_GLX_ARB_get_proc_address])
			pglXGetProcAddress = function_cast<pglXGetProcAddress_t>(LOAD(glXGetProcAddressARB));

#ifdef _IRR_X11_DYNAMIC_LOAD_
	if(!pglXGetProcAddress) {
		LibGL = dlopen("libGL.so", RTLD_LAZY);
		if(!LibGL)
			LibGL = dlopen("libGL.so.1", RTLD_LAZY);
		if(!LibGL) {
			dlclose(LibGLX);
			os::Printer::log("Failed to load LibGL.so", ELL_ERROR);
			return;
		}
	}
#endif

	if(ExtensionAvailable[IRR_GLX_EXT_swap_control]) {
		pGlxSwapIntervalEXT = function_cast<PFNGLXSWAPINTERVALEXTPROC>(loadFunction("glXSwapIntervalEXT"));
	} else if(ExtensionAvailable[IRR_GLX_MESA_swap_control]) {
		pGlxSwapIntervalMESA = function_cast<PFNGLXSWAPINTERVALMESAPROC>(loadFunction("glXSwapIntervalMESA"));
	} else if(ExtensionAvailable[IRR_GLX_SGI_swap_control]) {
		pGlxSwapIntervalSGI = function_cast<PFNGLXSWAPINTERVALSGIPROC>(loadFunction("glXSwapIntervalSGI"));
	}

	if(ExtensionAvailable[IRR_GLX_ARB_create_context] && ExtensionAvailable[IRR_GLX_ARB_create_context_profile]) {
		pglXCreateContextAttribsARB = function_cast<PFNGLXCREATECONTEXTATTRIBSARBPROC>(loadFunction("glXCreateContextAttribsARB"));
	}
}

}
}

#endif

