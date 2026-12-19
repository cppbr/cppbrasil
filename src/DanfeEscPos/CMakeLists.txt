find_package(CppEscPos QUIET)

if(NOT CppEscPos_FOUND)
    message(FATAL_ERROR "CppEscPos não encontrado. Informe a pasta da instalação em CMAKE_PREFIX_PATH "
                        "ou compile sem o DANFE ESC/POS com -DCPPBRASIL_BUILD_DANFE_ESCPOS=OFF")
endif()

add_library(CppDanfeEscPos SHARED
    cppdanfeescpos.h
    cppdanfeescpos.cpp
)

target_compile_definitions(CppDanfeEscPos PRIVATE CPPDANFEESCPOS_LIBRARY)

target_link_libraries(CppDanfeEscPos
    PUBLIC
        CppDanfe
        CppEscPos::CppEscPos
)

install(TARGETS CppDanfeEscPos)
install(FILES
    cppdanfeescpos.h
    CppDanfeEscPos
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/DanfeEscPos
    COMPONENT devel
)

if(CPPBRASIL_BUILD_TESTS)
    find_package(Qt6 REQUIRED COMPONENTS Test)
    add_executable(tst_cppdanfeescpos tests/tst_cppdanfeescpos.cpp)
    target_link_libraries(tst_cppdanfeescpos PRIVATE CppDanfeEscPos Qt6::Test)
    add_test(NAME tst_cppdanfeescpos COMMAND tst_cppdanfeescpos)
endif()
