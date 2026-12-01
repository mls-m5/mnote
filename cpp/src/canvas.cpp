#include "canvas.h"
#include <algorithm>
#include <cmath>

namespace {

const double pi = 3.14159265358979323846;

// Line segments per full turn of an arc
const int arcSteps = 36;

} // namespace

void Path::moveTo(double x, double y) {
    points.clear();
    points.emplace_back(x, y);
}

void Path::lineTo(double x, double y) {
    points.emplace_back(x, y);
}

void Path::arcTo(RectF oval, double startAngle, double sweepAngle) {
    double cx = (oval.left + oval.right) / 2;
    double cy = (oval.top + oval.bottom) / 2;
    double rx = (oval.right - oval.left) / 2;
    double ry = (oval.bottom - oval.top) / 2;
    int steps = std::max(1, (int)std::ceil(std::abs(sweepAngle) / 360 * arcSteps));
    for (int i = 0; i <= steps; ++i) {
        double angle = (startAngle + sweepAngle * i / steps) * pi / 180;
        lineTo(cx + rx * std::cos(angle), cy + ry * std::sin(angle));
    }
}

void Canvas::save() {
    stack.push_back(matrix);
}

void Canvas::restore() {
    if (!stack.empty()) {
        matrix = stack.back();
        stack.pop_back();
    }
}

void Canvas::translate(double x, double y) {
    matrix.e += matrix.a * x + matrix.c * y;
    matrix.f += matrix.b * x + matrix.d * y;
}

void Canvas::scale(double x, double y) {
    matrix.a *= x;
    matrix.b *= x;
    matrix.c *= y;
    matrix.d *= y;
}

void Canvas::rotate(double degrees) {
    double angle = degrees * pi / 180;
    double s = std::sin(angle);
    double co = std::cos(angle);
    Matrix m = matrix;
    matrix.a = m.a * co + m.c * s;
    matrix.b = m.b * co + m.d * s;
    matrix.c = -m.a * s + m.c * co;
    matrix.d = -m.b * s + m.d * co;
}

std::pair<double, double> Canvas::map(double x, double y) const {
    return {matrix.a * x + matrix.c * y + matrix.e,
            matrix.b * x + matrix.d * y + matrix.f};
}

double Canvas::strokeWidth(int width) const {
    double scale = std::sqrt(std::abs(matrix.a * matrix.d - matrix.b * matrix.c));
    return std::max(1., width * scale);
}

void Canvas::drawLine(double x1, double y1, double x2, double y2, int width) {
    auto p1 = map(x1, y1);
    auto p2 = map(x2, y2);
    paint.line.width(strokeWidth(width));
    paint.drawLine(p1.first, p1.second, p2.first, p2.second);
}

void Canvas::drawPath(const Path &path, int width, bool filled) {
    auto &points = path.points;
    if (filled && points.size() >= 3) {
        auto p0 = map(points[0].first, points[0].second);
        for (size_t i = 1; i + 1 < points.size(); ++i) {
            auto p1 = map(points[i].first, points[i].second);
            auto p2 = map(points[i + 1].first, points[i + 1].second);
            paint.drawTriangle(matgui::vec(p0.first, p0.second),
                               matgui::vec(p1.first, p1.second),
                               matgui::vec(p2.first, p2.second));
        }
    }
    for (size_t i = 0; i + 1 < points.size(); ++i) {
        drawLine(points[i].first,
                 points[i].second,
                 points[i + 1].first,
                 points[i + 1].second,
                 width);
    }
    if (filled && points.size() >= 3) {
        drawLine(points.back().first,
                 points.back().second,
                 points.front().first,
                 points.front().second,
                 width);
    }
}

void Canvas::drawArc(RectF oval,
                     double startAngle,
                     double sweepAngle,
                     bool useCenter,
                     int width) {
    Path path;
    if (useCenter) {
        // A wedge: from the middle to the start of the arc, around and back
        path.moveTo((oval.left + oval.right) / 2, (oval.top + oval.bottom) / 2);
        path.arcTo(oval, startAngle, sweepAngle);
        path.lineTo(path.points.front().first, path.points.front().second);
    }
    else {
        path.arcTo(oval, startAngle, sweepAngle);
    }
    drawPath(path, width);
}
