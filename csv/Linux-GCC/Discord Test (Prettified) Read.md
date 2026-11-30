
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3110.33 | 0.0201671 | 3332.57ms | 83958 | 4890 | 131798 | 25742.8 | 0.17335 | 1.62351 | 7.19747 | 1.43801 | 0.00215701 | 1.10387e-05 | 5.18567e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2544.15 | 0.0329016 | 3894.73ms | 83958 | 1280 | 137240 | 31471.6 | 0.06785 | 1.97961 | 9.06939 | 1.52442 | 0.00309922 | 1.90851e-05 | 1.01427e-05 | 2(Loss) | true |
| Glaze | 2400.44 | 0.0391147 | 4077.97ms | 83958 | 2560 | 435777 | 33355.9 | 0.0362389 | 2.10712 | 10.0082 | 2.0806 | 0.00427739 | 1.9434e-05 | 9.75655e-06 | 3(Loss) | true |
| simdjson (reflection) | 2274.74 | 0.0854361 | 4279.12ms | 83958 | 160 | 144699 | 35199 | 0.0553233 | 2.22388 | 9.63816 | 1.58095 | 0.00248532 | 9.7519e-06 | 3.20101e-06 | 4(Loss) | true |
| simdjson (ondemand) | 1882.3 | 0.0398941 | 4981.28ms | 83958 | 1280 | 368617 | 42537.7 | 0.0515821 | 2.65204 | 10.4827 | 1.84918 | 0.0069096 | 2.17184e-05 | 1.2925e-05 | 5(Loss) | true |
