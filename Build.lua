-- premake5.lua
workspace "SafeNumber"
   architecture "x64"
   configurations { "Debug", "Release", "Dist" }
   startproject "SafeNumber"

   -- Workspace-wide build options for MSVC
   filter "system:windows"
      buildoptions { "/EHsc", "/Zc:preprocessor", "/Zc:__cplusplus" }

OutputDir = "%{cfg.system}-%{cfg.architecture}/%{cfg.buildcfg}"

group "SafeNumber"
	include "SafeNumber/Build-SafeNumber.lua"
group ""

include "Example/Build-Example.lua"
include "Test/Build-Test.lua"