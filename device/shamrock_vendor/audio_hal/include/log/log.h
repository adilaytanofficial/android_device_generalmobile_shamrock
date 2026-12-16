/* minimal liblog shim for an NDK build */
#pragma once
#include <android/log.h>
#ifndef LOG_TAG
#define LOG_TAG NULL
#endif
#define ALOGV(...) ((void)0)
#define ALOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define ALOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define ALOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define ALOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)
#define LOG_ALWAYS_FATAL_IF(c, ...) do { if (c) __android_log_assert(#c, LOG_TAG, __VA_ARGS__); } while (0)
#define ALOG_ASSERT(...) ((void)0)
#define LOG_ALWAYS_FATAL(...) __android_log_assert(NULL, LOG_TAG, __VA_ARGS__)
