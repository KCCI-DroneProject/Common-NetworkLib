cmake_minimum_required(VERSION 3.16)

project(KNetwork LANGUAGES CXX)

add_library(${PROJECT_NAME} STATIC
    K-Drone/Frame/Src/KFrameAssembler.cpp
    K-Drone/Frame/Src/KFrameSplitter.cpp
    K-Drone/Serialization/Src/KDeserializer.cpp
    K-Drone/Serialization/Src/KSerializer.cpp
)

# 헤더 폴더. 라이브러리를 링크한 프로젝트에도 전달된다.
target_include_directories(${PROJECT_NAME} PUBLIC
    K-Drone/Frame/Inc
    K-Drone/Protocol/Inc
    K-Drone/Serialization/Inc
)

target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_20)
set_target_properties(${PROJECT_NAME} PROPERTIES CXX_EXTENSIONS OFF)

# ESP32 펌웨어와 같은 조건(예외·RTTI 없음)으로 빌드해 호환되지 않는 코드를 미리 막는다.
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic -fno-exceptions -fno-rtti)
