#pragma once
#include "config.h"

#if defined(BOARD_PROFILE_WAVESHARE_S3_LCD_147B)
void boardStatusInit();
void boardStatus(const char *title, const char *detail = "");
void boardRefreshBegin();
void boardRefreshFailed(const char *detail);
bool boardRefreshOk();
void boardRefreshEnd();
#else
inline void boardStatusInit() {}
inline void boardStatus(const char *, const char * = "") {}
inline void boardRefreshBegin() {}
inline void boardRefreshFailed(const char *) {}
inline bool boardRefreshOk() { return true; }
inline void boardRefreshEnd() {}
#endif
