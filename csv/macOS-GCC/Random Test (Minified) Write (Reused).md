
----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9920.68 | 0.242875 | 4131.19ms | 461466 | 4890 | 5.6764e+07 | 44360.7 | 2.47123 | 1(Win) | true |
| simdjson (reflection) | 8008.67 | 0.282596 | 5390.83ms | 461466 | 2560 | 6.17349e+07 | 54951.5 | 0.193818 | 2(Loss) | true |
| Glaze | 2374.11 | 1.15625 | 5004.95ms | 461466 | 40 | 1.83756e+08 | 185370 | 0.0690036 | 3(Loss) | true |
