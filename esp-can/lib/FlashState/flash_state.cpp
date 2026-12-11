#include "flash_state.h"

const char* getFlashStateName(FlashState state) {
    switch (state) {
        case FS_WRITE_SW_FP:       return "WRITE_SW_FP";
        case FS_WRITE_APP_FP:      return "WRITE_APP_FP";
        case FS_ERASE_MEMORY:      return "ERASE_MEMORY";
        case FS_WAIT_ERASE:        return "WAIT_ERASE";
        case FS_CHECK_ERASE:       return "CHECK_ERASE";
        case FS_DOWNLOAD_REQUEST:  return "DOWNLOAD_REQUEST";
        case FS_TRANSFER_DATA:     return "TRANSFER_DATA";
        case FS_TRANSFER_SEND:     return "TRANSFER_SEND";
        case FS_TRANSFER_WAIT_ACK: return "TRANSFER_WAIT_ACK";
        case FS_TRANSFER_EXIT:     return "TRANSFER_EXIT";
        case FS_CHECKSUM:          return "CHECKSUM";
        case FS_CHECK_DEPS:        return "CHECK_DEPS";
        case FS_ECU_RESET:         return "ECU_RESET";
        case FS_DONE:              return "DONE";
        default:                   return "UNKNOWN";
    }
}