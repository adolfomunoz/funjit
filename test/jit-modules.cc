// Each JIT function must keep its own loaded code until its generator dies.
// Recompilation, another generator and failed symbol lookup must leave earlier
// pointers callable and all temporary module directories must be cleaned up.
#include "../funjit.h"
#include <iostream>

using namespace funjit;

// CTest gives this executable its own working directory.
std::size_t module_count() {
    std::size_t count = 0;
    for (const auto& entry : std::filesystem::directory_iterator(".")) {
        if (entry.is_directory() && entry.path().filename().string().starts_with("funjit-")) ++count;
    }
    return count;
}

int main() {
    const auto initial = module_count();
    Function<Float, Float> add = [](Float x) { return x + 1.0f; };
    Function<Float, Float> subtract = [](Float x) { return x - 1.0f; };
    bool ok = true;
    for (bool separate : {false, true}) {
        try {
            GeneratorCpp first;
            auto plus = jit(first, add);
            {
                GeneratorCpp second;
                auto minus = jit(separate ? second : first, subtract);
                if (minus(5) != 4 || plus(5) != 6) return 1;
            }
            const auto before_failure = module_count();
            try {
                first.raw_function_pointer("missing", first.code(add));
                std::cerr << "Unexpected success resolving missing symbol\n";
                return 1;
            } catch (const std::runtime_error& error) {
                if (std::string(error.what()).find("missing") == std::string::npos) throw;
            }
            if (plus(5) != 6 || module_count() != before_failure) {
                std::cerr << "Failed lookup damaged a live module or leaked files\n";
                return 1;
            }
        } catch (const std::exception& error) {
            std::cerr << (separate ? "Separate generators" : "Same generator")
                      << " failed with " << error.what() << '\n';
            ok = false;
        }
    }
    if (module_count() != initial) {
        std::cerr << "Module directories survived generator destruction\n";
        return 1;
    }
    return ok ? 0 : 1;
}
