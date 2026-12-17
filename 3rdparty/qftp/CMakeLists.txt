target_include_directories(${TARGET_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

qt6_wrap_cpp(
    ${CMAKE_CURRENT_SOURCE_DIR}/qftp.h
    ${CMAKE_CURRENT_SOURCE_DIR}/qurlinfo.h
)

target_sources(${TARGET_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/qftp.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/qurlinfo.cpp
)