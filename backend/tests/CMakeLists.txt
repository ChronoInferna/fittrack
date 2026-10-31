function(add_fittrack_test TEST_NAME)
    set(TARGET_NAME fittrack_test_${TEST_NAME})
    add_executable(${TARGET_NAME})
    target_sources(${TARGET_NAME} PRIVATE ${TEST_NAME}.test.cpp)
    target_link_libraries(
        ${TARGET_NAME}
        PRIVATE
        Drogon::Drogon
    )
    ParseAndAddDrogonTests(${TARGET_NAME})
endfunction()

add_fittrack_test(smoke)
add_fittrack_test(rest_api)
