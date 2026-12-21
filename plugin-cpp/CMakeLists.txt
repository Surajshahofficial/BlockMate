cmake_minimum_required(VERSION 3.20)
project(BlockMate VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CB_SDK_DIR "E:/NovaSDK/cb-src/src/include" CACHE PATH "Code::Blocks SDK include dir")
set(CB_SCINTILLA_DIR "E:/NovaSDK/cb-src/src/sdk/wxscintilla/include" CACHE PATH "Code::Blocks wxscintilla include dir")
set(CB_INSTALL_DIR "E:/CodeBlocks" CACHE PATH "Code::Blocks installation dir")
set(WX_INCLUDE_DIR "E:/NovaSDK/wx326/include" CACHE PATH "wxWidgets include dir")
set(WX_SETUP_DIR "E:/NovaSDK/wx326/lib/gcc1420_x64_dll/mswu" CACHE PATH "wxWidgets setup.h dir")
set(WX_DLL_NAME "wxmsw32u_gcc_custom.dll" CACHE STRING "wxWidgets DLL filename")
set(CB_SDK_MINOR "25" CACHE STRING "Code::Blocks PLUGIN_SDK_VERSION_MINOR")

add_library(BlockMate SHARED
    plugin/nova_plugin.cpp
    plugin/nova_plugin.h
    core/nova_types.h
    core/json_mini.cpp
    core/json_mini.h
    core/question_detector.cpp
    core/question_detector.h
    core/context_analyzer.cpp
    core/context_analyzer.h
    core/response_parser.cpp
    core/response_parser.h
    core/ai_engine.cpp
    core/ai_engine.h
    core/task_manager.cpp
    core/task_manager.h
    providers/provider_interface.h
    providers/http_client.cpp
    providers/http_client.h
    providers/openai_compat_provider.cpp
    providers/openai_compat_provider.h
    providers/ollama_provider.cpp
    providers/ollama_provider.h
    providers/local_llama_manager.cpp
    providers/local_llama_manager.h
    editor/editor_manager.cpp
    editor/editor_manager.h
    storage/secret_store.cpp
    storage/secret_store.h
    storage/settings_manager.cpp
    storage/settings_manager.h
    storage/history_manager.cpp
    storage/history_manager.h
    ui/status_manager.cpp
    ui/status_manager.h
    ui/answer_panel.cpp
    ui/answer_panel.h
    ui/settings_panel.cpp
    ui/settings_panel.h
    ui/history_panel.cpp
    ui/history_panel.h
)

set_target_properties(BlockMate PROPERTIES
    PREFIX ""
    SUFFIX ".dll"
)

target_compile_definitions(BlockMate PRIVATE
    __WXMSW__
    WXUSINGDLL
    wxUSE_UNICODE
    BUILDING_PLUGIN
    CB_PRECOMP
    NOPCH
    UNICODE
    _UNICODE
    HAVE_W32API_H
    CUSTOM_SDK_MINOR=${CB_SDK_MINOR}
)

target_include_directories(BlockMate PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CB_SDK_DIR}"
    "${CB_SDK_DIR}/tinyxml"
    "${CB_SCINTILLA_DIR}"
    "${WX_SETUP_DIR}"
    "${WX_INCLUDE_DIR}"
)

target_compile_options(BlockMate PRIVATE
    -Wall
    -Wextra
    -O2
)

target_link_options(BlockMate PRIVATE
    -Wl,--enable-auto-import
    -static
)

target_link_libraries(BlockMate PRIVATE
    "${CB_INSTALL_DIR}/codeblocks.dll"
    "${CB_INSTALL_DIR}/${WX_DLL_NAME}"
    winhttp
    crypt32
    advapi32
)
