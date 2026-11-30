
----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 5318.02 | 0.0534954 | 981.91ms | 14795 | 2560 | 5157.06 | 2653.17 | 0.168353 | 0.983424 | 3.15755 | 0.285232 | 0.000493542 | 2.12012e-05 | 5.54453e-06 | 1(Win) | true |
| Glaze | 3667.44 | 0.173547 | 1110.41ms | 14795 | 640 | 28531.1 | 3847.26 | 0.20941 | 1.41726 | 4.54687 | 0.522204 | 7.08643e-05 | 1.68976e-05 | 6.3366e-07 | 2(Loss) | true |
| simdjson (reflection) | 469.157 | 0.17953 | 3741.77ms | 14795 | 640 | 1.86572e+06 | 30074.4 | 0.107979 | 10.9117 | 37.7221 | 5.23657 | 0.00507847 | 0.000140989 | 8.48048e-05 | 3(Loss) | true |
