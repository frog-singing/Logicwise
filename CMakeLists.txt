# Logicwise/CMakeLists.txt
cmake_minimum_required(VERSION 3.21)
project(Logicwise_Repository LANGUAGES CXX)

option(LOGICWISE_BUILD_DEVKIT "Build devkit for Logicwise" ${PROJECT_IS_TOP_LEVEL})
option(LOGICWISE_BUILD_TESTING "Build testing for Logicwise" ${PROJECT_IS_TOP_LEVEL})

if(PROJECT_IS_TOP_LEVEL) #VERSION 3.21+ 特性
	set(CMAKE_CXX_STANDARD 20)
	set(CMAKE_CXX_STANDARD_REQUIRED ON)
	set(CMAKE_CXX_EXTENSIONS OFF)
endif()

# 定义 logicwise_setup_devkit 函数 --------------------------------------------------------------------------------

# 创建 logicwise::devkit 库
function(logicwise_setup_devkit)
	if(TARGET logicwise::devkit)
		message(STATUS "[Logicwise] Using existing logicwise::devkit target.")
		return()
	endif()
	
	# 定义一个接口库（Header-only 专用）
	add_library(logicwise_devkit INTERFACE)

	# 设置一个库别名
	add_library(logicwise::devkit ALIAS logicwise_devkit)

	# 强制要求 C++20 特性传递
	target_compile_features(logicwise_devkit INTERFACE cxx_std_20)

	# 关闭编译器特定的扩展，确保代码的纯度和可移植性
	set_target_properties(logicwise_devkit PROPERTIES CXX_EXTENSIONS OFF)

	# 为当前库设置包含路径，并且任何链接此库的目标都将自动获得此路径
	target_include_directories(logicwise_devkit INTERFACE
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/devkit>
		$<INSTALL_INTERFACE:include>
	)

	# 定义头文件实体列表
	set(logicwise_devkit_header_file
		"${CMAKE_CURRENT_SOURCE_DIR}/devkit/logicwise_devkit.h"
		
		"${CMAKE_CURRENT_SOURCE_DIR}/devkit/logicwise/devkit/arrangement.h"
	)

	# 将接口头文件列表注入目标，使得IDE可见。不影响编译
	target_sources(logicwise_devkit INTERFACE ${logicwise_devkit_header_file})

	# 设置 Source Group，在 IDE 中更整洁
	source_group(
		TREE "${CMAKE_CURRENT_SOURCE_DIR}/devkit"
		PREFIX "DevKit Header File"
		FILES ${logicwise_devkit_header_file}
	)

	# 链接核心库 logicwise::logicwise
	target_link_libraries(logicwise_devkit INTERFACE logicwise::logicwise)

	message(STATUS "[Logicwise] Created logicwise::devkit target.")
endfunction()

# 定义 logicwise_setup_testing 函数 --------------------------------------------------------------------------------

function(logicwise_setup_testing)
	logicwise_setup_devkit()

	message(STATUS "[Logicwise] Build testing: ON")

	enable_testing()

	# 使用 GLOB_RECURSE 下探到 test/ 所有子目录
	# CONFIGURE_DEPENDS 确保在添加新文件时，CMake 会自动重新扫描
	file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/test/*.cpp")

	foreach(test_file ${TEST_SOURCES})
		# 1. 获取相对路径，用于生成唯一的测试名称，防止重名冲突
		file(RELATIVE_PATH rel_path "${CMAKE_CURRENT_SOURCE_DIR}/test" ${test_file})
		string(REPLACE ".cpp" "" test_name_raw ${rel_path})

		# 将路径分隔符替换为下划线，让可执行文件名更规范
		string(REPLACE "/" "_" test_name ${test_name_raw})
		
		# 为了防冲突，给可执行文件加个前缀
		set(target_name "test_${test_name}")

		# 2. 创建测试可执行文件
		add_executable(${target_name} ${test_file})

		# 3. 链接库
		target_link_libraries(${target_name} PRIVATE
			logicwise::logicwise
			logicwise::devkit
		)

		# 4. 注册到 CTest 框架
		add_test(NAME ${target_name} COMMAND ${target_name})

		# 5. 添加 IDE 分组
		set_target_properties(${target_name} PROPERTIES FOLDER "Test")
	endforeach()
endfunction()

# 配置外部依赖 --------------------------------------------------------------------------------

include(FetchContent)

# 定义一个变量，优先查找本地 external 目录
set(_manipond_local_path "${CMAKE_CURRENT_SOURCE_DIR}/external/Manipond")

# 只有当本地确实有 CMakeLists.txt 时，才使用本地仓库
if(EXISTS "${_manipond_local_path}/CMakeLists.txt")
	set(FETCHCONTENT_SOURCE_DIR_MANIPOND "${_manipond_local_path}" CACHE PATH "Force local Manipond")
	message(STATUS "[Logicwise] Using local external dependency Manipond from external/Manipond")
else()
	unset(FETCHCONTENT_SOURCE_DIR_MANIPOND CACHE)
	message(STATUS "[Logicwise] External dependency Manipond not found at external/Manipond, fetching from GitHub")
endif()

FetchContent_Declare(manipond
	FETCHCONTENT_QUIET  OFF     # 显式终止静默模式，允许 CMake 输出宏观依赖配置阶段的状态日志
	GIT_SHALLOW         TRUE    # 启用浅克隆（Depth=1），仅下载指定标签切片，避免下载历史提交内容以优化构建带宽
	GIT_PROGRESS        TRUE    # 强制打印 Git 传输层进度，维持控制台活跃心跳以防 CI 超时熔断

	GIT_REPOSITORY  "https://github.com/frog-singing/Manipond.git"
	GIT_TAG         "v1.0.0"
)

FetchContent_MakeAvailable(manipond)

# 创建 logicwise::logicwise 库 --------------------------------------------------------------------------------

if(TARGET logicwise::logicwise)
	message(STATUS "[Logicwise] Using existing logicwise::logicwise target.")
else()
	# 定义一个接口库（Header-only 专用）
	add_library(logicwise_library INTERFACE)

	# 设置一个库别名
	add_library(logicwise::logicwise ALIAS logicwise_library)

	# 强制要求 C++20 特性传递
	target_compile_features(logicwise_library INTERFACE cxx_std_20)

	# 关闭编译器特定的扩展，确保代码的纯度和可移植性
	set_target_properties(logicwise_library PROPERTIES CXX_EXTENSIONS OFF)

	# 为当前库设置包含路径，并且任何链接此库的目标都将自动获得此路径
	target_include_directories(logicwise_library INTERFACE
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/library>
		$<INSTALL_INTERFACE:include>
	)

	# 定义头文件实体列表
	set(logicwise_header_file
		"${CMAKE_CURRENT_SOURCE_DIR}/library/logicwise.h"
		
		"${CMAKE_CURRENT_SOURCE_DIR}/library/logicwise/rangewise.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/library/logicwise/mode.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/library/logicwise/arrangement.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/library/logicwise/wrapper.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/library/logicwise/relation.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/library/logicwise/toolbox.h"
	)

	# 将接口头文件列表注入目标，使得IDE可见。不影响编译
	target_sources(logicwise_library INTERFACE ${logicwise_header_file})

	# 设置 Source Group，在 IDE 中更整洁
	source_group(
		TREE "${CMAKE_CURRENT_SOURCE_DIR}/library"
		PREFIX "Header File"
		FILES ${logicwise_header_file}
	)

	# 链接 Manipond 仓库中的 exosuit 库
	if(TARGET manipond::exosuit)
		target_link_libraries(logicwise_library INTERFACE manipond::exosuit)
	else()
		message(FATAL_ERROR "[Logicwise] External dependency manipond::exosuit is missing!")
	endif()

	# 链接 Manipond 仓库中的 meta 库
	if(TARGET manipond::meta)
		target_link_libraries(logicwise_library INTERFACE manipond::meta)
	else()
		message(FATAL_ERROR "[Logicwise] External dependency manipond::meta is missing!")
	endif()

	message(STATUS "[Logicwise] Created logicwise::logicwise target.")
endif()

# --------------------------------------------------------------------------------

if(LOGICWISE_BUILD_DEVKIT)
	logicwise_setup_devkit()
endif()

if(LOGICWISE_BUILD_TESTING)
	logicwise_setup_testing()
endif()
