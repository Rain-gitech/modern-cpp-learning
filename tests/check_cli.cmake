if(DEFINED ARGUMENT)
    execute_process(
        COMMAND "${PROGRAM}" "${ARGUMENT}"
        RESULT_VARIABLE actual_code
        OUTPUT_VARIABLE standard_output
        ERROR_VARIABLE standard_error)
else()
    execute_process(
        COMMAND "${PROGRAM}"
        RESULT_VARIABLE actual_code
        OUTPUT_VARIABLE standard_output
        ERROR_VARIABLE standard_error)
endif()

if(NOT actual_code EQUAL EXPECTED_CODE)
    message(FATAL_ERROR
        "Expected exit code ${EXPECTED_CODE}, got ${actual_code}\n"
        "stdout: ${standard_output}\n"
        "stderr: ${standard_error}")
endif()

set(combined_output "${standard_output}${standard_error}")
string(FIND "${combined_output}" "${EXPECTED_TEXT}" text_position)
if(text_position EQUAL -1)
    message(FATAL_ERROR
        "Expected output to contain '${EXPECTED_TEXT}'\n"
        "Actual output: ${combined_output}")
endif()
