#include "display_mode.h"

DisplayMode nextDisplayMode(DisplayMode mode)
{
    switch (mode)
    {
        case DISPLAY_MODE_TEMPERATURE: return DISPLAY_MODE_HUMIDITY;
        case DISPLAY_MODE_HUMIDITY:    return DISPLAY_MODE_LIGHT;
        case DISPLAY_MODE_LIGHT:       return DISPLAY_MODE_MOTION;
        case DISPLAY_MODE_MOTION:      return DISPLAY_MODE_TEMPERATURE;
    }
    return DISPLAY_MODE_TEMPERATURE;
}

DisplayMode previousDisplayMode(DisplayMode mode)
{
    switch (mode)
    {
        case DISPLAY_MODE_TEMPERATURE: return DISPLAY_MODE_MOTION;
        case DISPLAY_MODE_HUMIDITY:    return DISPLAY_MODE_TEMPERATURE;
        case DISPLAY_MODE_LIGHT:       return DISPLAY_MODE_HUMIDITY;
        case DISPLAY_MODE_MOTION:      return DISPLAY_MODE_LIGHT;
    }
    return DISPLAY_MODE_TEMPERATURE;
}