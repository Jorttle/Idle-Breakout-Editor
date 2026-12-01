#pragma once
#include <stdexcept>

class invalid_ids_format : public std::logic_error {
    public:
        using std::logic_error::logic_error;
};
