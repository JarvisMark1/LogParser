cmake_minimum_required(VERSION 3.16)
project(LogParserStudio VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Core Gui)

set(SOURCES
    app/main.cpp
    app/LogParserStudioWindow.h
    app/LogParserStudioWindow.cpp

    core/ParsedRecord.h
    core/Profile.h
    core/Profile.cpp
    core/RegexBuilder.h
    core/RegexBuilder.cpp
    core/LogReader.h
    core/LogReader.cpp
    core/LineParser.h
    core/LineParser.cpp
    core/Normalizer.h
    core/Normalizer.cpp
    core/Exporter.h
    core/Exporter.cpp

    models/ParsedRecordModel.h
    models/ParsedRecordModel.cpp

    widgets/FlowLayout.h
    widgets/FlowLayout.cpp
    widgets/RuleBuilderWidget.h
    widgets/RuleBuilderWidget.cpp
    widgets/LogPreviewWidget.h
    widgets/LogPreviewWidget.cpp
    widgets/ParseOutputWidget.h
    widgets/ParseOutputWidget.cpp
)

add_executable(LogParserStudio ${SOURCES})

target_include_directories(LogParserStudio PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/app
    ${CMAKE_CURRENT_SOURCE_DIR}/core
    ${CMAKE_CURRENT_SOURCE_DIR}/models
    ${CMAKE_CURRENT_SOURCE_DIR}/widgets
)

target_link_libraries(LogParserStudio PRIVATE
    Qt6::Widgets
    Qt6::Core
    Qt6::Gui
)
