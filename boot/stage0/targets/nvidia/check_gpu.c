#include <stdio.h>
#include <dlfcn.h>

typedef int (*CUinit)(unsigned int);
typedef int (*CUdeviceGetCount)(int *);
typedef int (*CUdeviceGetName)(char *, int, int);

int main() {
    void *handle = dlopen("libcuda.so.1", RTLD_LAZY);
    if (!handle) {
        handle = dlopen("/usr/lib/wsl/lib/libcuda.so.1", RTLD_LAZY);
    }
    if (!handle) {
        printf("Failed to load libcuda.so.1\n");
        return 1;
    }

    CUinit cuInit = (CUinit)dlsym(handle, "cuInit");
    CUdeviceGetCount cuDeviceGetCount = (CUdeviceGetCount)dlsym(handle, "cuDeviceGetCount");
    CUdeviceGetName cuDeviceGetName = (CUdeviceGetName)dlsym(handle, "cuDeviceGetName");

    if (!cuInit || !cuDeviceGetCount || !cuDeviceGetName) {
        printf("Failed to find CUDA functions\n");
        return 1;
    }

    if (cuInit(0) != 0) {
        printf("cuInit failed\n");
        return 1;
    }

    int count = 0;
    cuDeviceGetCount(&count);
    printf("Number of devices: %d\n", count);

    for (int i = 0; i < count; i++) {
        char name[128];
        cuDeviceGetName(name, sizeof(name), i);
        printf("Device %d: %s\n", i, name);
    }

    dlclose(handle);
    return 0;
}
