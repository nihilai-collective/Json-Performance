
----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 21061.6 | 0.0566264 | 874.152ms | 31235 | 2560 | 1642.02 | 1414.33 | 0.115 | 0.246468 | 0.739011 | 0.0796863 | 3.21279e-05 | 1.05426e-05 | 4.32708e-06 | 1(Win) | true |
| Glaze | 7564.84 | 0.133324 | 1130.66ms | 31235 | 1280 | 35278.4 | 3937.69 | 0.204873 | 0.67391 | 3.62862 | 0.603938 | 0.000704388 | 1.77835e-05 | 9.3795e-06 | 2(Loss) | true |
| simdjson (reflection) | 532.919 | 0.208644 | 6351.29ms | 31235 | 1280 | 1.74093e+07 | 55895.9 | 0.390093 | 9.35927 | 38.3143 | 7.06599 | 0.0160918 | 8.66666e-05 | 4.96989e-05 | 3(Loss) | true |
