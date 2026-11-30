
----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3485.69 | 0.214204 | 952.652ms | 6701 | 80 | 1233.81 | 1833.38 | 0.258416 | 1.48544 | 6.14953 | 1.14565 | 0.000415983 | 7.27503e-05 | 3.91733e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2741.03 | 0.147088 | 1000.15ms | 6701 | 4890 | 57506.4 | 2331.45 | 0.147128 | 1.87267 | 7.98254 | 1.20102 | 0.000444063 | 3.89711e-05 | 1.14136e-05 | 2(Loss) | true |
| Glaze | 2636.76 | 0.237884 | 1009.85ms | 6701 | 640 | 21274.1 | 2423.65 | 0.34622 | 1.9518 | 8.94195 | 1.69512 | 0.00111154 | 4.0106e-05 | 7.2284e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1197.21 | 0.0860723 | 1299.96ms | 6701 | 4890 | 103223 | 5337.89 | 0.124424 | 4.2324 | 15.7186 | 2.48605 | 0.00265281 | 7.95596e-05 | 4.04664e-05 | 4(Loss) | true |
