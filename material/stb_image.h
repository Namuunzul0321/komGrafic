#ifndef STB_IMAGE_H
#define STB_IMAGE_H

// Minimal placeholder version for compilation only

static unsigned char* stbi_load(const char* filename, int* x, int* y, int* comp, int req_comp) {
    return 0;
}

static void stbi_image_free(void* retval_from_stbi_load) {
}

#endif // STB_IMAGE_H
