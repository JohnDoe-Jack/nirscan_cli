cmake_minimum_required(VERSION 3.10)
project(NIRScanCLI)

set(CMAKE_CXX_STANDARD 11)

# ソースディレクトリの設定
set(SOURCES_DIR "c:/ti/DLPNIRscanNanoGUI_2.1.0/Sources")

# インクルードディレクトリ（より詳細に設定）
include_directories(
    ${SOURCES_DIR}
    ${SOURCES_DIR}/Common/include
    ${SOURCES_DIR}/hidapi-master/hidapi
    ${SOURCES_DIR}/lmusb
    ${SOURCES_DIR}/lmdfu
    # 環境変数で指定されたDLP Spectrum Libraryパスも追加
    $ENV{DLPSPECLIB_INSTALL_ROOT}/src
)

# プリプロセッサ定義
add_definitions(-D_WIN32)
add_definitions(-DWIN32)

# ソースファイル（必要最小限に絞る）
set(SOURCES
    nirscan_cli.cpp
    ${SOURCES_DIR}/Serial.c
    ${SOURCES_DIR}/hidapi-master/windows/hid.c
    # API.cppは依存関係が複雑なので、必要な関数だけを別途実装
)

# 実行ファイル
add_executable(nirscan_cli ${SOURCES})

# ライブラリのリンク
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    # 64bit
    target_link_libraries(nirscan_cli
        ${SOURCES_DIR}/lmusb/lmusbdll64.lib
        setupapi
    )
    
    # DLLファイルのコピー（実行時に必要）
    add_custom_command(TARGET nirscan_cli POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${SOURCES_DIR}/lmusb/lmusbdll64.dll"
        $<TARGET_FILE_DIR:nirscan_cli>)
else()
    # 32bit
    target_link_libraries(nirscan_cli
        ${SOURCES_DIR}/lmusb/lmusbdll.lib
        setupapi
    )
    
    add_custom_command(TARGET nirscan_cli POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${SOURCES_DIR}/lmusb/lmusbdll.dll"
        $<TARGET_FILE_DIR:nirscan_cli>)
endif()