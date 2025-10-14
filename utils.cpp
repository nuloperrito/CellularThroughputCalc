#include "utils.h"
#include <QOpenGLContext>

double round2(double n) {
    return qRound(n * 100) / 100.0;
}

bool isOpenGLSupported() {
    // C++11 'static' lambda ensures this complex check is run only once.
    static const bool supported = []{
        QOpenGLContext context;
        // if true, hardware acceleration will be enabled, otherwise software rendering (raster) will be used
        bool created = context.create();
        return created;
    }();
    return supported;
}
