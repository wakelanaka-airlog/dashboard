#include "WeatherIcon.h"

namespace
{
    // Codepoints checked against the installed JetBrainsMono Nerd Font Mono
    // (glyph names md-weather_*).
    const QString kSunny = QStringLiteral("\U000F0599");
    const QString kNight = QStringLiteral("\U000F0594");
    const QString kPartlyCloudy = QStringLiteral("\U000F0595");
    const QString kNightPartlyCloudy = QStringLiteral("\U000F0F31");
    const QString kCloudy = QStringLiteral("\U000F0590");
    const QString kFog = QStringLiteral("\U000F0591");
    const QString kRainy = QStringLiteral("\U000F0597");
    const QString kPouring = QStringLiteral("\U000F0596");
    const QString kSnowyRainy = QStringLiteral("\U000F067F");
    const QString kSnowy = QStringLiteral("\U000F0598");
    const QString kSnowyHeavy = QStringLiteral("\U000F0F36");
    const QString kPartlyRainy = QStringLiteral("\U000F0F33");
    const QString kPartlySnowy = QStringLiteral("\U000F0F34");
    const QString kLightningRainy = QStringLiteral("\U000F067E");
    const QString kHail = QStringLiteral("\U000F0592");
}

QString WeatherIcon::glyphFor(const int weatherCode, const bool isDay)
{
    switch (weatherCode)
    {
    case 0: // clear sky
        return isDay ? kSunny : kNight;
    case 1: // mainly clear
    case 2: // partly cloudy
        return isDay ? kPartlyCloudy : kNightPartlyCloudy;
    case 3: // overcast
        return kCloudy;
    case 45:
    case 48: // fog, depositing rime fog
        return kFog;
    case 51:
    case 53:
    case 55: // drizzle
    case 61:
    case 63: // rain, slight/moderate
        return kRainy;
    case 65: // heavy rain
    case 82: // violent rain showers
        return kPouring;
    case 56:
    case 57: // freezing drizzle
    case 66:
    case 67: // freezing rain
        return kSnowyRainy;
    case 71:
    case 73:
    case 77: // snow, snow grains
        return kSnowy;
    case 75: // heavy snow
        return kSnowyHeavy;
    case 80:
    case 81: // rain showers
        return kPartlyRainy;
    case 85:
    case 86: // snow showers
        return kPartlySnowy;
    case 95: // thunderstorm
        return kLightningRainy;
    case 96:
    case 99: // thunderstorm with hail
        return kHail;
    default:
        return {};
    }
}
