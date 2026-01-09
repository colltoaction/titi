// mprime + TITI Supercompiled Lucas-Lehmer GPU Wrapper
// Integrates GPU acceleration with mprime functionality

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char **argv) {
    // Check for GPU work request
    if (argc > 1 && strcmp(argv[1], "--gpu-test") == 0) {
        if (argc < 3) {
            fprintf(stderr, "Usage: %s --gpu-test <exponent>\n", argv[0]);
            return 1;
        }
        
        // Call the standalone lucas_lehmer_gpu binary
        const char *gpu_paths[] = {
            "../boot/stage0/targets/nvidia/lucas_lehmer_gpu",
            "./lucas_lehmer_gpu",
            NULL
        };
        
        for (int i = 0; gpu_paths[i] != NULL; i++) {
            if (access(gpu_paths[i], X_OK) == 0) {
                execl(gpu_paths[i], "lucas_lehmer_gpu", argv[2], NULL);
                perror("execl");
                return 1;
            }
        }
        
        fprintf(stderr, "Error: lucas_lehmer_gpu binary not found\n");
        fprintf(stderr, "Build it with: cd ../boot/stage0/targets/nvidia && make lucas_lehmer_gpu\n");
        return 1;
    }
    
    // Check for GPU capability info
    if (argc > 1 && strcmp(argv[1], "--gpu-info") == 0) {
        printf("TITI Supercompiled Lucas-Lehmer GPU\n");
        printf("GPU acceleration available for verification\n");
        printf("Use: %s --gpu-test <exponent>\n", argv[0]);
        return 0;
    }
    
    // Default: delegate to original mprime
    char mprime_path[1024];
    const char *gimps_dir = getenv("GIMPS_DIR");
    if (!gimps_dir) gimps_dir = ".";
    snprintf(mprime_path, sizeof(mprime_path), "%s/mprime.original", gimps_dir);
    
    if (access(mprime_path, X_OK) == 0) {
        execv(mprime_path, argv);
        perror("execv");
        return 1;
    } else {
        fprintf(stderr, "Original mprime not found at: %s\n", mprime_path);
        fprintf(stderr, "GPU-only mode active.\n");
        fprintf(stderr, "Use: %s --gpu-test <exponent>\n", argv[0]);
        return 1;
    }
}

