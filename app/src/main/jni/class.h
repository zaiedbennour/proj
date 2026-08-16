#ifndef KONTOL_ESP_IMPORTANT_CLASS_H
#define KONTOL_ESP_IMPORTANT_CLASS_H

#include <string>
#include <array>
#include <cmath>  // ← AJOUTÉ pour fmax, fmin, round

class Color {
public:
    int r, g, b, a;

    Color(int red, int green, int blue, int alpha = 255)
            : r(red), g(green), b(blue), a(alpha) {}

    // Gradient amélioré
    static Color Lerp(const Color& start, const Color& end, float t) {
        t = fmax(0.0f, fmin(1.0f, t));
        return Color(
                start.r + round((end.r - start.r) * t),
                start.g + round((end.g - start.g) * t),
                start.b + round((end.b - start.b) * t),
                start.a + round((end.a - start.a) * t)
        );
    }

    Color() {
        this->r = 0;
        this->g = 0;
        this->b = 0;
        this->a = 0;
    }

    Color(float r, float g, float b, float a) {
        this->r = r;
        this->g = g;
        this->b = b;
        this->a = a;
    }

    Color(float r, float g, float b) {
        this->r = r;
        this->g = g;
        this->b = b;
        this->a = 255;
    }

    // ===== COULEURS EXISTANTES =====
    static Color White(int alpha) {
        return Color(255, 255, 255, alpha);
    }
    static Color Green(int alpha) {
        return Color(0, 255, 0, alpha);
    }
    static Color Wood(int alpha) {
        return Color(40, 252, 80, alpha);
    }
    static Color Black(int alpha) {
        return Color(0, 0, 0, alpha);
    }
    static Color Red(int alpha) {
        return Color(255, 0, 0, alpha);
    }
    static Color Yellow(int alpha) {
        return Color(255, 255, 0, alpha);
    }
    static Color Orange(int alpha) {
        return Color(255, 165, 0, alpha);
    }
    static Color Blue(int alpha) {
        return Color(45, 255, 220, alpha);
    }

    // ===== NOUVELLES COULEURS AJOUTÉES =====
    static Color Cyan(int alpha) {
        return Color(0, 255, 255, alpha);      // Cyan pur
    }
    static Color Magenta(int alpha) {
        return Color(255, 0, 255, alpha);      // Magenta
    }
    static Color Gray(int alpha) {
        return Color(128, 128, 128, alpha);    // Gris
    }
    static Color Pink(int alpha) {
        return Color(255, 192, 203, alpha);    // Rose
    }
    static Color Purple(int alpha) {
        return Color(128, 0, 128, alpha);      // Violet
    }
    static Color DarkBlue(int alpha) {
        return Color(0, 0, 139, alpha);        // Bleu foncé
    }
    static Color DarkRed(int alpha) {
        return Color(139, 0, 0, alpha);        // Rouge foncé
    }
    static Color DarkGreen(int alpha) {
        return Color(0, 100, 0, alpha);        // Vert foncé
    }
    static Color Gold(int alpha) {
        return Color(255, 215, 0, alpha);      // Or
    }
    static Color Silver(int alpha) {
        return Color(192, 192, 192, alpha);    // Argent
    }
    static Color Coral(int alpha) {
        return Color(255, 127, 80, alpha);     // Corail
    }
    static Color SkyBlue(int alpha) {
        return Color(135, 206, 235, alpha);    // Bleu ciel
    }
    static Color Lime(int alpha) {
        return Color(0, 255, 0, alpha);        // Vert lime
    }
    static Color Indigo(int alpha) {
        return Color(75, 0, 130, alpha);       // Indigo
    }
    static Color Teal(int alpha) {
        return Color(0, 128, 128, alpha);      // Sarcelle
    }
    static Color Lavender(int alpha) {
        return Color(230, 230, 250, alpha);    // Lavande
    }
    static Color Brown(int alpha) {
        return Color(139, 69, 19, alpha);      // Marron
    }
    static Color Turquoise(int alpha) {
        return Color(64, 224, 208, alpha);     // Turquoise
    }
    static Color Salmon(int alpha) {
        return Color(250, 128, 114, alpha);    // Saumon
    }
    static Color HotPink(int alpha) {
        return Color(255, 105, 180, alpha);    // Rose vif
    }
    static Color Olive(int alpha) {
        return Color(128, 128, 0, alpha);      // Olive
    }
    static Color Navy(int alpha) {
        return Color(0, 0, 128, alpha);        // Marine
    }
};

// ===== Vec4 =====
struct Vec4 {
    float x;
    float y;
    float z;
    float w;
    
    Vec4() {
        this->x = 0;
        this->y = 0;
        this->z = 0;
        this->w = 0;
    }
    
    Vec4(float x, float y, float z, float w) {
        this->x = x;
        this->y = y;
        this->z = z;
        this->w = w;
    }
};

// ===== Vec3 =====
class Vec3 {
public:
    float x;
    float y;
    float z;

    Vec3() {
        this->x = 0;
        this->y = 0;
        this->z = 0;
    }

    Vec3(float x, float y, float z) {
        this->x = x;
        this->y = y;
        this->z = z;
    }
};

// ===== Vec2 =====
class Vec2 {
public:
    float x;
    float y;

    Vec2() {
        this->x = 0;
        this->y = 0;
    }

    Vec2(float x, float y) {
        this->x = x;
        this->y = y;
    }

    static Vec2 Zero() {
        return Vec2(0.0f, 0.0f);
    }

    bool operator!=(const Vec2 &src) const {
        return (src.x != x) || (src.y != y);
    }

    Vec2 &operator+=(const Vec2 &v) {
        x += v.x;
        y += v.y;
        return *this;
    }

    Vec2 &operator-=(const Vec2 &v) {
        x -= v.x;
        y -= v.y;
        return *this;
    }
};

// ===== Rect =====
class Rect {
public:
    float x;
    float y;
    float width;
    float height;

    Rect() {
        this->x = 0;
        this->y = 0;
        this->width = 0;
        this->height = 0;
    }

    Rect(float x, float y, float width, float height) {
        this->x = x;
        this->y = y;
        this->width = width;
        this->height = height;
    }

    bool operator==(const Rect &src) const {
        return (src.x == this->x && src.y == this->y && src.height == this->height &&
                src.width == this->width);
    }

    bool operator!=(const Rect &src) const {
        return (src.x != this->x && src.y != this->y && src.height != this->height &&
                src.width != this->width);
    }
};

#endif