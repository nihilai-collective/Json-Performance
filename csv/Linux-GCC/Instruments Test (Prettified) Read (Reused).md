
----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3414.22 | 0.068411 | 5295.07ms | 183677 | 4890 | 6.02405e+06 | 51305.5 | 0.085929 | 0.724747 | 1(Win) | true |
| Jsonifier (two-stage) | 3321.86 | 0.0630769 | 5420.86ms | 183677 | 4890 | 5.40999e+06 | 52731.9 | 0.0699945 | 0.744901 | 2(Loss) | true |
| simdjson (reflection) | 2590.57 | 0.104025 | 7101.48ms | 183677 | 1280 | 6.3329e+06 | 67617.7 | 0.249608 | 0.955297 | 3(Loss) | true |
| Glaze | 2307.5 | 0.55068 | 7768.86ms | 183677 | 30 | 5.24258e+06 | 75912.4 | 0.197458 | 1.07257 | 4(Loss) | true |
| simdjson (ondemand) | 2055.8 | 0.0896387 | 8755.42ms | 183677 | 4890 | 2.85265e+07 | 85206.9 | 0.0666381 | 1.20391 | 5(Loss) | true |
