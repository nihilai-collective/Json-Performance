
----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2410.04 | 0.256846 | 5391.12ms | 466906 | 40 | 9.00769e+06 | 184759 | 0.123855 | 1.02705 | 1(Win) | true |
| Jsonifier (two-stage) | 2022.7 | 0.291462 | 6526.4ms | 466906 | 80 | 3.29343e+07 | 220139 | 0.251157 | 1.22377 | 2(Loss) | true |
| simdjson (reflection) | 1947.28 | 0.0636941 | 6470.77ms | 466906 | 1280 | 2.71527e+07 | 228666 | 0.025706 | 1.27122 | 3(Loss) | true |
| Glaze | 1932.17 | 0.0572149 | 6524.54ms | 466906 | 1280 | 2.22534e+07 | 230454 | 0.183186 | 1.28117 | 4(Loss) | true |
| simdjson (ondemand) | 1095.84 | 0.120413 | 5559.91ms | 466906 | 160 | 3.83029e+07 | 406333 | 0.15603 | 2.25908 | 5(Loss) | true |
