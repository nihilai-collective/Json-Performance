
----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4047.96 | 0.410611 | 742.33ms | 905 | 320 | 245.265 | 213.213 | 0.0117268 | 1.50743 | 6.1116 | 0.598895 | 0.00110497 | 4.83425e-05 | 3.10773e-05 | 1(Win) | true |
| simdjson (reflection) | 3271.04 | 0.168853 | 750.842ms | 905 | 320 | 63.5175 | 263.853 | 0.30346 | 1.79781 | 8.44862 | 1.05083 | 0.00112914 | 5.87017e-05 | 1.03591e-05 | 2(Loss) | true |
| Glaze | 672.837 | 0.0313047 | 862.828ms | 905 | 4890 | 788.509 | 1282.74 | 0.0689986 | 7.75789 | 22.0398 | 3.36685 | 0.00119604 | 0.00011705 | 3.52507e-05 | 3(Loss) | true |
