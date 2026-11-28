project('irrlicht', 'cpp', 'c',
	license : 'AGPL-3.0-or-later',
	default_options : ['cpp_std=c++17', 'c_std=c99', 'warning_level=0', 'cpp_rtti=false'],
	version : '1.9.0',
	meson_version : '>= 1.3.0',
)

#meson doesn't pass no-rtti flag to objcpp sources
if get_option('cpp_rtti') == false
	add_project_arguments('-fno-rtti', language: 'objcpp')
endif


irrlicht_inc = [include_directories('./include')]

sdl_system = host_machine.system() == 'haiku'

subdir('source/Irrlicht')
