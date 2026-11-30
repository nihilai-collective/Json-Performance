
----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16372 | 0.0828401 | 1208.48ms | 78778 | 40 | 578.028 | 4588.85 | 0.144707 | 0.305999 | 0.847965 | 0.124261 | 3.58603e-05 | 6.98164e-06 | 2.22143e-06 | 1(Win) | true |
| Glaze | 5075.2 | 0.07863 | 2226.26ms | 78778 | 4890 | 662505 | 14803.1 | 0.0755822 | 0.987981 | 2.87169 | 0.448882 | 0.000234038 | 2.10293e-05 | 1.09105e-05 | 2(Loss) | true |
| simdjson (reflection) | 629.117 | 0.316702 | 6512.32ms | 78778 | 320 | 4.57721e+07 | 119419 | 0.0175673 | 7.97374 | 29.3323 | 6.5976 | 0.033959 | 0.000363998 | 0.00011484 | 3(Loss) | true |
