#pragma once

#include <memory>

namespace mephisto {
	struct TypeInfo;
	using TypeId = std::shared_ptr<TypeInfo>;	
}
