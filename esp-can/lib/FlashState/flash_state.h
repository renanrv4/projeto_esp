#ifndef FLASH_STATE_H
#define FLASH_STATE_H

typedef enum FlashState {
    FS_WRITE_SW_FP = 0,
    FS_WRITE_APP_FP,
    FS_ERASE_MEMORY,
    FS_WAIT_ERASE,
    FS_CHECK_ERASE,
    FS_DOWNLOAD_REQUEST,
    FS_TRANSFER_DATA,
    FS_TRANSFER_SEND,
    FS_TRANSFER_WAIT_ACK,
    FS_TRANSFER_EXIT,
    FS_CHECKSUM,
    FS_CHECK_DEPS,
    FS_ECU_RESET,
    FS_DONE
} FlashState;

extern FlashState flashState;

const char* getFlashStateName(FlashState state);

#endif