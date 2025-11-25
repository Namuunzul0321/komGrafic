#ifndef TINY_OBJ_LOADER_H
#define TINY_OBJ_LOADER_H

// Minimal placeholder version for compilation only

#include <vector>
#include <string>

namespace tinyobj {

struct attrib_t {};
struct shape_t {};
struct material_t {};

inline bool LoadObj(
    attrib_t* attrib,
    std::vector<shape_t>* shapes,
    std::vector<material_t>* materials,
    std::string* warn,
    std::string* err,
    const char* filename
) {
    return true; // always succeeds placeholder
}

} // namespace tinyobj

#endif // TINY_OBJ_LOADER_H
