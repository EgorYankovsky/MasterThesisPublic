#pragma once

#include <memory>

struct IPoint {
	virtual ~IPoint() = default;
	virtual auto distance_to(std::shared_ptr<IPoint>) const -> double = 0;
};

struct PointRZ : public IPoint {
	double r;
	double z;
	PointRZ() { r = 0.0; z = 0.0; }
	PointRZ(double r, double z) { this->r = r; this->z = z; }
	~PointRZ() {}
	auto distance_to(std::shared_ptr<IPoint> point) const -> double override {
		try {
			auto p = std::dynamic_pointer_cast<PointRZ>(point);
			if (!p) throw std::exception("Failed to convert IPoint to PointRZ");
			double ans = 0.0;
			ans += (p->r - r) * (p->r - r);
			ans += (p->z - z) * (p->z - z);
			return sqrt(ans);
		}
		catch (std::exception& ex) {
			throw std::exception(ex.what());
		}
	};
};

struct PointXYZ : public IPoint {
	double x;
	double y;
	double z;
	PointXYZ() { x = 0.0; y = 0.0; z = 0.0; }
	PointXYZ(double x, double y, double z) { this->x = x; this->y = y; this->z = z; }
	~PointXYZ() {}
	auto distance_to(std::shared_ptr<IPoint> point) const -> double override {
		try {
			auto p = std::dynamic_pointer_cast<PointXYZ>(point);
			if (!p) throw std::exception("Failed to convert IPoint to PointRZ");
			double ans = 0.0;
			ans += (p->x - x) * (p->x - x);
			ans += (p->y - y) * (p->y - y);
			ans += (p->z - z) * (p->z - z);
			return sqrt(ans);
		}
		catch (std::exception& ex) {
			throw std::exception(ex.what());
		}
	};
};