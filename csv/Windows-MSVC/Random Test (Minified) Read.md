
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 948.481 | 0.11813 | 5965.59ms | 461466 | 40 | 1.20171e+07 | 463992 | 0.160281 | 3.20424 | 1(Win) | true |
| Jsonifier (two-stage) | 758.528 | 0.148198 | 7378.01ms | 461466 | 80 | 5.91439e+07 | 580188 | 0.0992042 | 4.00663 | 2(Loss) | true |
| Glaze | 729.099 | 0.388643 | 7624.74ms | 461466 | 160 | 8.805e+08 | 603606 | 0.0156328 | 4.16837 | 3(Loss) | true |
| simdjson (ondemand) | 591.728 | 0.103178 | 9444.05ms | 461466 | 640 | 3.76872e+08 | 743734 | 0.00245797 | 5.13605 | 4(Loss) | true |
