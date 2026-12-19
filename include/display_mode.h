#ifndef DISPLAY_MODE_H
#define DISPLAY_MODE_H

typedef enum
{
    DISPLAY_MODE_TEMPERATURE,
    DISPLAY_MODE_HUMIDITY,
    DISPLAY_MODE_LIGHT,
    DISPLAY_MODE_MOTION
} DisplayMode;

DisplayMode nextDisplayMode(DisplayMode mode);
DisplayMode previousDisplayMode(DisplayMode mode);

#endif