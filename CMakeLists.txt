# ------------------------------------------------------------
# GoldDigger V2 — Qt6 + QML + SQLite
# 构建：Qt Creator 打开本文件 -> Configure -> Build
#       或命令行：cmake -S . -B build -DCMAKE_PREFIX_PATH=<Qt6_DIR>
# ------------------------------------------------------------
cmake_minimum_required(VERSION 3.21)

project(GoldDigger VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC OFF)   # QML 不用 .ui 文件

# 单一依赖：Qt6 必选模块；SQL 驱动内置 SQLite，SQLite 直接用
find_package(Qt6 REQUIRED
    COMPONENTS Core Quick Sql Network Charts
)

qt_add_executable(GoldDigger
    MANUAL_FINALIZATION
    src/main.cpp
    src/app/StockController.h           src/app/StockController.cpp
    src/services/StockWorker.h           src/services/StockWorker.cpp
    src/services/ParseWorker.h           src/services/ParseWorker.cpp
    src/services/DbWorker.h              src/services/DbWorker.cpp
    src/domain/StockQuote.h
    src/domain/Schema.h
)

qt_add_qml_module(GoldDigger
    URI GoldDigger
    VERSION ${PROJECT_VERSION}
    QML_FILES
        resources/qml/Main.qml
)

target_link_libraries(GoldDigger PRIVATE
    Qt6::Core
    Qt6::Quick
    Qt6::Sql
    Qt6::Network
    Qt6::Charts
)

set_target_properties(GoldDigger PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

qt_finalize_executable(GoldDigger)

# ---- 可选：安装 / 打包时把 QML 和依赖一起带上 ----
include(GNUInstallDirs)
install(TARGETS GoldDigger
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
qt_generate_deploy_qml_app_script(
    TARGET GoldDigger
    OUTPUT_SCRIPT deploy_script
    MACOS_BUNDLE_POST_BUILD
)
install(SCRIPT ${deploy_script})
