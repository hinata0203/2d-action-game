#pragma once 
#include "DxLib.h"

//色の定義
struct ColorRGB { int r, g, b; };

//ColorRGBをDxLibの色の値に変換する
inline unsigned int ToDxColor(const ColorRGB& c)
{
    return GetColor(c.r, c.g, c.b);
}