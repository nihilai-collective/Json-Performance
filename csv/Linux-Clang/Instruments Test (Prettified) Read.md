
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3556.98 | 0.0489914 | 5677.54ms | 183677 | 4890 | 2.8464e+06 | 49246.3 | 0.151442 | 1.41588 | 6.51196 | 1.319 | 0.00169722 | 2.34496e-05 | 1.35207e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2928.22 | 0.193549 | 6739.88ms | 183677 | 320 | 4.28976e+06 | 59820.7 | 0.0458245 | 1.72218 | 7.87446 | 1.30706 | 0.00185951 | 3.00119e-05 | 1.5057e-05 | 2(Loss) | true |
| Glaze | 2568.9 | 0.150013 | 7598.49ms | 183677 | 640 | 6.69658e+06 | 68187.9 | 0.0212282 | 1.96304 | 9.22448 | 1.72616 | 0.00316345 | 2.33256e-05 | 1.08547e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1167.11 | 0.058666 | 8065.17ms | 183677 | 2560 | 1.98474e+07 | 150088 | 0.0472057 | 4.27278 | 18.7635 | 2.62697 | 0.00234557 | 7.95448e-05 | 4.21851e-05 | 4(Loss) | true |
