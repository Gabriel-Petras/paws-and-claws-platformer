cmake_minimum_required(VERSION 3.16)

project(paws-and-claws-platformer VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(Qt6 REQUIRED COMPONENTS Widgets Multimedia)

include(FetchContent)

set(BOX2D_BUILD_UNIT_TESTS OFF CACHE BOOL "" FORCE)
set(BOX2D_BUILD_TESTBED    OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    box2d
    GIT_REPOSITORY https://github.com/erincatto/box2d.git
    GIT_TAG        v2.4.2
)
FetchContent_MakeAvailable(box2d)


set(PROJECT_SOURCES
		## Game elements
		src/core/element/Element.h
		src/core/element/Element.cpp
		src/core/element/hazard/Hazard.h
		src/core/element/hazard/Hazard.cpp
		src/core/element/player/Player.h
		src/core/element/player/Player.cpp
		src/core/element/block/Block.h
		src/core/element/block/Block.cpp
		src/core/element/ground/Ground.h
		src/core/element/ground/Ground.cpp

		src/core/element/eElementType.h
		src/ui/asset_library/eAsset.h

<<<<<<< HEAD
        ## Level selection
        src/ui/level_select/LevelSelectWidget.h
        src/ui/level_select/LevelSelectWidget.cpp
        src/ui/level_maker/LevelMakerWidget.h
        src/ui/level_maker/LevelMakerWidget.cpp
=======
		src/core/serialization/serialization.cpp
		src/core/serialization/serialization.h
>>>>>>> 92398574fab6cdefd6bf45a374ab564fc6b131f1

		## Game world
		src/core/game/Game.h
		src/core/game/Game.cpp
		src/core/level/Level.h
		src/core/level/Level.cpp
		src/core/element/player/player_input_state/InputState.cpp
		src/core/element/player/player_input_state/InputState.h
		src/core/game/game_world/GameWorldContactListener.cpp
		src/core/game/game_world/GameWorldContactListener.h

		src/ui/element/ElementWidget.h
		src/ui/element/ElementWidget.cpp
		src/ui/main_menu/mainmenu.h
		src/ui/main_menu/mainmenu.cpp
		src/ui/game/game_widget/GameWidget.cpp
		src/ui/game/game_widget/GameWidget.h
		src/ui/router/RouterWidget.cpp
		src/ui/router/RouterWidget.h

		src/ui/main.cpp
		src/ui/main_window/MainWindow.cpp
		src/ui/main_window/MainWindow.h
		src/ui/main_window/mainwindow.ui

		# Widgets for displaying game state and menus
		src/ui/game/game_view/GameView.h
		src/ui/game/game_view/GameView.cpp
		src/ui/asset_library/AssetLibrary.h
		src/ui/asset_library/AssetLibrary.cpp
		src/core/level/layer/LevelLayer.cpp
		src/core/level/layer/LevelLayer.h
		src/core/level/layer/object_layer/ObjectLevelLayer.cpp
		src/core/level/layer/object_layer/ObjectLevelLayer.h
		src/core/level/layer/decoration_layer/DecorationLevelLayer.cpp
		src/core/level/layer/decoration_layer/DecorationLevelLayer.h
		src/core/level/layer/ground_layer/GroundLevelLayer.cpp
		src/core/level/layer/ground_layer/GroundLevelLayer.h
		src/core/level/layer/eLevelLayerType.h
		src/ui/options/options.cpp
		src/ui/options/options.h
		src/core/level/layer/ground_layer/eGroundLevelLayer.h
		src/core/level/layer/object_layer/eObjectLevelLayer.h
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(paws-and-claws-platformer
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        Res/assets.qrc
    )
	target_include_directories(paws-and-claws-platformer PRIVATE
            src
	)
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET paws-and-claws-platformer APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(paws-and-claws-platformer SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(paws-and-claws-platformer
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(paws-and-claws-platformer PRIVATE Qt${QT_VERSION_MAJOR}::Widgets box2d)
target_link_libraries(paws-and-claws-platformer PRIVATE Qt6::Widgets Qt6::Multimedia)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.paws-and-claws-platformer)
endif()
set_target_properties(paws-and-claws-platformer PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
#	comment to show qDebug and qInfo in stderr and stdout
#    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS paws-and-claws-platformer
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(paws-and-claws-platformer)
endif()
