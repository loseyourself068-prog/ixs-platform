#pragma once
#include "ixs/format.hpp"
#include "ixs/security.hpp"
#include <string>

namespace ixs {
std::string describe_image(const Image& image);
std::string describe_report(const VerificationReport& report);
std::string describe_image_json(const Image& image);
std::string describe_report_json(const VerificationReport& report);
}
