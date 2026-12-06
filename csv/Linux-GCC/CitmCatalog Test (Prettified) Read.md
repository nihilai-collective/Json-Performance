
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4079.64 | 0.0520025 | 6915.25ms | 1151920 | 1280 | 2.50992e+07 | 269278 | 0.197401 | 0.606778 | 1(Win) | true |
| Jsonifier (two-stage) | 3980.46 | 0.182841 | 7045.27ms | 1151920 | 80 | 2.0371e+07 | 275987 | 0.0735408 | 0.621883 | 2(Loss) | true |
| simdjson (reflection) | 3286 | 0.160231 | 8671.85ms | 1151920 | 40 | 1.14779e+07 | 334314 | 0.198093 | 0.753355 | 3(Loss) | true |
| simdjson (ondemand) | 3245.81 | 0.0634785 | 8766.29ms | 1151920 | 320 | 1.47707e+07 | 338454 | 0.0222828 | 0.762673 | 4(Loss) | true |
| Glaze | 2498.08 | 0.220117 | 5566.42ms | 1151920 | 640 | 5.99683e+08 | 439761 | 0.758618 | 0.990994 | 5(Loss) | true |
