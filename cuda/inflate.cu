#include <cuda_runtime.h>
#include <iostream>
#include <vector>
#include <chrono>
#include <stdexcept>
#include <algorithm>
#include <string>
static void check(cudaError_t e) { if(e!=cudaSuccess) throw std::runtime_error(cudaGetErrorString(e)); }
__global__ void inflateGPU(const unsigned char *in, unsigned char *out, int n, int radius)
{
    int x=blockIdx.x*blockDim.x+threadIdx.x, y=blockIdx.y*blockDim.y+threadIdx.y;
    if(x>=n || y>=n) return;
    unsigned char hit=0;
    for(int dy=-radius;dy<=radius;dy++) for(int dx=-radius;dx<=radius;dx++) {
        int a=x+dx,b=y+dy;
        if(a>=0 && a<n && b>=0 && b<n) hit |= in[b*n+a];
    }
    out[y*n+x]=hit;
}
int main(int argc,char **argv)
{
    try {
        int n=argc>1?std::stoi(argv[1]):1024, radius=argc>2?std::stoi(argv[2]):1;
        bool bench=argc>3 && std::string(argv[3])=="--bench";
        if(n<1 || n>4096 || radius<0 || radius>8) return 2;
        size_t count=size_t(n)*n;
        std::vector<unsigned char> in(count),cpu(count),gpu(count);
        if(bench) { for(size_t i=0;i<count;i++) in[i]=((i*2654435761u)%101==0); }
        else { for(size_t i=0;i<count;i++) { char ch; if(!(std::cin>>ch) || (ch!='0' && ch!='1')) return 2; in[i]=ch=='1'; } }
        auto t=std::chrono::steady_clock::now();
        for(int y=0;y<n;y++) for(int x=0;x<n;x++) {
            unsigned char hit=0;
            for(int dy=-radius;dy<=radius;dy++) for(int dx=-radius;dx<=radius;dx++) {
                int a=x+dx,b=y+dy; if(a>=0 && a<n && b>=0 && b<n) hit|=in[b*n+a];
            }
            cpu[y*n+x]=hit;
        }
        double cpuMs=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count();
        unsigned char *dIn,*dOut; check(cudaMalloc(&dIn,count)); check(cudaMalloc(&dOut,count));
        dim3 block(16,16),grid((n+15)/16,(n+15)/16);
        // Warm up CUDA context and kernel before timing.
        check(cudaMemcpy(dIn,in.data(),count,cudaMemcpyHostToDevice));
        inflateGPU<<<grid,block>>>(dIn,dOut,n,radius); check(cudaGetLastError()); check(cudaDeviceSynchronize());
        cudaEvent_t a,b; check(cudaEventCreate(&a)); check(cudaEventCreate(&b));
        t=std::chrono::steady_clock::now();
        check(cudaMemcpy(dIn,in.data(),count,cudaMemcpyHostToDevice));
        check(cudaEventRecord(a)); inflateGPU<<<grid,block>>>(dIn,dOut,n,radius); check(cudaGetLastError()); check(cudaEventRecord(b));
        check(cudaMemcpy(gpu.data(),dOut,count,cudaMemcpyDeviceToHost)); check(cudaEventSynchronize(b));
        double total=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count();
        float kernel; check(cudaEventElapsedTime(&kernel,a,b));
        check(cudaEventDestroy(a)); check(cudaEventDestroy(b)); check(cudaFree(dIn)); check(cudaFree(dOut));
        if(cpu!=gpu) throw std::runtime_error("CPU/GPU mismatch");
        std::cerr<<"Verified CPU/GPU match; CPU ms="<<cpuMs<<", kernel ms="<<kernel<<", GPU transfer+kernel ms="<<total<<'\n';
        if(!bench) for(int y=0;y<n;y++) { for(int x=0;x<n;x++) std::cout<<int(gpu[y*n+x]); std::cout<<'\n'; }
        return 0;
    } catch(const std::exception &e) { std::cerr<<e.what()<<'\n'; return 1; }
}
