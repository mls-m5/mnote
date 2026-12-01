#pragma once

#include "matgui/paint.h"
#include <utility>
#include <vector>

// The parts of android.graphics.Canvas and Path that MNote used, drawn with
// matgui's lines and triangles.

struct RectF {
    double left, top, right, bottom;
};

// A path of one stroke: moveTo starts it, lineTo and arcTo continue it.
class Path {
public:
    void moveTo(double x, double y);
    void lineTo(double x, double y);
    // Like Android: a line to the start of the arc, then the arc of the oval
    // inside the rectangle, from startAngle and sweepAngle degrees on
    // (clockwise, as y points down).
    void arcTo(RectF oval, double startAngle, double sweepAngle);

    std::vector<std::pair<double, double>> points;
};

class Canvas {
public:
    void save();
    void restore();
    void translate(double x, double y);
    void scale(double x, double y);
    void rotate(double degrees);

    void drawLine(double x1, double y1, double x2, double y2, int width);
    // Stroke: lines through the points; filled: also a filled polygon (a
    // fan from the first point, enough for convex paths).
    void drawPath(const Path &path, int width, bool filled = false);
    void drawArc(RectF oval,
                 double startAngle,
                 double sweepAngle,
                 bool useCenter,
                 int width);

    matgui::Paint paint;

private:
    struct Matrix {
        // x' = a x + c y + e, y' = b x + d y + f
        double a = 1, b = 0, c = 0, d = 1, e = 0, f = 0;
    };

    std::pair<double, double> map(double x, double y) const;
    double strokeWidth(int width) const;

    Matrix matrix;
    std::vector<Matrix> stack;
};
