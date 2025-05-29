#pragma once

#include <array>
#include <vector>

using vector3D = std::array<double_t, 3>;

class BasisFunction {
private:
    inline static double_t BF1(double_t q, double_t eps, double_t khi) { return q * LF1(eps) * LF1(khi); }
    inline static double_t BF2(double_t q, double_t eps, double_t khi) { return q * LF2(eps) * LF1(khi); }
    inline static double_t BF3(double_t q, double_t eps, double_t khi) { return q * LF1(eps) * LF2(khi); }
    inline static double_t BF4(double_t q, double_t eps, double_t khi) { return q * LF2(eps) * LF2(khi); }

    inline static double_t BF1(double_t q, double_t eps, double_t nu, double_t khi) { return q * LF1(nu) * LF1(khi); }
    inline static double_t BF2(double_t q, double_t eps, double_t nu, double_t khi) { return q * LF2(nu) * LF1(khi); }
    inline static double_t BF3(double_t q, double_t eps, double_t nu, double_t khi) { return q * LF1(nu) * LF2(khi); }
    inline static double_t BF4(double_t q, double_t eps, double_t nu, double_t khi) { return q * LF2(nu) * LF2(khi); }

    inline static double_t BF5(double_t q, double_t eps, double_t nu, double_t khi) { return q * LF1(eps) * LF1(khi); }
    inline static double_t BF6(double_t q, double_t eps, double_t nu, double_t khi) { return q * LF2(eps) * LF1(khi); }
    inline static double_t BF7(double_t q, double_t eps, double_t nu, double_t khi) { return q * LF1(eps) * LF2(khi); }
    inline static double_t BF8(double_t q, double_t eps, double_t nu, double_t khi) { return q * LF2(eps) * LF2(khi); }

    inline static double_t BF9( double_t q, double_t eps, double_t nu, double_t khi) { return q * LF1(eps) * LF1(nu); }
    inline static double_t BF10(double_t q, double_t eps, double_t nu, double_t khi) { return q * LF2(eps) * LF1(nu); }
    inline static double_t BF11(double_t q, double_t eps, double_t nu, double_t khi) { return q * LF1(eps) * LF2(nu); }
    inline static double_t BF12(double_t q, double_t eps, double_t nu, double_t khi) { return q * LF2(eps) * LF2(nu); }

    inline static double_t LF1(double_t v) { return 1.0 - v; }
    inline static double_t LF2(double_t v) { return v; }

public:
	static double_t count_2D(std::vector<double_t>& q, double_t eps, double_t khi) {
		return BF1(q[0], eps, khi) + BF2(q[1], eps, khi)
             + BF3(q[2], eps, khi) + BF4(q[3], eps, khi);
	}

	static vector3D count_3D(std::vector<double_t>& q, double_t eps, double_t nu, double_t khi) {
        return vector3D{ BF1(q[0], eps, nu, khi) + BF2(q[1], eps, nu, khi)  + BF3(q[2], eps, nu, khi)   + BF4(q[3], eps, nu, khi),
                         BF5(q[4], eps, nu, khi) + BF6(q[5], eps, nu, khi)  + BF7(q[6], eps, nu, khi)   + BF8(q[7], eps, nu, khi),
                         BF9(q[8], eps, nu, khi) + BF10(q[9], eps, nu, khi) + BF11(q[10], eps, nu, khi) + BF12(q[11], eps, nu, khi) };
	}
	~BasisFunction() = delete;
};
