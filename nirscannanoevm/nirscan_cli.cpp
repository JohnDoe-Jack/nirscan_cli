#include <iostream>
#include <cstring>
#include <windows.h>

// 必要最小限のヘッダーファイルをインクルード
extern "C" {
#include "Serial.h"
    // NNOCommandDefs.hから必要な定義をコピー
#define NNO_CMD_SERIAL_NUMBER_READ    0x023300
#define NNO_CMD_TIVA_VER             0x021600
#define NNO_CMD_READ_DEVICE_STATUS   0x040300
#define NNO_CMD_READ_TEMP            0x030000
#define NNO_CMD_READ_BATT_VOLT       0x030A00
}

// 簡単なUSB通信関数
bool SendCommand(unsigned int cmd) {
    // ここでUSB/HID通信を実装
    // lmusbdll64.dllの関数を使用
    std::cout << "Sending command: 0x" << std::hex << cmd << std::dec << std::endl;
    return true;
}

bool ReadResponse(char* buffer, int size) {
    // レスポンスの読み取り
    std::cout << "Reading response..." << std::endl;
    return true;
}

int main() {
    std::cout << "NIRScan Nano CLI Tool" << std::endl;
    std::cout << "=====================" << std::endl;

    // デバイスの初期化
    std::cout << "Initializing device..." << std::endl;

    // シリアルポート通信の場合
    if (Serial_Open("COM3") == 0) {  // 適切なCOMポートに変更
        std::cout << "Serial port opened successfully" << std::endl;

        // 簡単なコマンド送信テスト
        char serialBuffer[64] = { 0 };

        // デバイス情報の取得を試行
        std::cout << "Attempting to get device information..." << std::endl;

        // ここで実際のコマンド送信/受信処理を実装
        SendCommand(NNO_CMD_TIVA_VER);
        ReadResponse(serialBuffer, sizeof(serialBuffer));

        Serial_Close();
    }
    else {
        std::cout << "Failed to open serial port" << std::endl;
    }

    // USB/HID通信の場合の処理もここに追加

    std::cout << "Press Enter to exit..." << std::endl;
    std::cin.get();

    return 0;
}