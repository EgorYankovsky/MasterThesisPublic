#include "GlobalMatrix.h"

#include <filesystem>

void GlobalMatrix::add_local_matrix_values(const LocalElement& element, const ILocalMatrix& M) {
    size_t ii(0);
    size_t n = M.get_size();
    for (const auto& i : element.area) {
        size_t jj(0);
        for (const auto& j : element.area) {
            size_t ind(0);
            double_t value = M(ii, jj);
            if (i == j) _di[i] += value;
            else if (i < j) {
                ind = _ig[j];
                for (; ind <= _ig[j + 1] - 1; ind++) if (_jg[ind] == i) break;
                _au[ind] += value;
            }
            else if (i > j) {
                ind = _ig[i];
                for (; ind <= _ig[i + 1] - 1; ind++) if (_jg[ind] == j) break;
                _al[ind] += value;
            }
            ++jj;
        }
        ++ii;
    }
}

void GlobalMatrix::add_local_matrix_values(const std::array<size_t, 12>& element, const ILocalMatrix& M) {
    size_t ii(0);
    for (const auto& i : element) {
        size_t jj(0);
        for (const auto& j : element) {
            size_t ind(0);
            double_t value = M(ii, jj);
            if (i == j) _di[i] += value;
            else if (i < j) {
                ind = _ig[j];
                for (; ind <= _ig[j + 1] - 1; ind++) if (_jg[ind] == i) break;
                _au[ind] += value;
            }
            else if (i > j) {
                ind = _ig[i];
                for (; ind <= _ig[i + 1] - 1; ind++) if (_jg[ind] == j) break;
                _al[ind] += value;
            }
            ++jj;
        }
        ++ii;
    }
}

//  || || || 
//  \/ \/ \/
//void GlobalMatrix::add_local_matrixG_values(const LocalElement& element, const LocalMatrixG2D& M) {
//    size_t ii(0);
//    for (const auto& i : element.area) {
//        size_t jj(0);
//        for (const auto& j : element.area) {
//            size_t ind(0);
//            double_t value = M(ii, jj);
//            if (i == j) _di[i] += value;
//            else if (i < j) {
//                ind = _ig[j];
//                for (; ind <= _ig[j + 1] - 1; ind++) if (_jg[ind] == i) break;
//                _au[ind] += value;
//            }
//            else if (i > j) {
//                ind = _ig[i];
//                for (; ind <= _ig[i + 1] - 1; ind++) if (_jg[ind] == j) break;
//                _al[ind] += value;
//            }
//            ++jj;
//        }
//        ++ii;
//    }
//}

//void GlobalMatrix::add_local_matrixM_values(const LocalElement& element, const LocalMatrixM2D& M) {
//    size_t ii(0);
//    for (const auto& i : element.area) {
//        size_t jj(0);
//        for (const auto& j : element.area) {
//            size_t ind(0);
//            double_t value = M(ii, jj);
//            if (i == j) _di[i] += value;
//            else if (i < j) {
//                ind = _ig[j];
//                for (; ind <= _ig[j + 1] - 1; ind++) if (_jg[ind] == i) break;
//                _au[ind] += value;
//            }
//            else if (i > j) {
//                ind = _ig[i];
//                for (; ind <= _ig[i + 1] - 1; ind++) if (_jg[ind] == j) break;
//                _al[ind] += value;
//            }
//            ++jj;
//        }
//        ++ii;
//    }
//}

//void GlobalMatrix::add_local_matrixMrr_values(const LocalElement& element, const LocalMatrixMrr2D& M) {
//    size_t ii(0);
//    for (const auto& i : element.area) {
//        size_t jj(0);
//        for (const auto& j : element.area) {
//            size_t ind(0);
//            double_t value = M(ii, jj);
//            if (i == j) _di[i] += value;
//            else if (i < j) {
//                ind = _ig[j];
//                for (; ind <= _ig[j + 1] - 1; ind++) if (_jg[ind] == i) break;
//                _au[ind] += value;
//            }
//            else if (i > j) {
//                ind = _ig[i];
//                for (; ind <= _ig[i + 1] - 1; ind++) if (_jg[ind] == j) break;
//                _al[ind] += value;
//            }
//            ++jj;
//        }
//        ++ii;
//    }
//}
////  /\ /\ /\
//  || || || 


//  || || || 
//  \/ \/ \/
//void GlobalMatrix::add_local_matrixG_values(const std::array<size_t, 12>& element, const LocalMatrixG3D& M) {
//    size_t ii(0);
//    for (const auto& i : element) {
//        size_t jj(0);
//        for (const auto& j : element) {
//            size_t ind(0);
//            double_t value = M(ii, jj);
//            if (i == j) _di[i] += value;
//            else if (i < j) {
//                ind = _ig[j];
//                for (; ind <= _ig[j + 1] - 1; ind++) if (_jg[ind] == i) break;
//                _au[ind] += value;
//            }
//            else if (i > j) {
//                ind = _ig[i];
//                for (; ind <= _ig[i + 1] - 1; ind++) if (_jg[ind] == j) break;
//                _al[ind] += value;
//            }
//            ++jj;
//        }
//        ++ii;
//    }
//}

//void GlobalMatrix::add_local_matrixM_values(const std::array<size_t, 12>& element, const LocalMatrixM3D& M) {
//    size_t ii(0);
//    for (const auto& i : element) {
//        size_t jj(0);
//        for (const auto& j : element) {
//            size_t ind(0);
//            double_t value = M(ii, jj);
//            if (i == j) _di[i] += value;
//            else if (i < j) {
//                ind = _ig[j];
//                for (; ind <= _ig[j + 1] - 1; ind++) if (_jg[ind] == i) break;
//                _au[ind] += value;
//            }
//            else if (i > j) {
//                ind = _ig[i];
//                for (; ind <= _ig[i + 1] - 1; ind++) if (_jg[ind] == j) break;
//                _al[ind] += value;
//            }
//            ++jj;
//        }
//        ++ii;
//    }
//}
//  /\ /\ /\
//  || || || 


double_t GlobalMatrix::get_al_value(size_t i, size_t j) const {
    for (size_t ii = 0; ii < _ig[i + 1] - _ig[i]; ii++)
        if (_jg[_ig[i] + ii] == j) return _al[_ig[i] + ii];
    return 0.0;
}

double_t GlobalMatrix::get_au_value(size_t i, size_t j) const {
    for (size_t ii = 0; ii < _ig[i + 1] - _ig[i]; ii++)
        if (_jg[_ig[i] + ii] == j) return _au[_ig[i] + ii];
    return 0.0;
}

void GlobalMatrix::generate_portrait(const std::vector<LocalElement>& elements, size_t points_amount) noexcept {
    _ig.resize(points_amount + 1);
    std::vector<std::vector<size_t>> additional_vector(points_amount);
    for (auto element = elements.begin(); element != elements.end(); element++)
        for (size_t i(0); i < 4; ++i)
            for (size_t j(0); j < 4; ++j)
                if (element->area[j] < element->area[i] and
                    std::find(additional_vector[element->area[i]].begin(), 
                              additional_vector[element->area[i]].end(), element->area[j]) == additional_vector[element->area[i]].end()) {
                    additional_vector[element->area[i]].push_back(element->area[j]);
                    std::sort(additional_vector[element->area[i]].begin(), additional_vector[element->area[i]].end());
                }
    _ig[0] = 0;
    for (size_t i(0); i < points_amount; i++) {
        _ig[i + 1] = _ig[i] + additional_vector[i].size();
        _jg.insert(_jg.end(), additional_vector[i].begin(), additional_vector[i].end());
    }
    _di.resize(points_amount);
    _al.resize(_jg.size());
    _au.resize(_jg.size());
    _is_portrait_generated = true;
}

void GlobalMatrix::generate_portrait(const std::vector<LocalElementVector>& elements, size_t ribs_amount) noexcept {
    _ig.resize(ribs_amount + 1);
    std::vector<std::vector<size_t>> additional_vector(ribs_amount);
    for (auto element = elements.begin(); element != elements.end(); element++)
        for (size_t i(0); i < 12; ++i)
            for (size_t j(0); j < 12; ++j)
                if (element->area[j] < element->area[i] and
                    std::find(additional_vector[element->area[i]].begin(),
                        additional_vector[element->area[i]].end(), element->area[j]) == additional_vector[element->area[i]].end()) {
                    additional_vector[element->area[i]].push_back(element->area[j]);
                    std::sort(additional_vector[element->area[i]].begin(), additional_vector[element->area[i]].end());
                }
    _ig[0] = 0;
    for (size_t i(0); i < ribs_amount; i++) {
        _ig[i + 1] = _ig[i] + additional_vector[i].size();
        _jg.insert(_jg.end(), additional_vector[i].begin(), additional_vector[i].end());
    }
    _di.resize(ribs_amount);
    _al.resize(_jg.size());
    _au.resize(_jg.size());
    _is_portrait_generated = true;
}

void GlobalMatrix::fillG(const std::vector<LocalElement>& elements, const std::vector<Point2D>& points) {
    if (!_is_portrait_generated) throw std::runtime_error("Matrix portrait wasn't generated.");
    for (auto& elem : elements) {
        LocalMatrixG2D local_matrix(elem, points, elem.mu);
        //for (size_t i(0); i < 4; ++i) {
        //    for (size_t j(0); j < 4; ++j) {
        //        std::cout << std::scientific << std::setprecision(15) << local_matrix(i, j) << " ";
        //    }
        //    std::cout << std::endl;
        //}
        add_local_matrix_values(elem, local_matrix);
    }
    
    //for (auto element = elements.begin(); element != elements.end(); element++) {
    //    LocalMatrixG2D local_matrix(*element, points, (*element).mu);
    //    //for (size_t i(0); i < 4; ++i) {
    //    //    for (size_t j(0); j < 4; ++j) {
    //    //        std::cout << std::scientific << std::setprecision(15) << local_matrix(i, j) << " ";
    //    //    }
    //    //    std::cout << std::endl;
    //    //}
    //    add_local_matrix_values(*element, local_matrix);
    //}
}

void GlobalMatrix::fillM(const std::vector<LocalElement>& elements, const std::vector<Point2D>& points) {
    if (!_is_portrait_generated) throw std::runtime_error("Matrix portrait wasn't generated.");
    for (auto& elem : elements) {
        LocalMatrixM2D local_matrix(elem, points, elem.sigma);
        //for (size_t i(0); i < local_matrix.get_size(); ++i) {
        //    for (size_t j(0); j < local_matrix.get_size(); ++j) {
        //        std::cout << std::scientific << std::setprecision(5) << local_matrix(i, j) << " ";
        //    }
        //    std::cout << std::endl;
        //}
        add_local_matrix_values(elem, local_matrix);
    }
    
    //for (auto element = elements->begin(); element != elements->end(); element++) {
    //    LocalMatrixM2D local_matrix(*element, *points, (*element).sigma);
    //    //for (size_t i(0); i < local_matrix.get_size(); ++i) {
    //    //    for (size_t j(0); j < local_matrix.get_size(); ++j) {
    //    //        std::cout << std::scientific << std::setprecision(5) << local_matrix(i, j) << " ";
    //    //    }
    //    //    std::cout << std::endl;
    //    //}
    //    add_local_matrix_values(*element, local_matrix);
    //}
}

void GlobalMatrix::fillMrr(const std::vector<LocalElement>& elements, const std::vector<Point2D>& points) {
    if (!_is_portrait_generated) throw std::runtime_error("Matrix portrait wasn't generated.");
    for (auto& elem : elements) {
        LocalMatrixMrr2D local_matrix(elem, points, elem.mu);
        //for (size_t i(0); i < 4; ++i) {
        //    for (size_t j(0); j < 4; ++j) {
        //        std::cout << std::scientific << std::setprecision(5) << local_matrix(i, j) << " ";
        //    }
        //    std::cout << std::endl;
        //}
        add_local_matrix_values(elem, local_matrix);
    }
    
    //for (auto element = elements->begin(); element != elements->end(); element++) {
    //    LocalMatrixMrr2D local_matrix(*element, *points, (*element).mu);
    //    //for (size_t i(0); i < 4; ++i) {
    //    //    for (size_t j(0); j < 4; ++j) {
    //    //        std::cout << std::scientific << std::setprecision(5) << local_matrix(i, j) << " ";
    //    //    }
    //    //    std::cout << std::endl;
    //    //}
    //    add_local_matrix_values(*element, local_matrix);
    //}
}

void GlobalMatrix::fillM(const std::vector<LocalElementVector>& elements, const std::vector<Rib>& ribs) {
    if (!is_portrait_generated()) throw std::runtime_error("Matrix portrait wasn't generated.");
    for (auto& elem : elements) {
        LocalMatrixM3D local_matrix(elem, ribs, 1.0 / elem.mu);

        std::array<size_t, 12> _local_element = { elem.area[0], elem.area[3], elem.area[8], elem.area[11],
                                                  elem.area[1], elem.area[2], elem.area[9], elem.area[10],
                                                  elem.area[4], elem.area[5], elem.area[6], elem.area[7] };
        //for (size_t i(0); i < local_matrix.get_size(); ++i) {
        //    for (size_t j(0); j < local_matrix.get_size(); ++j) {
        //        std::cout << std::fixed << std::setprecision(5) << local_matrix(i, j) << " ";
        //    }
        //    std::cout << std::endl;
        //}
        add_local_matrix_values(_local_element, local_matrix);
    }
    /*
    for (auto element = elements->begin(); element != elements->end(); element++) {
        LocalMatrixM3D local_matrix(*element, *ribs, (*element).mu);

        std::array<size_t, 12> _local_element = { (*element).area[0], (*element).area[3], (*element).area[8], (*element).area[11],
                                                  (*element).area[1], (*element).area[2], (*element).area[9], (*element).area[10],
                                                  (*element).area[4], (*element).area[5], (*element).area[6], (*element).area[7] };
        //for (size_t i(0); i < local_matrix.get_size(); ++i) {
        //    for (size_t j(0); j < local_matrix.get_size(); ++j) {
        //        std::cout << std::fixed << std::setprecision(5) << local_matrix(i, j) << " ";
        //    }
        //    std::cout << std::endl;
        //}

        add_local_matrixM_values(_local_element, local_matrix);
    }*/
}

void GlobalMatrix::fillG(const std::vector<LocalElementVector>& elements, const std::vector<Rib>& ribs) {
    if (!is_portrait_generated()) throw std::runtime_error("Matrix portrait wasn't generated.");
    for (auto& elem : elements) {
        LocalMatrixG3D local_matrix(elem, ribs, 1.0 / elem.mu);

        std::array<size_t, 12> _local_element = { elem.area[0], elem.area[3], elem.area[8], elem.area[11],
                                                  elem.area[1], elem.area[2], elem.area[9], elem.area[10],
                                                  elem.area[4], elem.area[5], elem.area[6], elem.area[7] };
        //for (size_t i(0); i < local_matrix.get_size(); ++i) {
        //    for (size_t j(0); j < local_matrix.get_size(); ++j) {
        //        if (local_matrix(i, j) > 0.0) std::cout << " ";
        //        std::cout << std::fixed << std::setprecision(5) << 6.0 * local_matrix(i, j) << " ";
        //    }
        //    std::cout << std::endl;
        //}
        add_local_matrix_values(_local_element, local_matrix);
    }

    /*
    for (auto element = elements->begin(); element != elements->end(); element++) {
        LocalMatrixG3D local_matrix(*element, *ribs, 1.0 / (*element).mu);

        std::array<size_t, 12> _local_element = { (*element).area[0], (*element).area[3], (*element).area[8], (*element).area[11],
                                                  (*element).area[1], (*element).area[2], (*element).area[9], (*element).area[10],
                                                  (*element).area[4], (*element).area[5], (*element).area[6], (*element).area[7] };
        //for (size_t i(0); i < local_matrix.get_size(); ++i) {
        //    for (size_t j(0); j < local_matrix.get_size(); ++j) {
        //        if (local_matrix(i, j) > 0.0) std::cout << " ";
        //        std::cout << std::fixed << std::setprecision(5) << 6.0 * local_matrix(i, j) << " ";
        //    }
        //    std::cout << std::endl;
        //}
        add_local_matrixG_values(_local_element, local_matrix);
    }*/
}

void 
GlobalMatrix::fillG(const std::vector<LocalElementVector>& elements, const std::vector<Point3D>& points, const std::vector<Rib>& ribs) {
    if (!is_portrait_generated()) throw std::runtime_error("Matrix portrait wasn't generated.");
    for (auto& elem : elements) {
        LocalMatrixG3D local_matrix(elem, ribs, points, 1.0 / elem.mu);

        std::array<size_t, 12> _local_element = { elem.area[0], elem.area[3], elem.area[8],
                                                  elem.area[11],elem.area[1], elem.area[2],
                                                  elem.area[9], elem.area[10], elem.area[4],
                                                  elem.area[5], elem.area[6], elem.area[7] };
        //for (size_t i(0); i < local_matrix.get_size(); ++i) {
        //    for (size_t j(0); j < local_matrix.get_size(); ++j) {
        //        if (local_matrix(i, j) > 0.0) std::cout << " ";
        //        std::cout << std::fixed << std::setprecision(5) << 6.0 * local_matrix(i, j) << " ";
        //    }
        //    std::cout << std::endl;
        //}
        add_local_matrix_values(_local_element, local_matrix);
    }
    //for (auto element = elements.begin(); element != elements.end(); element++) {
    //    auto& current_elem = *element;
    //    LocalMatrixG3D local_matrix(current_elem, ribs, points, 1.0 / (*element).mu);
    //
    //    std::array<size_t, 12> _local_element = { current_elem.area[0], current_elem.area[3], current_elem.area[8], 
    //                                              current_elem.area[11],current_elem.area[1], current_elem.area[2], 
    //                                              current_elem.area[9], current_elem.area[10], current_elem.area[4], 
    //                                              current_elem.area[5], current_elem.area[6], current_elem.area[7] };
    //    //for (size_t i(0); i < local_matrix.get_size(); ++i) {
    //    //    for (size_t j(0); j < local_matrix.get_size(); ++j) {
    //    //        if (local_matrix(i, j) > 0.0) std::cout << " ";
    //    //        std::cout << std::fixed << std::setprecision(5) << 6.0 * local_matrix(i, j) << " ";
    //    //    }
    //    //    std::cout << std::endl;
    //    //}
    //    add_local_matrixG_values(_local_element, local_matrix);
    //}
}

void GlobalMatrix::fillM(const std::vector<LocalElementVector>& elements, const std::vector<Point3D>& points, const std::vector<Rib>& ribs) {
    if (!is_portrait_generated()) throw std::runtime_error("Matrix portrait wasn't generated.");
    for (auto& elem : elements) {
        LocalMatrixM3D local_matrix(elem, ribs, points, 1.0 / elem.mu);

        std::array<size_t, 12> _local_element = { elem.area[0], elem.area[3], elem.area[8],
                                                  elem.area[11],elem.area[1], elem.area[2],
                                                  elem.area[9], elem.area[10], elem.area[4],
                                                  elem.area[5], elem.area[6], elem.area[7] };
        //for (size_t i(0); i < local_matrix.get_size(); ++i) {
        //    for (size_t j(0); j < local_matrix.get_size(); ++j) {
        //        if (local_matrix(i, j) > 0.0) std::cout << " ";
        //        std::cout << std::fixed << std::setprecision(5) << 6.0 * local_matrix(i, j) << " ";
        //    }
        //    std::cout << std::endl;
        //}

        add_local_matrix_values(_local_element, local_matrix);
    }
    /*
    for (auto element = elements.begin(); element != elements.end(); element++) {
        
        
        LocalMatrixM3D local_matrix(*element, *ribs, *points, 1.0 / (*element).mu);

        std::array<size_t, 12> _local_element = { (*element).area[0], (*element).area[3], (*element).area[8], (*element).area[11],
                                                  (*element).area[1], (*element).area[2], (*element).area[9], (*element).area[10],
                                                  (*element).area[4], (*element).area[5], (*element).area[6], (*element).area[7] };
        //for (size_t i(0); i < local_matrix.get_size(); ++i) {
        //    for (size_t j(0); j < local_matrix.get_size(); ++j) {
        //        if (local_matrix(i, j) > 0.0) std::cout << " ";
        //        std::cout << std::fixed << std::setprecision(5) << 6.0 * local_matrix(i, j) << " ";
        //    }
        //    std::cout << std::endl;
        //}
        add_local_matrixM_values(_local_element, local_matrix);
    }*/
}

// AI promised, that this method will be work.
void GlobalMatrix::copy(const GlobalMatrix& m) {
    _ig = m._ig;
    _jg = m._jg;
    _di = m._di;
    _al = m._al;
    _au = m._au;
}

double_t GlobalMatrix::get_value(size_t i, size_t j) {
    if (i == j) return _di[i];
    else if (i - j < 0) get_au_value(i, j);
    else if (i - j > 0) get_al_value(j, i);
    //return 0.0;
}

double_t GlobalMatrix::operator()(size_t i, size_t j) const {
    if (i == j) return _di[i];
    else if (i < j) return get_au_value(j, i);
    else if (i > j) return get_al_value(i, j);
}

GlobalVector operator*(const GlobalMatrix A, const GlobalVector b) {
    //if (A.Size != b.Size) Logger::ConsoleOutput("Matrix and vector have different sizes during multiplication", NotificationColor::Alert);
    GlobalVector ans(b.get_size());
    for (size_t i(0); i < b.get_size(); ++i) {
        for (size_t j(0); j < A._ig[i + 1] - A._ig[i]; ++j) {
            ans(i) += A._al[A._ig[i] + j] * b(A._jg[A._ig[i] + j]);
            ans(A._jg[A._ig[i] + j]) += A._au[A._ig[i] + j] * b(i);
        }
        ans(i) += A._di[i] * b(i);
    } return ans;
}

GlobalMatrix operator*(double_t c, GlobalMatrix A) {
    GlobalMatrix ans; ans.copy_portrait(A);
    for (size_t i(0); i < A._jg.size(); ++i) {
        ans._al[i] = c * A._al[i]; ans._au[i] = c * A._au[i];
    }
    for (size_t i(0); i < A._di.size(); ++i)
        ans._di[i] = c * A._di[i];
    return ans;
}

GlobalMatrix operator+(GlobalMatrix M1, GlobalMatrix M2) {
    GlobalMatrix ans; ans.copy_portrait(M1);
    for (size_t i = 0; i < M1._di.size(); ++i)
        ans._di[i] = M1._di[i] + M2._di[i];
    for (size_t i = 0; i < M1._al.size(); ++i) {
        ans._al[i] = M1._al[i] + M2._al[i];
        ans._au[i] = M1._au[i] + M2._au[i];
    }
    return ans;
}

GlobalMatrix operator-(GlobalMatrix M1, GlobalMatrix M2) {
    GlobalMatrix ans; ans.copy_portrait(M1);

    for (size_t i = 0; i < M1._di.size(); ++i)
        ans._di[i] = M1._di[i] - M2._di[i];
    for (size_t i = 0; i < M1._al.size(); ++i) {
        ans._al[i] = M1._al[i] - M2._al[i];
        ans._au[i] = M1._au[i] - M2._au[i];
    }
    return ans;
}