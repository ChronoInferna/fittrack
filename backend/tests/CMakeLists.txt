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
add_fittrack_test(workout_generator)
target_sources(fittrack_test_workout_generator PRIVATE ../src/Workout/WorkoutGenerator.cpp)
target_compile_definitions(fittrack_test_workout_generator PRIVATE
    FITTRACK_EXERCISE_FILE="${CMAKE_CURRENT_SOURCE_DIR}/../../assets/exercises.json"
)

aux_source_directory(../src/models TEST_MODEL_SRC)
target_sources(fittrack_test_rest_api PRIVATE
        ../src/Api/User/UserApiChangeOrganization.cpp
        ../src/Api/User/UserApi.hpp
    ../src/Util/HttpUtils.cpp
    ../src/Util/HttpUtils.h
    ../src/Util/JsonUtil.cpp
    ../src/Util/JsonUtil.h
    ../src/Util/DataTypeUtil.cpp
    ../src/Util/DataTypeUtil.h
    ../src/Util/RequestLogger.cpp
    ../src/Util/RequestLogger.h
    ../../shared/src/Structs/User.cpp
    ../../shared/src/Structs/User.h
    ../../shared/src/Structs/Equipment.cpp
    ../../shared/src/Structs/Equipment.h
    ../../shared/src/Util.cpp
    ../../shared/src/Util.h
    ${TEST_MODEL_SRC}
)
