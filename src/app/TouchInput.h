#pragma once

#include <QGuiApplication>
#include <QStyleHints>

// Touch tuning for the kiosk's 5" 720x1280 Touch Display 2 (~294 ppi), applied by both the
// app (main.cpp) and the QML test runner so tests see the same behavior.
namespace TouchInput
{
    // Qt's default drag threshold (10 px, under 1 mm on this panel) is smaller
    // than a resting finger's drift: the station ListView took a long press
    // on a tile over as a flick, cancelling its pressAndHold (calibration
    // dialog). 30 px (~2.6 mm) tolerates the drift; a deliberate swipe still
    // flicks. Applies to every Flickable/drag in the app.
    constexpr int kStartDragDistancePx = 30;

    inline void apply()
    {
        QGuiApplication::styleHints()->setStartDragDistance(kStartDragDistancePx);
    }
}
