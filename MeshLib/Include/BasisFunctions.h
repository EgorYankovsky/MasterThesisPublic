#pragma once
#include <functional>
#include <array>

namespace BasisFunction {
	static double W_(double t) { return 0.5 * (1.0 - t); }
	static double W(double t) { return 0.5 * (1.0 + t); }

    static std::function<double(double, double, double)> _zeroed = [](double, double, double) { return 0.0; };

    static std::function<double(double, double, double)> _phi_0 = [](double t0, double t1, double t2) { return W_(t1) * W_(t2); };
    static std::function<double(double, double, double)> _phi_1 = [](double t0, double t1, double t2) { return W(t1) * W_(t2); };
    static std::function<double(double, double, double)> _phi_2 = [](double t0, double t1, double t2) { return W_(t1) * W(t2); };
    static std::function<double(double, double, double)> _phi_3 = [](double t0, double t1, double t2) { return W(t1) * W(t2); };

    static std::function<double(double, double, double)> _phi_4 = [](double t0, double t1, double t2) { return W_(t0) * W_(t2); };
    static std::function<double(double, double, double)> _phi_5 = [](double t0, double t1, double t2) { return W(t0) * W_(t2); };
    static std::function<double(double, double, double)> _phi_6 = [](double t0, double t1, double t2) { return W_(t0) * W(t2); };
    static std::function<double(double, double, double)> _phi_7 = [](double t0, double t1, double t2) { return W(t0) * W(t2); };

    static std::function<double(double, double, double)> _phi_8 = [](double t0, double t1, double t2) { return W_(t0) * W_(t1); };
    static std::function<double(double, double, double)> _phi_9 = [](double t0, double t1, double t2) { return W(t0) * W_(t1); };
    static std::function<double(double, double, double)> _phi_10 = [](double t0, double t1, double t2) { return W_(t0) * W(t1); };
    static std::function<double(double, double, double)> _phi_11 = [](double t0, double t1, double t2) { return W(t0) * W(t1); };

    static auto get_rot_at(size_t i) -> 
        std::array<std::function<double(double, double, double)>, 3> {
       
        switch (i)
        {
        case 0: return { [](double t0, double t1, double t2) {return  0.0; } ,
                         [](double t0, double t1, double t2) {return -0.5 * W_(t1); } ,
                         [](double t0, double t1, double t2) {return  0.5 * W_(t2); } };

        case 1: return { [](double t0, double t1, double t2) {return  0.0; } ,
                         [](double t0, double t1, double t2) {return -0.5 * W(t1); } ,
                         [](double t0, double t1, double t2) {return -0.5 * W_(t2); } };

        case 2: return { [](double t0, double t1, double t2) {return  0.0; } ,
                         [](double t0, double t1, double t2) {return  0.5 * W_(t1); } ,
                         [](double t0, double t1, double t2) {return  0.5 * W(t2); } };

        case 3: return { [](double t0, double t1, double t2) {return  0.0; } ,
                         [](double t0, double t1, double t2) {return  0.5 * W(t1); } ,
                         [](double t0, double t1, double t2) {return -0.5 * W(t2); } };



        case 4: return { [](double t0, double t1, double t2) {return  0.5 * W_(t0); } ,
                         [](double t0, double t1, double t2) {return  0.0; } ,
                         [](double t0, double t1, double t2) {return -0.5 * W_(t2); } };

        case 5: return { [](double t0, double t1, double t2) {return  0.5 * W(t0); } ,
                         [](double t0, double t1, double t2) {return  0.0; } ,
                         [](double t0, double t1, double t2) {return  0.5 * W_(t2); } };

        case 6: return { [](double t0, double t1, double t2) {return -0.5 * W_(t0); } ,
                         [](double t0, double t1, double t2) {return  0.0; } ,
                         [](double t0, double t1, double t2) {return -0.5 * W(t2); } };

        case 7: return { [](double t0, double t1, double t2) {return -0.5 * W(t0); } ,
                         [](double t0, double t1, double t2) {return  0.0; } ,
                         [](double t0, double t1, double t2) {return  0.5 * W(t2); } };



        case 8: return { [](double t0, double t1, double t2) {return -0.5 * W_(t0); } ,
                         [](double t0, double t1, double t2) {return  0.5 * W_(t1); } ,
                         [](double t0, double t1, double t2) {return  0.0; } };

        case 9: return { [](double t0, double t1, double t2) {return -0.5 * W(t0); } ,
                         [](double t0, double t1, double t2) {return -0.5 * W_(t1); } ,
                         [](double t0, double t1, double t2) {return  0.0; } };

        case 10: return { [](double t0, double t1, double t2) {return  0.5 * W_(t0); } ,
                          [](double t0, double t1, double t2) {return  0.5 * W(t1); } ,
                          [](double t0, double t1, double t2) {return  0.0; } };

        case 11: return { [](double t0, double t1, double t2) {return  0.5 * W(t0); } ,
                          [](double t0, double t1, double t2) {return -0.5 * W(t1); } ,
                          [](double t0, double t1, double t2) {return  0.0; } };

        default: throw std::exception("Out of index value");
        }
    }

    /*
        static std::array < std::function<double(double, double, double)>, 3> get_at(size_t i) {
        switch (i)
        {
        case 0: return std::array<std::function<double(double, double, double)>, 3> {_phi_0, [](double, double, double) { return 0.0; }, [](double, double, double) { return 0.0; } };
        case 1: return std::array<std::function<double(double, double, double)>, 3> {_phi_1, [](double, double, double) { return 0.0; }, [](double, double, double) { return 0.0; } };
        case 2: return std::array<std::function<double(double, double, double)>, 3> {_phi_2, [](double, double, double) { return 0.0; }, [](double, double, double) { return 0.0; } };
        case 3: return std::array<std::function<double(double, double, double)>, 3> {_phi_3, [](double, double, double) { return 0.0; }, [](double, double, double) { return 0.0; } };

        case 4: return std::array<std::function<double(double, double, double)>, 3> {[](double, double, double) { return 0.0; }, _phi_4, [](double, double, double) { return 0.0; } };
        case 5: return std::array<std::function<double(double, double, double)>, 3> {[](double, double, double) { return 0.0; }, _phi_5, [](double, double, double) { return 0.0; } };
        case 6: return std::array<std::function<double(double, double, double)>, 3> {[](double, double, double) { return 0.0; }, _phi_6, [](double, double, double) { return 0.0; } };
        case 7: return std::array<std::function<double(double, double, double)>, 3> {[](double, double, double) { return 0.0; }, _phi_7, [](double, double, double) { return 0.0; } };

        case 8: return std::array<std::function<double(double, double, double)>, 3> {[](double, double, double) { return 0.0; }, [](double, double, double) { return 0.0; }, _phi_8 };
        case 9: return std::array<std::function<double(double, double, double)>, 3> {[](double, double, double) { return 0.0; }, [](double, double, double) { return 0.0; }, _phi_9 };
        case 10: return std::array<std::function<double(double, double, double)>, 3> {[](double, double, double) { return 0.0; }, [](double, double, double) { return 0.0; }, _phi_10 };
        case 11: return std::array<std::function<double(double, double, double)>, 3> {[](double, double, double) { return 0.0; }, [](double, double, double) { return 0.0; }, _phi_11 };
        default: throw std::exception("Out of index value");
        }
    }
    */


    static auto get_at(size_t i)
             -> std::array <std::function<double(double, double, double)>, 3> {
        switch (i)
        {
        case 0: return std::array<std::function<double(double, double, double)>, 3> {_phi_0, _zeroed, _zeroed };
        case 1: return std::array<std::function<double(double, double, double)>, 3> {_phi_1, _zeroed, _zeroed };
        case 2: return std::array<std::function<double(double, double, double)>, 3> {_phi_2, _zeroed, _zeroed };
        case 3: return std::array<std::function<double(double, double, double)>, 3> {_phi_3, _zeroed, _zeroed };

        case 4: return std::array<std::function<double(double, double, double)>, 3> {_zeroed, _phi_4, _zeroed };
        case 5: return std::array<std::function<double(double, double, double)>, 3> {_zeroed, _phi_5, _zeroed };
        case 6: return std::array<std::function<double(double, double, double)>, 3> {_zeroed, _phi_6, _zeroed };
        case 7: return std::array<std::function<double(double, double, double)>, 3> {_zeroed, _phi_7, _zeroed };

        case 8: return std::array<std::function<double(double, double, double)>, 3> {_zeroed, _zeroed, _phi_8 };
        case 9: return std::array<std::function<double(double, double, double)>, 3> {_zeroed, _zeroed, _phi_9 };
        case 10: return std::array<std::function<double(double, double, double)>, 3> {_zeroed, _zeroed, _phi_10 };
        case 11: return std::array<std::function<double(double, double, double)>, 3> {_zeroed, _zeroed, _phi_11 };
        default: throw std::exception("Out of index value");
        }
    }

    static auto getAt(size_t i) 
        -> std::function<double(double, double, double)> {
        switch (i)
        {
        case 0: return _phi_0;
        case 1: return _phi_1;
        case 2: return _phi_2;
        case 3: return _phi_3;

        case 4: return _phi_4;
        case 5: return _phi_5;
        case 6: return _phi_6;
        case 7: return _phi_7;

        case 8: return _phi_8;
        case 9: return _phi_9;
        case 10: return _phi_10;
        case 11: return _phi_11;
        default: throw std::exception("Out of index value");
        }
    }
}