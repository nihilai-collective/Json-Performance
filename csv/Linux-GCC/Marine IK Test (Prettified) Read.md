
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2437.24 | 0.0657902 | 8975.96ms | 7351818 | 160 | 5.73108e+08 | 2.87671e+06 | 0.0618952 | 2.05627 | 8.47601 | 1.51541 | 0.0116039 | 0.0618149 | 0.00114194 | 1(Win) | true |
| simdjson (reflection) | 2371.83 | 0.102084 | 9206.41ms | 7351818 | 80 | 7.28506e+08 | 2.95605e+06 | 0.137301 | 2.10052 | 9.07327 | 1.53435 | 0.00784025 | 0.0587459 | 0.000914372 | 2(Loss) | true |
| Jsonifier | 2317.62 | 0.140371 | 9404.17ms | 7351818 | 40 | 7.21312e+08 | 3.02519e+06 | 0.0634851 | 2.1627 | 8.43565 | 1.83897 | 0.00813768 | 0.0344276 | 0.000294179 | 3(Loss) | true |
| simdjson (ondemand) | 2044.06 | 0.17044 | 5167.76ms | 7351818 | 40 | 1.36711e+09 | 3.43005e+06 | 0.364356 | 2.44581 | 10.2346 | 1.81768 | 0.00904631 | 0.061305 | 0.00070824 | 4(Loss) | true |
| Glaze | 2019.81 | 0.126852 | 5266.78ms | 7351818 | 30 | 5.8168e+08 | 3.47124e+06 | 0.49915 | 2.49552 | 11.2337 | 2.23732 | 0.00905722 | 0.0336965 | 0.000498262 | 5(Loss) | true |
