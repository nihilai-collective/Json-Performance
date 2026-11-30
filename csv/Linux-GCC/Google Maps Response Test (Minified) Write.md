
----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13105 | 0.0694529 | 817.268ms | 11812 | 2560 | 912.413 | 859.579 | 0.254291 | 0.404175 | 1.86683 | 0.220454 | 8.50896e-05 | 1.70311e-05 | 7.04395e-06 | 1(Win) | true |
| simdjson (reflection) | 9727.55 | 0.051538 | 848.903ms | 11812 | 4890 | 1741.82 | 1158.03 | 0.242003 | 0.536425 | 2.32418 | 0.342029 | 0.000107893 | 3.98541e-05 | 1.1236e-05 | 2(Loss) | true |
| Glaze | 4667.01 | 0.0751766 | 980.993ms | 11812 | 2560 | 8428.96 | 2413.71 | 0.141132 | 1.10134 | 4.6225 | 0.716052 | 0.000157216 | 7.0208e-05 | 2.58609e-05 | 3(Loss) | true |
