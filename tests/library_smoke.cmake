# Labex reads and writes library.txt relative to its working directory.
set(sandbox "${CMAKE_CURRENT_BINARY_DIR}/library-smoke")
file(MAKE_DIRECTORY "${sandbox}")
configure_file("${CMAKE_CURRENT_LIST_DIR}/../library.txt" "${sandbox}/library.txt" COPYONLY)

function(run_labex input expected_status)
    file(WRITE "${sandbox}/input.txt" "${input}")
    execute_process(
        COMMAND "${LABEX}"
        WORKING_DIRECTORY "${sandbox}"
        INPUT_FILE "${sandbox}/input.txt"
        OUTPUT_VARIABLE output
        RESULT_VARIABLE status
        TIMEOUT 10)
    if(NOT "${status}" STREQUAL "${expected_status}")
        message(FATAL_ERROR "Expected exit ${expected_status}, got ${status}\n${output}")
    endif()
    foreach(expected IN LISTS ARGN)
        string(FIND "${output}" "${expected}" position)
        if(position EQUAL -1)
            message(FATAL_ERROR "Missing '${expected}' in output:\n${output}")
        endif()
    endforeach()
endfunction()

run_labex("2\nnInJa\n6\n" 0
    "Library loaded successfully!"
    "Name: Ninja\nLanguage: Build Tools\nCategory: Build Systems"
    "Source: https://ninja-build.org/")

# Save to the disposable copy, then start a fresh process to verify persistence.
run_labex("3\nTestEntry\nC++\nTest\nDefinition\nSyntax\nExample\nBeginner\nLocal\n5\n6\n" 0
    "Library saved successfully!")
run_labex("2\ntestentry\n6\n" 0 "Name: TestEntry" "Source: Local")

file(WRITE "${sandbox}/library.txt" "Truncated record\n")
run_labex("6\n" 1 "Invalid or incomplete library file.")
