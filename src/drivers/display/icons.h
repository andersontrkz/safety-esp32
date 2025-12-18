#ifndef ICONS_H
#define ICONS_H

#include <LiquidCrystal_I2C.h>

#define ICON_LOCKED_CHAR         (byte)0
#define ICON_UNLOCKED_CHAR       (byte)1
#define ICON_CHECK_CHAR          (byte)2
#define ICON_ERROR_CHAR          (byte)3
#define ICON_POINT_SMALL_CHAR    (byte)4
#define ICON_POINT_LARGE_CHAR    (byte)5
#define ICON_RIGHT_ARROW         (byte)126

void load_icons(LiquidCrystal_I2C &lcd);

#endif
