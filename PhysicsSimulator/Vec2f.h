#pragma once
#include <string>

class Vec2f
{
public:
	float x, y;

	Vec2f();
	Vec2f(float x, float y);
	Vec2f(const Vec2f& other);

	Vec2f operator+ (const Vec2f& other) const;
	Vec2f operator- (const Vec2f& other) const;
	Vec2f operator* (float scalar) const;
	Vec2f operator/ (float scalar) const;

	Vec2f& operator += (const Vec2f& other);
	Vec2f& operator -= (const Vec2f& other);
	Vec2f& operator *= (float scalar);

	bool operator==(const Vec2f& other) const;

	float Length() const;

	void set(float x, float y);
	std::string toString()const;
};

