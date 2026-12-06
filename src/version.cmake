execute_process(
    COMMAND git rev-parse --short HEAD
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    RESULT_VARIABLE git_result
    OUTPUT_VARIABLE git_commit
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

if(NOT git_result EQUAL 0)
    set(git_commit "unknown")
endif()

string(TIMESTAMP version_date "%Y%m%d")
set(version "${version_date} ${git_commit}")

execute_process(
    COMMAND git status --untracked-files=no --porcelain
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    OUTPUT_VARIABLE git_status
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

if(git_status)
    set(version "${version}?")
endif()

set(content "#define GITVERSION \"${version}\"\n")
set(write_file TRUE)
if(EXISTS "${OUTPUT_FILE}")
    file(READ "${OUTPUT_FILE}" existing_content)
    if(existing_content STREQUAL content)
        set(write_file FALSE)
    endif()
endif()

if(write_file)
    file(WRITE "${OUTPUT_FILE}" "${content}")
endif()

message(STATUS "Generated gitversion.h: ${version}")