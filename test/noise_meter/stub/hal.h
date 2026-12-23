// Just enough of ChibiOS to compile chprintf.c and the fonts on a PC
#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdarg.h>
#include <string.h>
typedef int32_t msg_t;
#define MSG_OK 0
#define MSG_RESET -2
struct BaseSequentialStreamVMT { size_t (*w)(void*,const uint8_t*,size_t); size_t (*r)(void*,uint8_t*,size_t); msg_t (*put)(void*,uint8_t); msg_t (*get)(void*); };
#define _base_sequential_stream_methods size_t (*w)(void*,const uint8_t*,size_t); size_t (*r)(void*,uint8_t*,size_t); msg_t (*put)(void*,uint8_t); msg_t (*get)(void*);
#define _base_sequential_stream_data
typedef struct { const struct BaseSequentialStreamVMT *vmt; } BaseSequentialStream;
#define streamPut(s,b) ((s)->vmt->put(s,b))
#define wFONT_START_CHAR 0x16
#define wFONT_GET_HEIGHT 14
