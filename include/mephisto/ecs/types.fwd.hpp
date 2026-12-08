#pragma once

#include <memory>

namespace mephisto {
namespace ecs {
struct TypeInfo;
using TypeId = std::shared_ptr<TypeInfo>;
}  // namespace ecs
}  // namespace mephisto
