aux_source_directory(. SOURCES)

add_executable(mediastat ${SOURCES})
target_link_libraries(mediastat Boost::headers Boost::filesystem Boost::json)
