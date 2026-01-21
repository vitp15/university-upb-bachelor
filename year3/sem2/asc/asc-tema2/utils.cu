#include <stdio.h>
#include <stdint.h>
#include "utils.h"
#include <string.h>
#include <stdlib.h>
#include <cuda_runtime.h>

#define THREADS_PER_BLOCK 128
#define NONCE_BATCH_SIZE (1 << 14)

// CUDA sprintf alternative for nonce finding. Converts integer to its string representation. Returns string's length.
__device__ int intToString(uint64_t num, char* out) {
    if (num == 0) {
        out[0] = '0';
        out[1] = '\0';
        return 2;
    }

    int i = 0;
    while (num != 0) {
        int digit = num % 10;
        num /= 10;
        out[i++] = '0' + digit;
    }

    // Reverse the string
    for (int j = 0; j < i / 2; j++) {
        char temp = out[j];
        out[j] = out[i - j - 1];
        out[i - j - 1] = temp;
    }
    out[i] = '\0';
    return i;
}

// CUDA strlen implementation.
__host__ __device__ size_t d_strlen(const char *str) {
    size_t len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

// CUDA strcpy implementation.
__device__ void d_strcpy(char *dest, const char *src){
    int i = 0;
    while ((dest[i] = src[i]) != '\0') {
        i++;
    }
}

// CUDA strcat implementation.
__device__ void d_strcat(char *dest, const char *src){
    while (*dest != '\0') {
        dest++;
    }
    while (*src != '\0') {
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';
}

// Compute SHA256 and convert to hex
__host__ __device__ void apply_sha256(const BYTE *input, BYTE *output) {
    size_t input_length = d_strlen((const char *)input);
    SHA256_CTX ctx;
    BYTE buf[SHA256_BLOCK_SIZE];
    const char hex_chars[] = "0123456789abcdef";

    sha256_init(&ctx);
    sha256_update(&ctx, input, input_length);
    sha256_final(&ctx, buf);

    for (size_t i = 0; i < SHA256_BLOCK_SIZE; i++) {
        output[i * 2]     = hex_chars[(buf[i] >> 4) & 0x0F];  // High nibble
        output[i * 2 + 1] = hex_chars[buf[i] & 0x0F];         // Low nibble
    }
    output[SHA256_BLOCK_SIZE * 2] = '\0'; // Null-terminate
}

// Compare two hashes
__host__ __device__ int compare_hashes(BYTE* hash1, BYTE* hash2) {
    for (int i = 0; i < SHA256_HASH_SIZE; i++) {
        if (hash1[i] < hash2[i]) {
            return -1; // hash1 is lower
        } else if (hash1[i] > hash2[i]) {
            return 1; // hash2 is lower
        }
    }
    return 0; // hashes are equal
}

__global__ void leaf_hash_kernel(const BYTE* txs, size_t tx_size, int n, BYTE (*hashes)[SHA256_HASH_SIZE]){
    int i = blockIdx.x*blockDim.x + threadIdx.x;
    if(i < n) apply_sha256(txs + (size_t)i*tx_size, hashes[i]);
}

__global__ void internal_hash_kernel(const BYTE (*in)[SHA256_HASH_SIZE], int n, BYTE (*out)[SHA256_HASH_SIZE]){
    int idx = blockIdx.x*blockDim.x + threadIdx.x;
    if(idx >= (n+1)/2) return;
    int i2 = idx*2;
    char combined[SHA256_HASH_SIZE*2 + 1];
    // copy first child
    d_strcpy(combined, (const char*)in[i2]);
    // concatenate second child or duplicate
    if(i2+1 < n) {
		d_strcat(combined, (const char*)in[i2+1]);
	}
    else  {
		d_strcat(combined, (const char*)in[i2]);
	}
    // compute hash of concatenated
    apply_sha256((BYTE*)combined, out[idx]);
}

void construct_merkle_root(int transaction_size, BYTE *transactions, int max_transactions_in_a_block, int n, BYTE merkle_root[SHA256_HASH_SIZE]) {
    BYTE (*hashes)[SHA256_HASH_SIZE] = (BYTE (*)[SHA256_HASH_SIZE])malloc(max_transactions_in_a_block * SHA256_HASH_SIZE);
    BYTE *d_txs;
    BYTE (*d_leaf)[SHA256_HASH_SIZE], (*d_curr)[SHA256_HASH_SIZE], (*d_next)[SHA256_HASH_SIZE];
    cudaMalloc(&d_txs, (size_t)max_transactions_in_a_block * transaction_size);
    cudaMalloc(&d_leaf, max_transactions_in_a_block * SHA256_HASH_SIZE);
    cudaMemcpy(d_txs, transactions, (size_t)n * transaction_size, cudaMemcpyHostToDevice);

    int threads = THREADS_PER_BLOCK;
    int blocks = (n + threads - 1) / threads;
    leaf_hash_kernel<<<blocks, threads>>>(d_txs, transaction_size, n, d_leaf);
    cudaDeviceSynchronize();

    cudaMemcpy(hashes, d_leaf, n * SHA256_HASH_SIZE, cudaMemcpyDeviceToHost);

    cudaMalloc(&d_curr, max_transactions_in_a_block * SHA256_HASH_SIZE);
    cudaMalloc(&d_next, max_transactions_in_a_block * SHA256_HASH_SIZE);
    cudaMemcpy(d_curr, hashes, n * SHA256_HASH_SIZE, cudaMemcpyHostToDevice);

    int count = n;
    while(count > 1) {
        int next = (count + 1) / 2;
        int b = (next + threads - 1) / threads;
        internal_hash_kernel<<<b, threads>>>(d_curr, count, d_next);
        cudaDeviceSynchronize();
        cudaMemcpy(hashes, d_next, next * SHA256_HASH_SIZE, cudaMemcpyDeviceToHost);
        BYTE (*tmp)[SHA256_HASH_SIZE] = d_curr; d_curr = d_next; d_next = tmp;
        count = next;
    }
    memcpy(merkle_root, hashes[0], SHA256_HASH_SIZE);
    free(hashes);
    cudaFree(d_txs);
    cudaFree(d_leaf);
    cudaFree(d_curr);
    cudaFree(d_next);
}

__global__ void find_nonce_kernel(const BYTE* __restrict__ difficulty, const char* __restrict__ prefix, size_t prefix_len,
    		uint32_t batch_start, uint32_t max_nonce, uint32_t* d_best_nonce)
{
    extern __shared__ char prefix_sh[];
    int t = threadIdx.x;

    for (int i = t; i < (int)prefix_len; i += blockDim.x) {
        prefix_sh[i] = prefix[i];
    }
    __syncthreads();

    uint32_t idx   = blockIdx.x * blockDim.x + t;
    uint32_t nonce = batch_start + idx;
    if (nonce > max_nonce) return;

    // build message = prefix_sh || nonce_string
    char msg[128];
    // copy prefix
    for (int i = 0; i < (int)prefix_len; i++) msg[i] = prefix_sh[i];
    // append nonce decimal
    int ns = intToString(nonce, msg + prefix_len);
    msg[prefix_len + ns] = '\0';

    // hash & compare
    BYTE hash[SHA256_HASH_SIZE];
    apply_sha256((BYTE*)msg, hash);
    if (compare_hashes(hash, (BYTE*)difficulty) <= 0) {
        // record the smallest valid nonce across all threads
        atomicMin(d_best_nonce, nonce);
    }
}

int find_nonce(BYTE *difficulty, uint32_t max_nonce, BYTE *block_content, size_t current_length, BYTE *block_hash, uint32_t *valid_nonce)
{
    BYTE* d_diff;  char* d_pref;
    cudaMalloc(&d_diff, SHA256_HASH_SIZE);
    cudaMalloc(&d_pref, current_length);
    cudaMemcpy(d_diff, difficulty, SHA256_HASH_SIZE, cudaMemcpyHostToDevice);
    cudaMemcpy(d_pref, block_content, current_length, cudaMemcpyHostToDevice);

    uint32_t h_best = UINT32_MAX;
    uint32_t* d_best;
    cudaMalloc(&d_best, sizeof(uint32_t));
    cudaMemcpy(d_best, &h_best, sizeof(uint32_t), cudaMemcpyHostToDevice);

    // Batch‐launch until we find a nonce or exhaust range
    for (uint32_t base = 0; base <= max_nonce; base += NONCE_BATCH_SIZE) {
        uint32_t batch = min(NONCE_BATCH_SIZE, max_nonce - base + 1);
        int blocks = (batch + THREADS_PER_BLOCK - 1) / THREADS_PER_BLOCK;
        // launch with shared mem = prefix_len bytes
        find_nonce_kernel<<<blocks, THREADS_PER_BLOCK, current_length>>>(
            d_diff, d_pref, current_length,
            base, max_nonce,
            d_best);
        cudaDeviceSynchronize();

        cudaMemcpy(&h_best, d_best, sizeof(uint32_t), cudaMemcpyDeviceToHost);
        if (h_best != UINT32_MAX) break;
    }

    // copy back result if found
    if (h_best != UINT32_MAX) {
        *valid_nonce = h_best;
        // recompute block_hash on host exactly as before
        sprintf((char*)block_content + current_length, "%u", h_best);
        apply_sha256(block_content, block_hash);
    }

    cudaFree(d_diff);
    cudaFree(d_pref);
    cudaFree(d_best);

    return (h_best == UINT32_MAX);
}

__global__ void dummy_kernel() {}

// Warm-up function
void warm_up_gpu() {
    BYTE *dummy_data;
    cudaMalloc((void **)&dummy_data, 256);
    dummy_kernel<<<1, 1>>>();
    cudaDeviceSynchronize();
    cudaFree(dummy_data);
}
