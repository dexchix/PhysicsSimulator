#include "Vec2f.h"
#include <sstream>

Vec2f::Vec2f() {
	x = 0.0f;
	y = 0.0f;
}

Vec2f::Vec2f(float x, float y) : x(x), y(y) {
}

Vec2f::Vec2f(const Vec2f& other) : x(other.x), y(other.y) {
}

Vec2f Vec2f::operator+(const Vec2f& other) const {
	return Vec2f(x + other.x, y + other.y);
}

Vec2f Vec2f::operator-(const Vec2f& other) const {
	return Vec2f(x - other.x, y - other.y);
}

Vec2f Vec2f::operator*(float scalar) const {
	return Vec2f(x * scalar, y * scalar);
}

Vec2f Vec2f::operator/(float scalar) const {
	return Vec2f(x / scalar, y / scalar);
}


Vec2f& Vec2f::operator+=(const Vec2f& other) {
	x += other.x;
	y += other.y;
	return *this;
}

Vec2f& Vec2f::operator-=(const Vec2f& other) {
	x -= other.x;
	y -= other.y;
	return *this;
}

Vec2f& Vec2f::operator *=(float scalar) {
	x *= scalar;
	y *= scalar;
	return *this;
}

bool Vec2f::operator==(const Vec2f& other) const {
	const float epsilon = 0.0001f;
	return (fabs(x - other.x) < epsilon) &&
		(fabs(y - other.y) < epsilon);
}

float Vec2f::Length() const {
	return sqrtf(x * x + y * y);
}

void Vec2f::set(float newX, float newY) {
	x = newX;
	y = newY;
}

std::string Vec2f::toString() const {
	std::stringstream ss;
	ss << "(" << x << ", " << y << ")";
	return ss.str();
}
