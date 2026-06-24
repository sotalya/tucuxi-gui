set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)

### Build
set(GUITEST_HEADER_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/defaultdrugconfig.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/guitest.h
)

set(GUITEST_SOURCE_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/guitest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/addeditremovetest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/adjustmenttest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/cachetest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/daylightsavingtest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/flatrequeststest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/functionstester.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/guidedstresstest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/issueshighlighter.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/minimaldatatest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/pendingrequesttest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/randomtest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/reporttest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/savedtestcomparison.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/sentencesshortcutstest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/signaturetest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/stresstest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/targettest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/validationloadfile.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/validationtest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/voriconazoletest.cpp
)

set(GUITEST_SOURCE_FILES ${GUITEST_SOURCE_FILES} PARENT_SCOPE)
set(GUITEST_INCLUDE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/src PARENT_SCOPE)
