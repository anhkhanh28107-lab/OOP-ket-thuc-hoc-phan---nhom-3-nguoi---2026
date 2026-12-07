cmake_minimum_required(VERSION 3.10)
project(TextEditor CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(text_editor
    main.cpp
    Clipboard.cpp
    CommandFactory.cpp
    CommandHistory.cpp
    DeleteCommand.cpp
    Document.cpp
    Editor.cpp
    FormatCommand.cpp
    InsertCommand.cpp
    ReplaceCommand.cpp
)

if(MSVC)
    target_compile_options(text_editor PRIVATE /W4)
else()
    target_compile_options(text_editor PRIVATE -Wall -Wextra)
endif()
