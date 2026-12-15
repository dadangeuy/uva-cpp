get_filename_component(out_dir ${OUT} DIRECTORY)
file(MAKE_DIRECTORY ${out_dir})

execute_process(COMMAND ${EXE} INPUT_FILE ${IN} OUTPUT_FILE ${OUT}
        TIMEOUT 3 RESULT_VARIABLE code)
if(code MATCHES "timeout")
    message(FATAL_ERROR "Verdict: Time Limit Exceeded")
elseif(NOT code EQUAL 0)
    message(FATAL_ERROR "Verdict: Runtime Error (${code})")
endif()

execute_process(COMMAND ${CMAKE_COMMAND} -E compare_files --ignore-eol ${OUT} ${ANS}
        RESULT_VARIABLE diff ERROR_QUIET)
if(NOT diff EQUAL 0)
    message(FATAL_ERROR "Verdict: Wrong Answer\n  got:      ${OUT}\n  expected: ${ANS}")
endif()