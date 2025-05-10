#include "GlobalMatrix.h"

void GlobalMatrix::add_local_matrix_values(const LocalElement& element, const LocalMatrix& M) {
    size_t ii(0);
    for (const auto& i : element.area) {
        size_t jj(0);
        for (const auto& j : element.area) {
            size_t ind(0);
            double value = 0.0;
            if (i - j == 0) {
                value = M(ii, jj);
                _di[i] += value;
            }
            else if (i - j < 0) {
                ind = _ig[j];
                for (; ind <= _ig[j + 1] - 1; ind++)
                    if (_jg[ind] == i) break;
                value = M(ii, jj);
                _au[ind] += value;
            }
            else if (i - j > 0) {
                ind = _ig[i];
                for (; ind <= _ig[i + 1] - 1; ind++)
                    if (_jg[ind] == j) break;
                value = M(ii, jj);
                _al[ind] += value;
            }
            ++jj;
        }
        ++ii;
    }
}

double GlobalMatrix::get_al_value(size_t i, size_t j) const {
    for (size_t ii = 0; ii < _ig[i + 1] - _ig[i]; ii++)
        if (_jg[_ig[i] + ii] == j) return _al[_ig[i] + ii];    
    return 0.0;
}

double GlobalMatrix::get_au_value(size_t i, size_t j) const {
    for (int ii = 0; ii < _ig[i + 1] - _ig[i]; ii++)
        if (_jg[_ig[i] + ii] == j) return _au[_ig[i] + ii];
    return 0.0;
}

void GlobalMatrix::generate_portrait(std::vector<LocalElement>* elements, size_t points_amount) noexcept {
    _ig.resize(points_amount + 1);
    std::vector<std::vector<size_t>> additional_vector(points_amount);
    for (auto element = elements->begin(); element != elements->end(); element++)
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

void GlobalMatrix::fill(std::vector<LocalElement>* elements, std::vector<Point2D>* points) {
    if (!_is_portrait_generated) throw std::runtime_error("Matrix portrait wasn't generated.");
    for (auto element = elements->begin(); element != elements->end(); element++) {
        LocalMatrix local_matrix(*element, *points, (*element).mu, (*element).mu, true);
        add_local_matrix_values(*element, local_matrix);
    }
}

void GlobalMatrix::commit_boundary_conditions(std::vector<Border2D>* borders) {
    for (auto border = borders->begin(); border != borders->end(); border++) {
        switch ((*border).border_type)
        {
        case 1:
            for (size_t j(_ig[(*border).edge_points.first]); j < _ig[(*border).edge_points.first + 1]; ++j) _al[j] = 0.0;
            _di[(*border).edge_points.first] = 1.0;
            for (size_t j(0); j < _jg.size(); ++j) if (_jg[j] = (*border).edge_points.first) _au[j] = 0.0;

            for (size_t j(_ig[(*border).edge_points.second]); j < _ig[(*border).edge_points.second + 1]; ++j) _al[j] = 0.0;
            _di[(*border).edge_points.second] = 1.0;
            for (size_t j(0); j < _jg.size(); ++j) if (_jg[j] = (*border).edge_points.second) _au[j] = 0.0;


            //for (size_t i(2); i < 6; ++i) {
            //    for (size_t j(_ig[rib[i]]); j < _ig[rib[i] + 1]; ++j) _al[j] = 0;
            //    _di[rib[i]] = 1.0;
            //    for (size_t j = 0; j < _jg.size(); ++j)
            //        if (_jg[j] == rib[i]) _au[j] = 0;
            break;
        case 2:
            break;
        case 3:
            break;
        default:
            break;
        }
    }
}

double_t GlobalMatrix::get_value(size_t i, size_t j) {
    if (i == j) return _di[i];
    else if (i - j < 0) get_au_value(i, j);
    else if (i - j > 0) get_al_value(j, i);
    //return 0.0;
}

double_t GlobalMatrix::operator()(size_t i, size_t j) const {

    if (i == j) return _di[i];
    else if (i - j < 0) get_au_value(i, j);
    else if (i - j > 0) get_al_value(i, j);
}

double_t& GlobalMatrix::operator()(size_t i, size_t j)
{
    //Logger::ConsoleOutput("Can't set value for global matrix.", NotificationColor::Alert);
    exit(-1);
}

GlobalMatrix::GlobalMatrix() {
}

GlobalMatrix::~GlobalMatrix() {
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
    }
    return ans;
}
