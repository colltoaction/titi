#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <stdint.h>

// CUDA Driver API types (minimal)
typedef int CUresult;
typedef int CUdevice;
typedef void* CUcontext;
typedef void* CUmodule;
typedef void* CUfunction;
typedef unsigned long long CUdeviceptr;

#define CUDA_SUCCESS 0

typedef CUresult (*t_cuInit)(unsigned int);
typedef CUresult (*t_cuDeviceGet)(CUdevice *, int);
typedef CUresult (*t_cuCtxCreate)(CUcontext *, unsigned int, CUdevice);
typedef CUresult (*t_cuModuleLoadData)(CUmodule *, const void *);
typedef CUresult (*t_cuModuleGetFunction)(CUfunction *, CUmodule, const char *);
typedef CUresult (*t_cuMemAlloc)(CUdeviceptr *, size_t);
typedef CUresult (*t_cuMemcpyHtoD)(CUdeviceptr, const void *, size_t);
typedef CUresult (*t_cuMemcpyDtoH)(void *, CUdeviceptr, size_t);
typedef CUresult (*t_cuLaunchKernel)(CUfunction, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, void *, void **, void **);
typedef CUresult (*t_cuMemFree)(CUdeviceptr);
typedef CUresult (*t_cuModuleUnload)(CUmodule);
typedef CUresult (*t_cuCtxDestroy)(CUcontext);

#define LOAD_SYM(name) t_##name f_##name; { void *temp = dlsym(handle, #name); if (!temp) { printf("Failed to load %s\n", #name); return 1; } *(void **)(&f_##name) = temp; }

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <kernel.ptx>\n", argv[0]);
        return 1;
    }

    void *handle = dlopen("libcuda.so.1", RTLD_LAZY);
    if (!handle) handle = dlopen("/usr/lib/wsl/lib/libcuda.so.1", RTLD_LAZY);
    if (!handle) {
        printf("Error: libcuda.so.1 not found\n");
        return 1;
    }

    LOAD_SYM(cuInit);
    LOAD_SYM(cuDeviceGet);
    LOAD_SYM(cuCtxCreate);
    LOAD_SYM(cuModuleLoadData);
    LOAD_SYM(cuModuleGetFunction);
    LOAD_SYM(cuMemAlloc);
    LOAD_SYM(cuMemcpyHtoD);
    LOAD_SYM(cuMemcpyDtoH);
    LOAD_SYM(cuLaunchKernel);
    LOAD_SYM(cuMemFree);
    LOAD_SYM(cuModuleUnload);
    LOAD_SYM(cuCtxDestroy);

    if (f_cuInit(0) != CUDA_SUCCESS) { printf("cuInit failed\n"); return 1; }

    CUdevice dev;
    if (f_cuDeviceGet(&dev, 0) != CUDA_SUCCESS) { printf("cuDeviceGet failed\n"); return 1; }

    CUcontext ctx;
    if (f_cuCtxCreate(&ctx, 0, dev) != CUDA_SUCCESS) { printf("cuCtxCreate failed\n"); return 1; }

    // Read PTX file
    FILE *f = fopen(argv[1], "r");
    if (!f) { perror("fopen"); return 1; }
    fseek(f, 0, SEEK_END);
    long ptx_size = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *ptx_data = malloc(ptx_size + 1);
    if (!ptx_data) { fclose(f); return 1; }
    if (fread(ptx_data, 1, ptx_size, f) != (size_t)ptx_size) { fclose(f); free(ptx_data); return 1; }
    ptx_data[ptx_size] = '\0';
    fclose(f);

    CUmodule mod;
    CUresult res = f_cuModuleLoadData(&mod, ptx_data);
    if (res != CUDA_SUCCESS) {
        printf("cuModuleLoadData failed (code %d)\n", res);
        free(ptx_data);
        return 1;
    }
    free(ptx_data);

    CUfunction func;
    if (f_cuModuleGetFunction(&func, mod, "titi_kernel") != CUDA_SUCCESS) {
        printf("cuModuleGetFunction 'titi_kernel' failed\n");
        return 1;
    }

    // Setup dummy data
    char boot_msg[64] = {0};
    CUdeviceptr dout;
    f_cuMemAlloc(&dout, 64);

    void *args[] = { &dout };
    printf("# Launching Titi CUDA Kernel...\n");
    if (f_cuLaunchKernel(func, 1, 1, 1, 1, 1, 1, 0, NULL, args, NULL) != CUDA_SUCCESS) {
        printf("cuLaunchKernel failed\n");
        return 1;
    }

    f_cuMemcpyDtoH(boot_msg, dout, 64);
    printf("# GPU Boot Message: %s\n", boot_msg);
    if (strncmp(boot_msg, "TITI", 4) == 0) {
        printf("# TITI RTX BOOT SUCCESSFUL!\n");
    } else {
        printf("# TITI RTX BOOT FAILED (Output: %s)\n", boot_msg);
    }

    f_cuMemFree(dout);
    f_cuModuleUnload(mod);
    f_cuCtxDestroy(ctx);
    dlclose(handle);

    return 0;
}
