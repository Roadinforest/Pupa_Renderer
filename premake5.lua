workspace "Pupa_Renderer"
    architecture "x64"

    configurations
    {
        "Debug",
        "Release",
        "Dist",
    }

outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

project "Pupa_Renderer"
    location "Pupa_Renderer"
    kind "ConsoleApp"
    language "C++"

    targetdir ("bin/" ..outputdir.. "/%{prj.name}")
    objdir ("bin-int/" ..outputdir.. "/%{prj.name}")

    files
    {
        "%{prj.name}/src/**.h",
        "%{prj.name}/src/**.cpp",
        "%{prj.name}/utils/**.h",
        "%{prj.name}/utils/**.cpp",
    }

    includedirs
    {
        "%{prj.name}",
    }

    links
    {
    }

    filter "system:windows"
        cppdialect "C++17"
        staticruntime "On"
        systemversion "latest"
        buildoptions { "/EHsc", "/Zc:preprocessor", "/utf-8" }

        -- defines
        -- {
        --     "BH_PLATFORM_WINDOWS",
        --     "BH_ENABLE_ASSERTS"
        -- }

    filter "configurations:Debug"
        buildoptions "/MD"
        defines "BH_DEBUG"
        symbols "On"


    filter "configurations:Release"
        buildoptions "/MD"
        defines "BH_RELEASE"
        optimize "On"

    filter "configurations:Dist"
        buildoptions "/MD"
        defines "BH_DIST"
        optimize "On"
