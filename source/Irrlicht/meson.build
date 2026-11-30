subdir('aesGladman')
subdir('lzma')

if not get_option('bundled-deps')
	zlib_dep = dependency('zlib', required: false)
	bzip2_dep = dependency('bzip2', required: false)
	png_dep = dependency('libpng', required: false)
	jpeg_dep = dependency('libjpeg', required: false)
else
	zlib_dep = dependency('', required: false)
	bzip2_dep = dependency('', required: false)
	png_dep = dependency('', required: false)
	jpeg_dep = dependency('', required: false)
endif

irrlicht_defines = []

if zlib_dep.found()
	irrlicht_defines += ['-DNO_IRR_USE_NON_SYSTEM_ZLIB_']
else
	subdir('zlib')
endif

if bzip2_dep.found()
	irrlicht_defines += ['-DNO_IRR_USE_NON_SYSTEM_BZLIB_']
else
	subdir('bzip2')
endif

if png_dep.found()
	irrlicht_defines += ['-DNO_IRR_USE_NON_SYSTEM_LIB_PNG_']
else
	subdir('libpng')
endif

if jpeg_dep.found()
	irrlicht_defines += ['-DNO_IRR_USE_NON_SYSTEM_JPEG_LIB_']
else
	subdir('jpeglib')
endif

irrlicht_deps = [
	aes_dep,
	lzma_dep,
	zlib_dep,
	bzip2_dep,
	png_dep,
	jpeg_dep,
]

irrlicht_sources = [
	'./C3DSMeshFileLoader.cpp',
	'./CAnimatedMeshHalfLife.cpp',
	'./CAnimatedMeshMD2.cpp',
	'./CAnimatedMeshMD3.cpp',
	'./CAnimatedMeshSceneNode.cpp',
	'./CAttributes.cpp',
	'./CB3DMeshFileLoader.cpp',
	'./CB3DMeshWriter.cpp',
	'./CBSPMeshFileLoader.cpp',
	'./CBillboardSceneNode.cpp',
	'./CBoneSceneNode.cpp',
	'./CBurningShader_Raster_Reference.cpp',
	'./CCSMLoader.cpp',
	'./CCameraSceneNode.cpp',
	'./CColladaFileLoader.cpp',
	'./CColladaMeshWriter.cpp',
	'./CColorConverter.cpp',
	'./CCubeSceneNode.cpp',
	'./CD3D9Driver.cpp',
	'./CD3D9HLSLMaterialRenderer.cpp',
	'./CD3D9NormalMapRenderer.cpp',
	'./CD3D9ParallaxMapRenderer.cpp',
	'./CD3D9RenderTarget.cpp',
	'./CD3D9ShaderMaterialRenderer.cpp',
	'./CD3D9Texture.cpp',
	'./CDMFLoader.cpp',
	'./CDefaultGUIElementFactory.cpp',
	'./CDefaultSceneNodeAnimatorFactory.cpp',
	'./CDefaultSceneNodeFactory.cpp',
	'./CDepthBuffer.cpp',
	'./CDummyTransformationSceneNode.cpp',
	'./CEGLManager.cpp',
	'./CEmptySceneNode.cpp',
	'./CFPSCounter.cpp',
	'./CFileList.cpp',
	'./CFileSystem.cpp',
	'./CGLXManager.cpp',
	'./CGUIButton.cpp',
	'./CGUICheckBox.cpp',
	'./CGUIColorSelectDialog.cpp',
	'./CGUIComboBox.cpp',
	'./CGUIContextMenu.cpp',
	'./CGUIEditBox.cpp',
	'./CGUIEnvironment.cpp',
	'./CGUIFileOpenDialog.cpp',
	'./CGUIFont.cpp',
	'./CGUIImage.cpp',
	'./CGUIImageList.cpp',
	'./CGUIInOutFader.cpp',
	'./CGUIListBox.cpp',
	'./CGUIMenu.cpp',
	'./CGUIMeshViewer.cpp',
	'./CGUIMessageBox.cpp',
	'./CGUIModalScreen.cpp',
	'./CGUIProfiler.cpp',
	'./CGUIScrollBar.cpp',
	'./CGUISkin.cpp',
	'./CGUISpinBox.cpp',
	'./CGUISpriteBank.cpp',
	'./CGUIStaticText.cpp',
	'./CGUITabControl.cpp',
	'./CGUITable.cpp',
	'./CGUIToolBar.cpp',
	'./CGUITreeView.cpp',
	'./CGUIWindow.cpp',
	'./CGeometryCreator.cpp',
	'./CImage.cpp',
	'./CImageLoaderBMP.cpp',
	'./CImageLoaderDDS.cpp',
	'./CImageLoaderJPG.cpp',
	'./CImageLoaderPCX.cpp',
	'./CImageLoaderPNG.cpp',
	'./CImageLoaderPPM.cpp',
	'./CImageLoaderPSD.cpp',
	'./CImageLoaderPVR.cpp',
	'./CImageLoaderRGB.cpp',
	'./CImageLoaderTGA.cpp',
	'./CImageLoaderWAL.cpp',
	'./CImageWriterBMP.cpp',
	'./CImageWriterJPG.cpp',
	'./CImageWriterPCX.cpp',
	'./CImageWriterPNG.cpp',
	'./CImageWriterPPM.cpp',
	'./CImageWriterPSD.cpp',
	'./CImageWriterTGA.cpp',
	'./CIrrDeviceConsole.cpp',
	'./CIrrDeviceFB.cpp',
	'./CIrrDeviceLinux.cpp',
	'./CIrrDeviceSDL.cpp',
	'./CIrrDeviceSDL2.cpp',
	'./CIrrDeviceSDL3.cpp',
	'./CIrrDeviceStub.cpp',
	'./CIrrDeviceWayland.cpp',
	'./CIrrDeviceWin32.cpp',
	'./CIrrDeviceWin32WindowsVersionWMI.cpp',
	'./CIrrMeshFileLoader.cpp',
	'./CIrrMeshWriter.cpp',
	'./CLMTSMeshFileLoader.cpp',
	'./CLWOMeshFileLoader.cpp',
	'./CLightSceneNode.cpp',
	'./CLimitReadFile.cpp',
	'./CLogger.cpp',
	'./CMD2MeshFileLoader.cpp',
	'./CMD3MeshFileLoader.cpp',
	'./CMS3DMeshFileLoader.cpp',
	'./CMY3DMeshFileLoader.cpp',
	'./CMemoryFile.cpp',
	'./CMeshCache.cpp',
	'./CMeshManipulator.cpp',
	'./CMeshSceneNode.cpp',
	'./CMeshTextureLoader.cpp',
	'./CMetaTriangleSelector.cpp',
	'./CMountPointReader.cpp',
	'./CNPKReader.cpp',
	'./CNullDriver.cpp',
	'./COBJMeshFileLoader.cpp',
	'./COBJMeshWriter.cpp',
	'./COCTLoader.cpp',
	'./COGLES2BaseFunctionsHandler.cpp',
	'./COGLES2Driver.cpp',
	'./COGLES2ExtensionHandler.cpp',
	'./COGLES2FixedPipelineRenderer.cpp',
	'./COGLES2MaterialRenderer.cpp',
	'./COGLES2NormalMapRenderer.cpp',
	'./COGLES2ParallaxMapRenderer.cpp',
	'./COGLES2Renderer2D.cpp',
	'./COGLES2StaticShaders.cpp',
	'./COGLESBaseFunctionsHandler.cpp',
	'./COGLESDriver.cpp',
	'./COGLESExtensionHandler.cpp',
	'./COctreeSceneNode.cpp',
	'./COctreeTriangleSelector.cpp',
	'./COgreMeshFileLoader.cpp',
	'./COpenGLBaseFunctionsHandler.cpp',
	'./COpenGLCacheHandler.cpp',
	'./COpenGLDriver.cpp',
	'./COpenGLExtensionHandler.cpp',
	'./COpenGLNormalMapRenderer.cpp',
	'./COpenGLParallaxMapRenderer.cpp',
	'./COpenGLSLMaterialRenderer.cpp',
	'./COpenGLShaderMaterialRenderer.cpp',
	'./COSOperator.cpp',
	'./COSOperatorLinux.cpp',
	'./COSOperatorPosix.cpp',
	'./COSOperatorSDL2.cpp',
	'./COSOperatorSDL3.cpp',
	'./COSOperatorWayland.cpp',
	'./COSOperatorWindows.cpp',
	'./CPLYMeshFileLoader.cpp',
	'./CPLYMeshWriter.cpp',
	'./CPakReader.cpp',
	'./CParticleAnimatedMeshSceneNodeEmitter.cpp',
	'./CParticleAttractionAffector.cpp',
	'./CParticleBoxEmitter.cpp',
	'./CParticleCylinderEmitter.cpp',
	'./CParticleFadeOutAffector.cpp',
	'./CParticleGravityAffector.cpp',
	'./CParticleMeshEmitter.cpp',
	'./CParticlePointEmitter.cpp',
	'./CParticleRingEmitter.cpp',
	'./CParticleRotationAffector.cpp',
	'./CParticleScaleAffector.cpp',
	'./CParticleSphereEmitter.cpp',
	'./CParticleSystemSceneNode.cpp',
	'./CProfiler.cpp',
	'./CQ3LevelMesh.cpp',
	'./CQuake3ShaderSceneNode.cpp',
	'./CReadFile.cpp',
	'./CSDL2ContextManager.cpp',
	'./CSDL3ContextManager.cpp',
	'./CSDLContextManager.cpp',
	'./CSMFMeshFileLoader.cpp',
	'./CSTLMeshFileLoader.cpp',
	'./CSTLMeshWriter.cpp',
	'./CSceneCollisionManager.cpp',
	'./CSceneLoaderIrr.cpp',
	'./CSceneManager.cpp',
	'./CSceneNodeAnimatorCameraFPS.cpp',
	'./CSceneNodeAnimatorCameraMaya.cpp',
	'./CSceneNodeAnimatorCollisionResponse.cpp',
	'./CSceneNodeAnimatorDelete.cpp',
	'./CSceneNodeAnimatorFlyCircle.cpp',
	'./CSceneNodeAnimatorFlyStraight.cpp',
	'./CSceneNodeAnimatorFollowSpline.cpp',
	'./CSceneNodeAnimatorRotation.cpp',
	'./CSceneNodeAnimatorTexture.cpp',
	'./CShadowVolumeSceneNode.cpp',
	'./CSkinnedMesh.cpp',
	'./CSkyBoxSceneNode.cpp',
	'./CSkyDomeSceneNode.cpp',
	'./CSoftwareDriver.cpp',
	'./CSoftwareDriver2.cpp',
	'./CSoftwareTexture.cpp',
	'./CSoftwareTexture2.cpp',
	'./CSphereSceneNode.cpp',
	'./CTRFlat.cpp',
	'./CTRFlatWire.cpp',
	'./CTRGouraud.cpp',
	'./CTRGouraud2.cpp',
	'./CTRGouraudAlpha2.cpp',
	'./CTRGouraudAlphaNoZ2.cpp',
	'./CTRGouraudNoZ2.cpp',
	'./CTRGouraudWire.cpp',
	'./CTRNormalMap.cpp',
	'./CTRStencilShadow.cpp',
	'./CTRTextureBlend.cpp',
	'./CTRTextureDetailMap2.cpp',
	'./CTRTextureFlat.cpp',
	'./CTRTextureFlatWire.cpp',
	'./CTRTextureGouraud.cpp',
	'./CTRTextureGouraud2.cpp',
	'./CTRTextureGouraudAdd.cpp',
	'./CTRTextureGouraudAdd2.cpp',
	'./CTRTextureGouraudAddNoZ2.cpp',
	'./CTRTextureGouraudAlpha.cpp',
	'./CTRTextureGouraudAlphaNoZ.cpp',
	'./CTRTextureGouraudNoZ.cpp',
	'./CTRTextureGouraudNoZ2.cpp',
	'./CTRTextureGouraudVertexAlpha2.cpp',
	'./CTRTextureGouraudWire.cpp',
	'./CTRTextureLightMap2_Add.cpp',
	'./CTRTextureLightMap2_M1.cpp',
	'./CTRTextureLightMap2_M2.cpp',
	'./CTRTextureLightMap2_M4.cpp',
	'./CTRTextureLightMapGouraud2_M4.cpp',
	'./CTRTextureWire2.cpp',
	'./CTR_transparent_reflection_2_layer.cpp',
	'./CTarReader.cpp',
	'./CTerrainSceneNode.cpp',
	'./CTerrainTriangleSelector.cpp',
	'./CTextSceneNode.cpp',
	'./CTriangleBBSelector.cpp',
	'./CTriangleSelector.cpp',
	'./CVideoModeList.cpp',
	'./CVolumeLightSceneNode.cpp',
	'./CWADReader.cpp',
	'./CWGLManager.cpp',
	'./CWaterSurfaceSceneNode.cpp',
	'./CWebGL1Driver.cpp',
	'./CWin32DropTarget.cpp',
	'./CWriteFile.cpp',
	'./CXMLReader.cpp',
	'./CXMLWriter.cpp',
	'./CXMeshFileLoader.cpp',
	'./CZBuffer.cpp',
	'./CZipReader.cpp',
	'./DbusLoader.cpp',
	'./IBurningShader.cpp',
	'./LibX11Loader.cpp',
	'./LibdecorLoader.cpp',
	'./burning_shader_color.cpp',
	'./cursor_shape_v1_protocol.cpp',
	'./irrXML.cpp',
	'./Irrlicht.cpp',
	'./leakHunter.cpp',
	'./org_kde_kwin_server_decoration_manager_client_protocol.cpp',
	'./os.cpp',
	'./utf8.cpp',
	'./xdg_decoration_unstable_v1_protocol.c',
	'./xdg_shell_protocol.cpp',
	'./ztext_input_unstable_v3_client_protocol.cpp',
	'./zxdg_shell_unstable_v6_client_protocol.cpp',
]

irrlicht_defines += [
	'-DGL_SILENCE_DEPRECATION',
	'-DNO_IRR_COMPILE_WITH_CONSOLE_DEVICE_',
	'-DNO_IRR_COMPILE_WITH_DIRECT3D_8_',
	'-DNO_IRR_COMPILE_WITH_DIRECTINPUT_JOYSTICK_',
	'-DNO_IRR_COMPILE_WITH_JOYSTICK_EVENTS_',
	'-DNO_IRR_COMPILE_WITH_SOFTWARE_',
	'-DNO_IRR_COMPILE_WITH_BURNINGSVIDEO_',
	'-DNO_IRR_COMPILE_WITH_IRR_SCENE_LOADER_',
	'-DNO_IRR_COMPILE_WITH_SKINNED_MESH_SUPPORT_',
	'-DNO_IRR_COMPILE_WITH_IRR_MESH_LOADER_',
	'-DNO_IRR_COMPILE_WITH_HALFLIFE_LOADER_',
	'-DNO_IRR_COMPILE_WITH_MD2_LOADER_',
	'-DNO_IRR_COMPILE_WITH_MD3_LOADER_',
	'-DNO_IRR_COMPILE_WITH_3DS_LOADER_',
	'-DNO_IRR_COMPILE_WITH_COLLADA_LOADER_',
	'-DNO_IRR_COMPILE_WITH_CSM_LOADER_',
	'-DNO_IRR_COMPILE_WITH_BSP_LOADER_',
	'-DNO_IRR_COMPILE_WITH_DMF_LOADER_',
	'-DNO_IRR_COMPILE_WITH_LMTS_LOADER_',
	'-DNO_IRR_COMPILE_WITH_MY3D_LOADER_',
	'-DNO_IRR_COMPILE_WITH_OBJ_LOADER_',
	'-DNO_IRR_COMPILE_WITH_OCT_LOADER_',
	'-DNO_IRR_COMPILE_WITH_LWO_LOADER_',
	'-DNO_IRR_COMPILE_WITH_STL_LOADER_',
	'-DNO_IRR_COMPILE_WITH_PLY_LOADER_',
	'-DNO_IRR_COMPILE_WITH_SMF_LOADER_',
	'-DNO_IRR_COMPILE_WITH_IRR_WRITER_',
	'-DNO_IRR_COMPILE_WITH_COLLADA_WRITER_',
	'-DNO_IRR_COMPILE_WITH_STL_WRITER_',
	'-DNO_IRR_COMPILE_WITH_OBJ_WRITER_',
	'-DNO_IRR_COMPILE_WITH_PLY_WRITER_',
	'-DNO_IRR_COMPILE_WITH_PCX_LOADER_',
	'-DNO_IRR_COMPILE_WITH_PPM_LOADER_',
	'-DNO_IRR_COMPILE_WITH_PSD_LOADER_',
	'-DNO_IRR_COMPILE_WITH_TGA_LOADER_',
	'-DNO_IRR_COMPILE_WITH_WAL_LOADER_',
	'-DNO_IRR_COMPILE_WITH_LMP_LOADER_',
	'-DNO_IRR_COMPILE_WITH_RGB_LOADER_',
	'-DNO_IRR_COMPILE_WITH_PCX_WRITER_',
	'-DNO_IRR_COMPILE_WITH_PPM_WRITER_',
	'-DNO_IRR_COMPILE_WITH_PSD_WRITER_',
	'-DNO_IRR_COMPILE_WITH_TGA_WRITER_',
	'-DNO__IRR_COMPILE_WITH_PAK_ARCHIVE_LOADER_',
	'-DNO__IRR_COMPILE_WITH_NPK_ARCHIVE_LOADER_',
	'-DNO__IRR_COMPILE_WITH_WAD_ARCHIVE_LOADER_',
]

sdl_option = get_option('sdl-version')

if sdl_system or sdl_option.length() != 0
	if sdl_option.length() != 0
		sdl_dep = dependency(sdl_option.get(0))
	else
		sdl_dep = dependency('sdl3', 'sdl2', 'sdl')
	endif
	if sdl_dep.name() == 'sdl3'
		irrlicht_defines += [
			'-D_IRR_COMPILE_WITH_SDL3_DEVICE_',
		]
	elif sdl_dep.name() == 'sdl2'
		irrlicht_defines += [
			'-D_IRR_COMPILE_WITH_SDL2_DEVICE_',
		]
	else
		irrlicht_defines += [
			'-D_IRR_COMPILE_WITH_SDL_DEVICE_',
		]
	endif
	irrlicht_deps += sdl_dep
endif

if host_machine.system() == 'darwin'
	irrlicht_deps += dependency('appleframeworks', modules: 'Foundation')
	add_languages('objcpp', native: false)
	add_languages('objc', native: false)
	if host_machine.subsystem().startswith('ios')
		irrlicht_deps += dependency('appleframeworks', modules: 'Security')
		irrlicht_deps += dependency('appleframeworks', modules: 'UIKit')
		irrlicht_deps += dependency('appleframeworks', modules: 'CoreMotion')
		irrlicht_deps += dependency('appleframeworks', modules: 'OpenGLES')
		irrlicht_deps += dependency('appleframeworks', modules: 'QuartzCore')
		irrlicht_defines += [
			'-D_IRR_COMPILE_WITH_IOS_DEVICE_',
			'-D_IRR_COMPILE_WITH_EAGL_MANAGER_',
		]
		irrlicht_sources += [
			'./CIrrDeviceiOS.mm',
			'./CEAGLManager.mm',
		]
	else
		irrlicht_deps += dependency('gl')
		irrlicht_deps += dependency('appleframeworks', modules: 'AppKit')
		irrlicht_sources += [
			'./CIrrDeviceOSX.mm',
			'./COSOperatorOSX.mm',
			'./CNSOGLManager.mm',
		]
	endif
endif

irrlicht_public_flags = []
if host_machine.system() == 'windows'
	irrlicht_defines += [
		'-D_IRR_COMPILE_WITH_OGLES1_',
		'-DIRR_COMPILE_WITH_DX9_DEV_PACK',
	]
	cpp = meson.get_compiler('cpp')
	irrlicht_deps += cpp.find_library('opengl32')
	irrlicht_deps += cpp.find_library('imm32')
	irrlicht_deps += cpp.find_library('wbemuuid')
	irrlicht_deps += cpp.find_library('ole32')
	irrlicht_deps += cpp.find_library('oleaut32')
	if get_option('default_library') == 'static'
		irrlicht_public_flags = ['-D_IRR_STATIC_LIB_']
	endif
endif

irrlicht_lib = library(
	'Irrlicht_edopro',
	cpp_args: irrlicht_defines,
	c_args: irrlicht_defines,
	objcpp_args: irrlicht_defines,
	objc_args: irrlicht_defines,
	cpp_static_args: '-D_IRR_STATIC_LIB_',
	include_directories: irrlicht_inc + include_directories('./'),
	sources: irrlicht_sources,
    dependencies: irrlicht_deps,
    install : true,
)

irrlicht_defines += irrlicht_public_flags

irrlicht_dep = declare_dependency(
	link_with: irrlicht_lib,
	include_directories: irrlicht_inc,
	dependencies: irrlicht_deps,
	compile_args: irrlicht_defines,
)
