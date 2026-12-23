#pragma once

#include <QString>

// WMO weather code -> Nerd Font Material Design weather glyph (the same icon
// set as the tile's window glyph).
namespace WeatherIcon
{
    // Empty for an unknown code.
    QString glyphFor(int weatherCode, bool isDay);
}
